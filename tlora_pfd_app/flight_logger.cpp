/**
 * @file flight_logger.cpp
 * @brief High-speed Flight Data Recorder (Black Box) implementation
 */

#include "flight_logger.h"
#include "bus_lock.h"
#include <LilyGoLib.h>

FlightLogger g_logger;

FlightLogger::FlightLogger()
    : m_mounted(false),
      m_recording(false),
      m_records_written(0),
      m_last_log_ms(0),
      m_last_flush_ms(0) {
    m_filename[0] = '\0';
}

FlightLogger::~FlightLogger() {
    stopRecording();
}

bool FlightLogger::begin() {
    Serial.println("[Logger] Initializing MicroSD card...");
    
    // Attempt to install SD card via LilyGoLib HAL
    if (instance.installSD()) {
        m_mounted = true;
        Serial.printf("[Logger] SD mounted successfully. Size: %llu MB\n", 
                      SD.cardSize() / (1024 * 1024));

        // Create log directory if it does not exist
        if (!SD.exists(RECORDER_LOG_DIR)) {
            SD.mkdir(RECORDER_LOG_DIR);
        }

        // perf-fix1: create the Core 0 SD writer task once.
        if (!m_queue) {
            m_queue = xQueueCreate(32, sizeof(LogItem));
            if (m_queue) {
                xTaskCreatePinnedToCore(writerTaskTrampoline, "sd_writer", 4096,
                                        this, 4, NULL, 0);
                Serial.println("[Logger] SD writer task running on Core 0 (perf-fix1).");
            } else {
                Serial.println("[Logger] Warning: failed to create log queue");
            }
        }
        return true;
    } else {
        Serial.println("[Logger] Warning: SD card not detected or mount failed");
        m_mounted = false;
        return false;
    }
}

bool FlightLogger::startRecording() {
    if (m_kml_busy) {
        Serial.println("[Logger] KML conversion still running, cannot start yet");
        return false;
    }
    if (!m_mounted) {
        // Try remounting once
        if (!begin()) return false;
    }

    if (m_recording) {
        stopRecording();
    }

    // Generate filename based on date/time or millis
    if (g_flight.utc_year >= 2024) {
        snprintf(m_filename, sizeof(m_filename),
                 "%s/FLIGHT_%04d%02d%02d_%02d%02d%02d.csv",
                 RECORDER_LOG_DIR,
                 g_flight.utc_year, g_flight.utc_month, g_flight.utc_day,
                 g_flight.utc_hour, g_flight.utc_minute, g_flight.utc_second);
    } else {
        snprintf(m_filename, sizeof(m_filename),
                 "%s/FLIGHT_%lu.csv",
                 RECORDER_LOG_DIR, (unsigned long)(millis() / 1000));
    }

    Serial.printf("[Logger] Creating log file: %s\n", m_filename);
    BusGuard bus_guard;
    m_file = SD.open(m_filename, FILE_WRITE);
    if (!m_file) {
        Serial.println("[Logger] Error: Failed to create CSV file on SD card");
        m_recording = false;
        return false;
    }

    // Write standard Flight Data Recorder CSV header
    m_file.println("Millis,Date,Time,Fix,Sats,HDOP,Lat,Lon,Alt_m,Speed_kmh,Course_deg,Roll_deg,Pitch_deg,Heading_deg,AccX_g,AccY_g,AccZ_g,GLoad,Bat_V");
    m_file.flush();

    m_records_written = 0;
    m_last_log_ms = millis();
    m_last_flush_ms = millis();
    m_recording = true;

    strncpy(g_flight.current_logfile, m_filename, sizeof(g_flight.current_logfile) - 1);
    g_flight.is_recording = true;

    Serial.println("[Logger] Flight Recording STARTED");
    return true; // bus_guard released here
}

