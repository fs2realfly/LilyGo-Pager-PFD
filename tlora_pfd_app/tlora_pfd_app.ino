/**
 * @file main.cpp
 * @brief LilyGo T-LoRa Pager - Aviation PFD (Primary Flight Display) & Flight Data Recorder
 * 
 * Hardware:
 *  - ESP32-S3 (240MHz, 16MB Flash, 8MB PSRAM)
 *  - ST7796 2.33" IPS Display (480 x 222)
 *  - Bosch BHI260AP Smart 6-Axis IMU (Hardware Sensor Fusion)
 *  - u-blox MIA-M10Q GNSS Receiver (UART)
 *  - MicroSD Card (FAT32 CSV Logger)
 *  - Rotary Encoder & QWERTY Keyboard
 */

#include <Arduino.h>
#include <LilyGoLib.h>
#include "LilyGo_LoRa_Pager.h"
#include <LV_Helper.h>
#include <bosch/BoschSensorDataHelper.hpp>

#include "config.h"
#include "flight_data.h"
#include "pfd_engine.h"
#include "flight_logger.h"
#include "flight_web_server.h"
#include "bus_lock.h"

// perf-fix2.1: shared SPI bus mutex (display + SD), see bus_lock.h
SemaphoreHandle_t g_bus_mutex = nullptr;

#define SerialGPS Serial1

FlightData g_flight;

// Hardware BHI260AP Quaternion Sensor Fusion Helper
static SensorQuaternion quaternion(instance.sensor);

// Previous altitude & time for VSI calculation
static float    last_alt_m = 0.0f;
static uint32_t last_alt_time_ms = 0;
static float    filtered_vsi_mps = 0.0f;

// Pitch & Roll Trim (Zero calibration)
static float trim_roll_deg = 0.0f;
static float trim_pitch_deg = 0.0f;

// GNSS Core 0 background task & telemetry variables
static volatile uint32_t s_raw_bytes = 0;
static volatile uint8_t  s_satellites_visible = 0;
static volatile uint32_t s_last_gps_byte_ms = 0;
static void gpsCore0Task(void *pvParameters);

// Forward declarations
static void updateSensors();
static void updateGPS();
static void updatePower();
static void handleControls();