void FlightLogger::stopRecording() {
    if (m_recording) {
        m_recording = false;
        g_flight.is_recording = false;

        // perf-fix1: wait for the Core 0 writer to flush every queued row
        // before closing the file (no lost tail records).
        if (!drainQueue(3000)) {
            Serial.println("[Logger] Warning: writer drain timed out");
        }
        if (m_file) {
            BusGuard bus_guard;
            m_file.flush();
            m_file.close();
        }
        Serial.printf("[Logger] Flight Recording STOPPED. Total records: %lu (dropped: %lu)\n",
                      (unsigned long)m_records_written, (unsigned long)m_dropped);

        // perf-fix1: KML conversion in a background Core 0 task; the UI
        // shows [KML...] until it finishes, then returns to [SD RDY].
        // perf-fix2.3: only *request* the conversion here. The main loop
        // starts it via beginKmlConversion() once the [KML...] frame is
        // on screen, and freezes pushes while it runs (see .ino).
        if (m_records_written > 0 && strlen(m_filename) > 4) {
            char kml_filename[64];
            strncpy(kml_filename, m_filename, sizeof(kml_filename) - 1);
            kml_filename[sizeof(kml_filename) - 1] = '\0';
            char *dot = strrchr(kml_filename, '.');
            if (dot) {
                strcpy(dot, ".kml");
            } else {
                strncat(kml_filename, ".kml", sizeof(kml_filename) - strlen(kml_filename) - 1);
            }
            strncpy(m_pending_csv, m_filename, sizeof(m_pending_csv) - 1);
            m_pending_csv[sizeof(m_pending_csv) - 1] = '\0';
            strncpy(m_pending_kml, kml_filename, sizeof(m_pending_kml) - 1);
            m_pending_kml[sizeof(m_pending_kml) - 1] = '\0';
            m_kml_pending = true;
            m_kml_spawned = false;
            m_kml_busy = true;
            g_flight.kml_converting = true;
            Serial.printf("[Logger] KML conversion requested: %s -> %s\n", m_pending_csv, m_pending_kml);
        }
    }
}

void FlightLogger::beginKmlConversion() {
    if (!m_kml_pending) return;
    m_kml_pending = false;
    m_kml_spawned = true;

    KmlJob *job = new KmlJob();
    job->self = this;
    strncpy(job->csv, m_pending_csv, sizeof(job->csv) - 1);
    job->csv[sizeof(job->csv) - 1] = '\0';
    strncpy(job->kml, m_pending_kml, sizeof(job->kml) - 1);
    job->kml[sizeof(job->kml) - 1] = '\0';
    Serial.printf("[Logger] Converting CSV to KML in background: %s -> %s\n", job->csv, job->kml);
    BaseType_t ok = xTaskCreatePinnedToCore(kmlTaskTrampoline, "kml_conv", 8192,
                                            job, 3, NULL, 0);
    if (ok != pdPASS) {
        // Fallback: convert synchronously rather than lose the KML.
        // Runs on the caller's task, so no push can interleave anyway.
        convertCsvToKml(job->csv, job->kml);
        m_kml_busy = false;
        m_kml_spawned = false;
        g_flight.kml_converting = false;
        delete job;
    }
}

bool FlightLogger::drainQueue(uint32_t timeout_ms) {
    if (!m_queue) return true;
    uint32_t start = millis();
    while (millis() - start < timeout_ms) {
        if (uxQueueMessagesWaiting(m_queue) == 0 && !m_writer_busy) return true;
        delay(10);
    }
    return uxQueueMessagesWaiting(m_queue) == 0 && !m_writer_busy;
}

void FlightLogger::writerTaskTrampoline(void *arg) {
    static_cast<FlightLogger *>(arg)->writerTaskLoop();
}

void FlightLogger::kmlTaskTrampoline(void *arg) {
    KmlJob *job = static_cast<KmlJob *>(arg);
    job->self->convertCsvToKml(job->csv, job->kml);
    job->self->m_kml_busy = false;
    job->self->m_kml_spawned = false;
    g_flight.kml_converting = false;
    delete job;
    vTaskDelete(NULL);
}

void FlightLogger::writerTaskLoop() {
    LogItem item;
    while (1) {
        if (xQueueReceive(m_queue, &item, pdMS_TO_TICKS(100)) != pdTRUE) {
            continue;
        }
        m_writer_busy = true;
        if (m_file) {
            const FlightData &data = item.data;
            char row[160];
            snprintf(row, sizeof(row),
                     "%lu,%04d-%02d-%02d,%02d:%02d:%02d.%03d,%d,%d,%.1f,%.6f,%.6f,%.1f,%.1f,%.1f,%.2f,%.2f,%.1f,%.2f,%.2f,%.2f,%.2f,%.2f",
                     (unsigned long)item.now_ms,
                     data.utc_year, data.utc_month, data.utc_day,
                     data.utc_hour, data.utc_minute, data.utc_second, data.utc_millis,
                     data.fix_type, data.satellites, data.hdop,
                     data.latitude, data.longitude,
                     data.altitude_gps_m, data.ground_speed_kmh, data.ground_track,
                     data.roll, data.pitch, data.heading_imu,
                     data.accel_x, data.accel_y, data.accel_z, data.g_load,
                     data.battery_volts);
            {
                BusGuard bus_guard; // perf-fix2.1: one row write is one bus slot
                m_file.println(row);
                uint32_t now = millis();
                if ((m_records_written % RECORDER_FLUSH_INTERVAL == 0) || (now - m_last_flush_ms > 5000)) {
                    m_file.flush();
                    m_last_flush_ms = now;
                }
            }
            m_records_written++;
            g_flight.log_count = m_records_written;
        }
        if (uxQueueMessagesWaiting(m_queue) == 0) {
            m_writer_busy = false;
        }
    }
}