void setup() {
    Serial.begin(115200);
    g_bus_mutex = xSemaphoreCreateMutex(); // perf-fix2.1, before any SD/display task
    delay(200);
    Serial.println("\n==========================================");
    Serial.println("  LilyGo T-LoRa Pager - Aviation PFD      ");
    Serial.println("  & Flight Data Recorder                  ");
    Serial.println("==========================================");

    // Initialize Global Flight Telemetry
    g_flight.init();

    // 1. Initialize LilyGo Board HAL (Power, Display, I2C Bus, Keypad, Audio, etc.)
    Serial.println("[Init] Initializing Board HAL...");
    instance.begin(NO_HW_GPS); // Prevent background probe task from conflicting with UART

    // Power on GNSS (MIA-M10Q) and release RESET_N (Keep HIGH for Warm/Hot Start)
    Serial.printf("[Init] Powering GNSS (MIA-M10Q) at RX=%d, TX=%d, Baud=%d...\n", 
                  GPS_RX, GPS_TX, GPS_BAUDRATE);
    instance.powerControl(POWER_GPS, true);
    instance.io.pinMode(EXPANDS_GPS_EN, OUTPUT);
    instance.io.digitalWrite(EXPANDS_GPS_EN, HIGH);
    instance.io.pinMode(EXPANDS_GPS_RST, OUTPUT);
    instance.io.digitalWrite(EXPANDS_GPS_RST, HIGH); // Do NOT pull LOW on boot so satellite ephemeris is preserved!

    // Expand HardwareSerial RX buffer to 4096 bytes (eliminates drops during 30 FPS display flush)
    SerialGPS.setRxBufferSize(4096);
    SerialGPS.begin(GPS_BAUDRATE, SERIAL_8N1, GPS_RX, GPS_TX);

    // Optimize u-blox M10 NMEA output: disable redundant GLL sentence
    SerialGPS.print("$PUBX,40,GLL,0,0,0,0,0,0*5C\r\n");

    // Launch dedicated GPS receiver worker pinned to Core 0 (Display & LVGL run on Core 1)
    xTaskCreatePinnedToCore(
        gpsCore0Task,
        "gps_core0",
        4096,
        NULL,
        5, // High priority to avoid any UART drops
        NULL,
        0  // Pin strictly to Core 0
    );
    Serial.println("[Init] GPS Core 0 background worker running (4096-byte RX buffer).");

    // Set maximum screen brightness for optimal cockpit visibility
    instance.setBrightness(DEVICE_MAX_BRIGHTNESS_LEVEL);

    // 2. perf-fix2: LVGL is NOT initialized anymore. LV_Helper flushed
    //    the PSRAM canvas through 1/6-screen internal buffers (~130 ms
    //    per frame); the engine now pushes framebuffer bands directly.
    Serial.println("[Init] LVGL bypassed (perf-fix2 direct push)");
    // beginLvglHelper(instance);

    // 3. Initialize PFD Graphics Engine
    Serial.println("[Init] Initializing PFD Engine...");
    if (!g_pfd.begin()) {
        Serial.println("[Init] Error: Failed to initialize PFD canvas");
    }

    // 4. Initialize BHI260AP IMU (Hardware Sensor Fusion)
    Serial.println("[Init] Initializing BHI260AP Sensor Fusion (Handheld Cockpit Mode)...");
    if (instance.getDeviceProbe() & HW_BHI260AP_ONLINE) {
        // Enable quaternion fusion at 100 Hz, 0 latency
        quaternion.enable(100.0f, 0);
        Serial.println("[Init] BHI260AP Quaternion Fusion ONLINE (100 Hz, Screen Vertical Facing User)");
    } else {
        Serial.println("[Init] Warning: BHI260AP not detected");
    }

    // 5. Initialize MicroSD Card Flight Data Recorder (Standby: SD RDY)
    Serial.println("[Init] Initializing MicroSD Flight Logger...");
    if (g_logger.begin()) {
        g_flight.sd_mounted = true;
        g_flight.is_recording = false;
        Serial.println("[Init] MicroSD ready. Flight recorder in STANDBY (Press 'Q' or rotary button to record).");
    } else {
        g_flight.sd_mounted = false;
        g_flight.is_recording = false;
    }

    // Setup Rotary Encoder Pins
    pinMode(ROTARY_A, INPUT_PULLUP);
    pinMode(ROTARY_B, INPUT_PULLUP);
    pinMode(ROTARY_C, INPUT_PULLUP); // Encoder button
    pinMode(0, INPUT_PULLUP);        // Boot button

    // 6. QWERTY Keyboard status
    Serial.printf("[Init] QWERTY Keyboard: %s (Q=Record/KML, Z=Wi-Fi On/Off).\n",
                  (instance.getDeviceProbe() & HW_KEYBOARD_ONLINE) ? "ONLINE" : "NOT_FOUND");

    Serial.println("[Init] System Ready. Starting Flight Display Loop...");
}