bool FlightLogger::convertCsvToKml(const char *csv_path, const char *kml_path) {
    if (!m_mounted && !instance.installSD()) {
        Serial.println("[KML] Error: SD card not mounted");
        return false;
    }

    if (!SD.exists(csv_path)) {
        Serial.printf("[KML] Error: CSV file does not exist: %s\n", csv_path);
        return false;
    }

    BusGuard *kml_guard = new BusGuard(); // held for open + header, then per-line
    File csv = SD.open(csv_path, FILE_READ);
    if (!csv) {
        Serial.printf("[KML] Error: Failed to open CSV: %s\n", csv_path);
        delete kml_guard;
        return false;
    }

    File kml = SD.open(kml_path, FILE_WRITE);
    if (!kml) {
        Serial.printf("[KML] Error: Failed to create KML: %s\n", kml_path);
        csv.close();
        delete kml_guard;
        return false;
    }

    // Extract short flight name from filename
    const char *basename = strrchr(csv_path, '/');
    basename = basename ? (basename + 1) : csv_path;
    char flight_title[48];
    strncpy(flight_title, basename, sizeof(flight_title) - 1);
    flight_title[sizeof(flight_title) - 1] = '\0';
    char *dot = strrchr(flight_title, '.');
    if (dot) *dot = '\0';

    // 1. Write KML Header & 3D Extrusion Styles
    kml.println(F("<?xml version=\"1.0\" encoding=\"UTF-8\"?>"));
    kml.println(F("<kml xmlns=\"http://www.opengis.net/kml/2.2\">"));
    kml.println(F("  <Document>"));
    kml.printf("    <name>%s</name>\n", flight_title);
    kml.println(F("    <description>LilyGo T-LoRa Pager Flight Data Recorder 3D Track</description>"));
    
    // Style: 3D Flight Ribbon / Extrusion
    kml.println(F("    <Style id=\"flightTrack\">"));
    kml.println(F("      <LineStyle>"));
    kml.println(F("        <color>ff00b4ff</color>")); // Amber/Orange trajectory line
    kml.println(F("        <width>4</width>"));
    kml.println(F("      </LineStyle>"));
    kml.println(F("      <PolyStyle>"));
    kml.println(F("        <color>7f007acc</color>")); // Translucent curtain to ground
    kml.println(F("      </PolyStyle>"));
    kml.println(F("    </Style>"));

    // Style: Start Pin
    kml.println(F("    <Style id=\"startPin\">"));
    kml.println(F("      <IconStyle>"));
    kml.println(F("        <scale>1.2</scale>"));
    kml.println(F("        <Icon><href>http://maps.google.com/mapfiles/kml/paddle/grn-blank.png</href></Icon>"));
    kml.println(F("      </IconStyle>"));
    kml.println(F("    </Style>"));

    // Style: End Pin
    kml.println(F("    <Style id=\"endPin\">"));
    kml.println(F("      <IconStyle>"));
    kml.println(F("        <scale>1.2</scale>"));
    kml.println(F("        <Icon><href>http://maps.google.com/mapfiles/kml/paddle/red-blank.png</href></Icon>"));
    kml.println(F("      </IconStyle>"));
    kml.println(F("    </Style>"));

    // LineString Placemark
    kml.println(F("    <Placemark>"));
    kml.println(F("      <name>Flight Trajectory (3D)</name>"));
    kml.println(F("      <styleUrl>#flightTrack</styleUrl>"));
    kml.println(F("      <LineString>"));
    kml.println(F("        <extrude>1</extrude>"));
    kml.println(F("        <tessellate>1</tessellate>"));
    kml.println(F("        <altitudeMode>absolute</altitudeMode>"));
    kml.println(F("        <coordinates>"));

    delete kml_guard; kml_guard = nullptr; // header done; stream per-line below

    // Stream CSV coordinates
    char line[192];
    uint32_t line_num = 0;
    uint32_t valid_pts = 0;

    double first_lat = 0.0, first_lon = 0.0;
    float  first_alt = 0.0f;
    char   first_time[32] = "";
    double last_lat = 0.0, last_lon = 0.0;
    float  last_alt = 0.0f;
    char   last_time[32] = "";
    float  max_alt = -9999.0f;
    float  max_spd = 0.0f;

    while (true) {
        BusGuard line_guard; // perf-fix2.1: one CSV line + its KML point per bus slot
        if (!csv.available()) break;
        int len = csv.readBytesUntil('\n', line, sizeof(line) - 1);
        if (len <= 0) continue;
        if (line[len - 1] == '\r') len--;
        line[len] = '\0';
        line_num++;

        if (line_num == 1) continue; // Skip header

        // Telemetry row:
        // Millis,Date,Time,Fix,Sats,HDOP,Lat,Lon,Alt_m,Speed_kmh,...
        // Indices: 0=Millis, 1=Date, 2=Time, 3=Fix, 4=Sats, 5=HDOP, 6=Lat, 7=Lon, 8=Alt, 9=Speed
        char *p = line;
        char *date_str = nullptr;
        char *time_str = nullptr;
        int   col = 0;
        int   fix = 0;
        double lat = 0.0, lon = 0.0;
        float alt = 0.0f, spd = 0.0f;

        while (p && *p) {
            char *next = strchr(p, ',');
            if (next) *next = '\0';

            if (col == 1) date_str = p;
            else if (col == 2) time_str = p;
            else if (col == 3) fix = atoi(p);
            else if (col == 6) lat = atof(p);
            else if (col == 7) lon = atof(p);
            else if (col == 8) alt = (float)atof(p);
            else if (col == 9) spd = (float)atof(p);

            col++;
            if (!next) break;
            p = next + 1;
        }

        // Validate coordinate bounds and GPS Fix
        if (fix > 0 && lat >= -90.0 && lat <= 90.0 && lon >= -180.0 && lon <= 180.0 && 
            (fabs(lat) > 0.0001 || fabs(lon) > 0.0001)) {
            kml.printf("          %.7f,%.7f,%.1f\n", lon, lat, alt);

            if (valid_pts == 0) {
                first_lat = lat;
                first_lon = lon;
                first_alt = alt;
                if (date_str && time_str) {
                    snprintf(first_time, sizeof(first_time), "%s %s", date_str, time_str);
                }
            }
            last_lat = lat;
            last_lon = lon;
            last_alt = alt;
            if (date_str && time_str) {
                snprintf(last_time, sizeof(last_time), "%s %s", date_str, time_str);
            }
            if (alt > max_alt) max_alt = alt;
            if (spd > max_spd) max_spd = spd;
            valid_pts++;
        }
    }

    {
        BusGuard bus_guard;
        csv.close();
    }

    BusGuard *tail_guard = new BusGuard(); // footer writes + close
    kml.println(F("        </coordinates>"));
    kml.println(F("      </LineString>"));
    kml.println(F("    </Placemark>"));

    // Write Start Waypoint Placemark
    if (valid_pts > 0) {
        kml.println(F("    <Placemark>"));
        kml.println(F("      <name>Takeoff / Start</name>"));
        kml.printf("      <description>Time: %s | Alt: %.1f m</description>\n", 
                   first_time[0] ? first_time : "N/A", first_alt);
        kml.println(F("      <styleUrl>#startPin</styleUrl>"));
        kml.println(F("      <Point>"));
        kml.println(F("        <altitudeMode>absolute</altitudeMode>"));
        kml.printf("        <coordinates>%.7f,%.7f,%.1f</coordinates>\n", 
                   first_lon, first_lat, first_alt);
        kml.println(F("      </Point>"));
        kml.println(F("    </Placemark>"));

        // Write End Waypoint Placemark
        kml.println(F("    <Placemark>"));
        kml.println(F("      <name>Touchdown / End</name>"));
        kml.printf("      <description>Time: %s | Alt: %.1f m | MaxAlt: %.1f m | MaxSpeed: %.1f km/h | Points: %lu</description>\n", 
                   last_time[0] ? last_time : "N/A", last_alt, max_alt, max_spd, (unsigned long)valid_pts);
        kml.println(F("      <styleUrl>#endPin</styleUrl>"));
        kml.println(F("      <Point>"));
        kml.println(F("        <altitudeMode>absolute</altitudeMode>"));
        kml.printf("        <coordinates>%.7f,%.7f,%.1f</coordinates>\n", 
                   last_lon, last_lat, last_alt);
        kml.println(F("      </Point>"));
        kml.println(F("    </Placemark>"));
    }

    kml.println(F("  </Document>"));
    kml.println(F("</kml>"));
    kml.flush();
    size_t kml_size = kml.size();
    kml.close();
    delete tail_guard;

    Serial.printf("[KML] Conversion complete: %s (%lu track points, %u bytes)\n", 
                  kml_path, (unsigned long)valid_pts, (unsigned)kml_size);
    return true;
}

bool FlightLogger::toggleRecording() {
    if (m_recording) {
        stopRecording();
        return false;
    } else {
        return startRecording();
    }
}

void FlightLogger::logSample(const FlightData &data) {
    if (!m_recording) return;

    uint32_t now = millis();
    uint32_t interval_ms = 1000 / RECORDER_RATE_HZ;
    if (now - m_last_log_ms < interval_ms) return;
    m_last_log_ms = now;

    // perf-fix1: hand a snapshot to the Core 0 writer task; never format
    // or touch the SD card on the UI core. If the queue is ever full the
    // sample is dropped and counted (reported at stop) rather than
    // blocking the display.
    if (!m_queue) return;
    LogItem item;
    item.data = data;
    item.now_ms = now;
    if (xQueueSend(m_queue, &item, 0) != pdTRUE) {
        m_dropped++;
    }
}