void loop() {
    uint32_t now = millis();

    // 1. Process LilyGo Board events (Keyboard, battery gauge, power management)
    // perf-fix1: throttled to 50 Hz - the I2C keyboard/gauge scans inside
    // instance.loop() do not need to run on every main-loop iteration.
    static uint32_t last_instance_ms = 0;
    if (now - last_instance_ms >= 20) {
        last_instance_ms = now;
        instance.loop();
    }

    // 2. Read GPS NMEA stream & parse
    // perf-fix1: throttled to 20 Hz - TinyGPS field reads are not free and
    // the underlying data updates at 10 Hz; display smoothing in the PFD
    // engine interpolates between these updates.
    static uint32_t last_gps_ms = 0;
    if (now - last_gps_ms >= 50) {
        last_gps_ms = now;
        updateGPS();
    }

    // 3. Read BHI260AP IMU Euler Angles & Accelerations
    updateSensors();

    // 4. Update Battery & Power status (internally throttled to 1 Hz)
    updatePower();

    // 5. Handle Hardware Controls (Keys 'Q'/'Z', Rotary, Attitude Trim)
    handleControls();

    // 6. Handle Wi-Fi Web Server client requests (if Wi-Fi active)
    g_web_server.loop();

    // 7. Log sample to MicroSD Card (10 Hz; perf-fix1: enqueue only,
    //    the actual SD write happens on Core 0)
    g_logger.logSample(g_flight);

    // 8. Render PFD Frame (Target ~30 FPS; engine may skip settled frames)
    static uint32_t last_render_ms = 0;
    if (now - last_render_ms >= 33) { // 30 FPS interval
        last_render_ms = now;
        g_flight.uptime_ms = now;
        g_pfd.render(g_flight);
    }

    // 9. perf-fix2: push dirty framebuffer bands straight to the panel.
    //    Each band is a full-width strip, contiguous in the framebuffer,
    //    so one pushColors() per band is a single SPI transaction.
    static uint32_t perf_events = 0, perf_bands = 0, perf_us_sum = 0, perf_us_max = 0, perf_last_ms = 0;
    {
        // perf-fix2.3: while KML conversion is running, freeze the
        // display on the [KML...] frame. Pushing during conversion
        // displaced slices of the image (shared SPI bus + SD traffic).
        bool kml_hold = g_flight.kml_converting && g_logger.kmlSpawned();
        uint8_t mask = kml_hold ? 0 : g_pfd.takeDirtyMask();
        bool pushed_top = false;
        if (mask) {
            BusGuard bus_guard; // perf-fix2.1: keep Core 0 SD transfers out of the push
            uint32_t push_t0 = micros();
            uint8_t bands = 0;
            for (uint8_t b = 0; b < 3; b++) {
                if (!(mask & (1u << b))) continue;
                // perf-fix2.2: push the band in staged chunks from
                // internal RAM (framebuffer is never swapped in place,
                // so the fix2.1 colour-toggle class of bug is gone too).
                int chunks = g_pfd.bandChunkCount(b);
                for (int c = 0; c < chunks; c++) {
                    uint16_t y, h;
                    uint16_t *px = g_pfd.stageChunk(b, c, y, h);
                    if (px) instance.pushColors(0, y, PFD_SCREEN_WIDTH, h, px);
                }
                bands++;
                if (mask & (1u << PFDEngine::BAND_TOP)) pushed_top = true;
            }
            uint32_t push_us = micros() - push_t0;
            perf_events++;
            perf_bands += bands;
            perf_us_sum += push_us;
            if (push_us > perf_us_max) perf_us_max = push_us;
        }
        if (perf_last_ms == 0) perf_last_ms = now;
        if (now - perf_last_ms >= 5000 && perf_events > 0) {
            Serial.printf("[PERF] push avg %.2f ms max %.2f ms events %lu bands %lu\n",
                          perf_us_sum / 1000.0f / perf_events, perf_us_max / 1000.0f,
                          (unsigned long)perf_events, (unsigned long)perf_bands);
            perf_events = 0;  perf_bands = 0;  perf_us_sum = 0;  perf_us_max = 0;
            perf_last_ms = now;
        }
        // perf-fix2.3: the [KML...] frame is on screen now; start the
        // conversion (pushes are held from the next iteration on).
        if (pushed_top && g_flight.kml_converting && !g_logger.kmlSpawned()) {
            g_logger.beginKmlConversion();
        }
    }

    delay(2);
}

static void updateSensors() {
    if (quaternion.hasUpdated()) {
        quaternion.toEuler();
        float raw_sensor_pitch = quaternion.getPitch();
        float raw_sensor_roll  = quaternion.getRoll();
        float raw_sensor_hdg   = quaternion.getHeading();

        // In Landscape Cockpit mode (display is landscape 480x222, rotated 90 deg from native portrait):
        // 1. Sensor Roll axis is along the 480px width -> maps to Cockpit Pitch (nose up/down)
        // 2. Sensor Pitch axis is along the 222px height -> maps to Cockpit Roll (bank left/right)
        // 3. Tilting device upright facing user offsets pitch by +90 deg relative to table-flat:
        //    Inverting sign ensures: Pitch Up (nose up/climb) is positive (+), Pitch Down (nose down/dive) is negative (-).
        float calc_pitch = -(raw_sensor_roll + 90.0f);
        float calc_roll  = raw_sensor_pitch;

        // Bosch BHI260AP Euler yaw is counter-clockwise positive (+90 = West/Left turn),
        // whereas aviation navigation heading is clockwise positive (+90 = East/Right turn).
        // Invert sign, apply landscape mounting offset (+90.0 deg), and normalize to [0.0, 360.0)
        // to ensure true aviation forward heading alignment.
        float calc_hdg = -raw_sensor_hdg + IMU_MOUNT_HEADING_OFFSET_DEG;
        while (calc_hdg < 0.0f)    calc_hdg += 360.0f;
        while (calc_hdg >= 360.0f) calc_hdg -= 360.0f;

        g_flight.pitch = calc_pitch - trim_pitch_deg;
        g_flight.roll  = calc_roll - trim_roll_deg;
        g_flight.heading_imu = calc_hdg;
    }

    // Fetch Accelerometer values if supported
    float ax = 0.0f, ay = 0.0f, az = 1.0f;
    #ifdef USING_BHI260_SENSOR
    // In level flight: ax ~ 0, ay ~ 0, az ~ +1.0g
    // During turns: lateral ay reflects centrifugal/slip load
    g_flight.updateGForces(ax, ay, az);
    #endif
}

static void gpsCore0Task(void *pvParameters) {
    char nmea_line[96];
    uint8_t nmea_idx = 0;
    uint8_t gsv_beidou = 0, gsv_gps = 0, gsv_galileo = 0;

    while (1) {
        while (SerialGPS.available()) {
            int c = SerialGPS.read();
            s_raw_bytes++;
            s_last_gps_byte_ms = millis();
            instance.gps.encode((char)c);

            // GSV visible satellite tracking
            if (c == '$') {
                nmea_idx = 0;
                nmea_line[nmea_idx++] = (char)c;
            } else if (nmea_idx > 0 && nmea_idx < (sizeof(nmea_line) - 1)) {
                if (c == '\r' || c == '\n') {
                    nmea_line[nmea_idx] = '\0';
                    if (nmea_idx > 10 && nmea_line[3] == 'G' && nmea_line[4] == 'S' && nmea_line[5] == 'V') {
                        char *p = strchr(nmea_line, ',');
                        if (p) p = strchr(p + 1, ','); // skip total_msgs
                        if (p) p = strchr(p + 1, ','); // skip msg_num
                        if (p) {
                            int total_sats = atoi(p + 1);
                            if (nmea_line[1] == 'B' || nmea_line[2] == 'B') gsv_beidou = total_sats;
                            else if (nmea_line[1] == 'P' || nmea_line[2] == 'P') gsv_gps = total_sats;
                            else if (nmea_line[1] == 'A' || nmea_line[2] == 'A') gsv_galileo = total_sats;
                        }
                    }
                    nmea_idx = 0;
                } else {
                    nmea_line[nmea_idx++] = (char)c;
                }
            }
        }

        uint8_t total_vis = gsv_beidou + gsv_gps + gsv_galileo;
        if (total_vis > 0) {
            s_satellites_visible = total_vis;
        }

        // Sleep 5ms, yielding to other Core 0 idle tasks
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}

static void updateGPS() {
    static uint32_t s_last_gps_log = 0;
    uint32_t now = millis();

    // Link activity check (received bytes within last 2.5 seconds)
    g_flight.gps_connected = (s_raw_bytes > 50 && (now - s_last_gps_byte_ms < 2500));
    g_flight.satellites_visible = s_satellites_visible;

    // Satellites used in navigation solution (GGA field 7)
    uint32_t sats_used = instance.gps.satellites.isValid() ? instance.gps.satellites.value() : 0;
    g_flight.satellites = (uint8_t)sats_used;
    g_flight.hdop = instance.gps.hdop.isValid() ? (float)instance.gps.hdop.hdop() : 99.9f;

    // Fix Detection: Valid lat/lon AND fresh within 2.5 seconds AND fix quality / satellites
    bool has_location = instance.gps.location.isValid() && (instance.gps.location.age() < 2500);
    g_flight.gps_fixed = has_location && (g_flight.satellites >= 3);

    // Unconditional UTC Time & Date extraction (Atomic satellite time locks before 3D position lock)
    if (instance.gps.time.isValid() && instance.gps.time.age() < 2500) {
        g_flight.utc_hour   = instance.gps.time.hour();
        g_flight.utc_minute = instance.gps.time.minute();
        g_flight.utc_second = instance.gps.time.second();
        g_flight.utc_millis = 0;
    }
    if (instance.gps.date.isValid() && instance.gps.date.age() < 2500) {
        g_flight.utc_year  = instance.gps.date.year();
        g_flight.utc_month = instance.gps.date.month();
        g_flight.utc_day   = instance.gps.date.day();
    }

    if (g_flight.gps_fixed) {
        g_flight.fix_type = (g_flight.satellites >= 4) ? 3 : 2;
        g_flight.latitude  = instance.gps.location.lat();
        g_flight.longitude = instance.gps.location.lng();

        // Altitude
        if (instance.gps.altitude.isValid() && instance.gps.altitude.age() < 2500) {
            float alt_m = (float)instance.gps.altitude.meters();
            g_flight.altitude_gps_m  = alt_m;
            g_flight.altitude_gps_ft = alt_m * METERS_TO_FEET;

            // Compute Vertical Speed Indicator (VSI) in m/s and ft/min
            if (last_alt_time_ms > 0 && (now - last_alt_time_ms) >= 200) {
                float dt = (now - last_alt_time_ms) / 1000.0f;
                float raw_vsi = (alt_m - last_alt_m) / dt;
                
                // Exponential low-pass filter to smooth GPS vertical noise
                filtered_vsi_mps = 0.7f * filtered_vsi_mps + 0.3f * raw_vsi;
                g_flight.vertical_speed_mps = filtered_vsi_mps;
                g_flight.vertical_speed_fpm = filtered_vsi_mps * 196.85f; // m/s to ft/min

                last_alt_m = alt_m;
                last_alt_time_ms = now;
            } else if (last_alt_time_ms == 0) {
                last_alt_m = alt_m;
                last_alt_time_ms = now;
            }
        }

        // Ground Speed
        if (instance.gps.speed.isValid() && instance.gps.speed.age() < 2500) {
            float spd_kmh = (float)instance.gps.speed.kmph();
            g_flight.ground_speed_kmh = spd_kmh;
            g_flight.ground_speed_kts = spd_kmh * KPH_TO_KNOTS;
        }

        // Ground Track Heading: use true GPS course if available, fallback to IMU heading
        if (instance.gps.course.isValid() && instance.gps.course.age() < 2500) {
            g_flight.ground_track = (float)instance.gps.course.deg();
        } else {
            g_flight.ground_track = g_flight.heading_imu;
        }
    } else {
        // Fix type 1 = Atomic Time Synced, 0 = Searching
        g_flight.fix_type = (g_flight.utc_year > 0) ? 1 : 0;
    }

    // Periodic GPS & IMU Telemetry Log (every 2s)
    if (now - s_last_gps_log >= 2000) {
        s_last_gps_log = now;
        uint32_t total_chars = instance.gps.charsProcessed();
        const char *status_str = g_flight.gps_fixed ? (g_flight.fix_type == 3 ? "3D_FIX" : "2D_FIX") 
                                                    : (g_flight.fix_type == 1 ? "TIME_SYNC" : "ACQUIRING");
        Serial.printf("[GPS] Raw: %u | Processed: %u | Status: %s | Sats Used: %u | Sats Visible: %u | HDOP: %.1f | Time: %02d:%02d:%02d UTC (Age:%u ms) | Date: %04d-%02d-%02d (Age:%u ms)\n",
                      s_raw_bytes, total_chars, status_str,
                      g_flight.satellites, g_flight.satellites_visible, g_flight.hdop,
                      g_flight.utc_hour, g_flight.utc_minute, g_flight.utc_second, (unsigned)instance.gps.time.age(),
                      g_flight.utc_year, g_flight.utc_month, g_flight.utc_day, (unsigned)instance.gps.date.age());
        quaternion.toEuler();
        Serial.printf("[IMU] Cockpit P:%+.1f R:%+.1f H:%.1f | RawSensor P:%+.1f R:%+.1f H:%.1f\n",
                      g_flight.pitch, g_flight.roll, g_flight.heading_imu,
                      quaternion.getPitch(), quaternion.getRoll(), quaternion.getHeading());
    }
}

static uint8_t estimateBatteryPercentFromVoltage(float mv) {
    if (mv >= 4200.0f) return 100;
    if (mv <= 3200.0f) return 0;
    // Standard Li-ion OCV discharge curve: {mV, percent}
    static const struct { uint16_t mv; uint8_t pct; } curve[] = {
        {3200, 0},
        {3450, 5},
        {3680, 10},
        {3740, 20},
        {3770, 30},
        {3790, 40},
        {3820, 50},
        {3870, 60},
        {3920, 70},
        {3980, 80},
        {4060, 90},
        {4200, 100}
    };
    for (size_t i = 1; i < sizeof(curve) / sizeof(curve[0]); ++i) {
        if (mv <= curve[i].mv) {
            float range = (float)(curve[i].mv - curve[i - 1].mv);
            float frac = (mv - (float)curve[i - 1].mv) / range;
            return (uint8_t)(curve[i - 1].pct + frac * (curve[i].pct - curve[i - 1].pct));
        }
    }
    return 100;
}

static void updatePower() {
    static uint32_t last_pwr_check = 0;
    uint32_t now = millis();
    if (now - last_pwr_check < 1000) return;
    last_pwr_check = now;

    float batt_mv = 0.0f;
    float batt_soc = 0.0f;
    bool has_valid_gauge = false;

    // 1. Try TI BQ27220 Fuel Gauge
    if (instance.getDeviceProbe() & HW_GAUGE_ONLINE) {
        if (instance.gauge.refresh()) {
            batt_mv = (float)instance.gauge.getVoltage();
            batt_soc = (float)instance.gauge.getStateOfCharge();
            if (batt_mv >= 2500.0f) {
                has_valid_gauge = true;
            }
        }
    }

    // 2. Fallback to TI BQ25896 PMIC (instance.ppm) if gauge is offline or reading invalid voltage
    if (!has_valid_gauge && (instance.getDeviceProbe() & HW_PMU_ONLINE)) {
        float pmu_mv = (float)instance.ppm.getBattVoltage();
        if (pmu_mv >= 2500.0f) {
            batt_mv = pmu_mv;
        }
    }

    // 3. Update global flight telemetry
    if (batt_mv >= 2500.0f) {
        g_flight.battery_volts = batt_mv / 1000.0f;
        if (has_valid_gauge && batt_soc > 0.0f && batt_soc <= 100.0f) {
            g_flight.battery_percent = (uint8_t)batt_soc;
        } else {
            g_flight.battery_percent = estimateBatteryPercentFromVoltage(batt_mv);
        }
    } else {
        g_flight.battery_volts = 0.0f;
        g_flight.battery_percent = 0;
    }

    // 4. Update Charging / External USB Power status via BQ25896 (ppm)
    if (instance.getDeviceProbe() & HW_PMU_ONLINE) {
        g_flight.is_charging = instance.ppm.isCharging();
    } else {
        g_flight.is_charging = false;
    }
}

static void handleControls() {
    static uint32_t last_btn_check = 0;
    static uint32_t boot_press_start = 0;
    static bool boot_was_pressed = false;

    uint32_t now = millis();
    if (now - last_btn_check < 40) return;
    last_btn_check = now;

    // 1. QWERTY Keyboard Handling:
    // Key 'Q' / 'q': Start/Stop Flight Recording (CSV + KML conversion)
    // Key 'Z' / 'z': Wi-Fi ON/OFF Toggle (Web Flight Manager SoftAP)
    char key = 0;
    while (instance.getKeyChar(&key) == KB_PRESSED) {
        if (key == 'q' || key == 'Q') {
            bool rec = g_logger.toggleRecording();
            Serial.printf("[Control] Key 'Q' pressed -> Flight Recording: %s\n", rec ? "ON" : "OFF");
        } else if (key == 'z' || key == 'Z') {
            bool wf = g_web_server.toggle();
            Serial.printf("[Control] Key 'Z' pressed -> Wi-Fi: %s (IP: %s)\n", 
                          wf ? "ON" : "OFF", wf ? g_web_server.getIP().toString().c_str() : "OFF");
        }
    }

    // 2. Rotary Center Button (GPIO 7): Quick toggle for Flight Recording
    if (digitalRead(ROTARY_C) == LOW) {
        bool rec = g_logger.toggleRecording();
        Serial.printf("[Control] Rotary button pressed: Recording toggled: %s\n", rec ? "ON" : "OFF");
        delay(200); // Debounce
    }

    // 3. BOOT Button (GPIO 0): Short press = Level Attitude Trim, Long press (>=2s) = Power Off / Deep Sleep
    if (digitalRead(0) == LOW) {
        if (!boot_was_pressed) {
            boot_was_pressed = true;
            boot_press_start = now;
        } else if (now - boot_press_start >= POWER_OFF_HOLD_TIME_MS) {
            // Held for 2 seconds -> Power Off / Deep Sleep
            Serial.println("\n[Power] Long press detected on BOOT button (2s).");
            Serial.println("[Power] Powering off device... Press physical PWR or BOOT button to turn back on.");
            instance.setBrightness(0);
            delay(100);

            // Attempt hardware Ship Mode via BQ25896 PMIC (cuts battery to 26uA)
            XPowersPPM pmic;
            if (pmic.init(Wire, SDA, SCL, BQ25896_SLAVE_ADDRESS)) {
                pmic.shutdown();
            }

            // Fallback to ESP32 deep sleep (wake with BOOT button)
            instance.sleep(WAKEUP_SRC_BOOT_BUTTON);
            boot_was_pressed = false;
        }
    } else {
        if (boot_was_pressed) {
            uint32_t duration = now - boot_press_start;
            boot_was_pressed = false;
            // Short press: Zero/calibrate attitude trim
            if (duration >= 50 && duration < POWER_OFF_HOLD_TIME_MS) {
                trim_roll_deg  += g_flight.roll;
                trim_pitch_deg += g_flight.pitch;
                Serial.printf("[Control] Attitude Trimmed. Offset: Roll=%.2f Pitch=%.2f\n", 
                              trim_roll_deg, trim_pitch_deg);
            }
        }
    }
}
