/**
 * @file flight_logger.h
 * @brief High-speed Flight Data Recorder (Black Box) for MicroSD card
 */

#pragma once

#include <Arduino.h>
#include <FS.h>
#include <SD.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/task.h>
#include "config.h"
#include "flight_data.h"

class FlightLogger {
public:
    FlightLogger();
    ~FlightLogger();

    /**
     * @brief Initialize SD card and create logs directory
     * @return true if SD card mounted and directory ready
     */
    bool begin();

    /**
     * @brief Start a new flight recording session
     * @return true if new log file created successfully
     */
    bool startRecording();

    /**
     * @brief Stop current flight recording session and flush data
     */
    void stopRecording();

    /**
     * @brief Toggle recording on/off
     */
    bool toggleRecording();

    /**
     * @brief Log a telemetry sample to buffer / SD card
     * @param data Current flight telemetry
     */
    void logSample(const FlightData &data);

    /**
     * @brief Check if recording is currently active
     */
    bool isRecording() const { return m_recording; }

    /**
     * @brief Check if SD card is mounted
     */
    bool isMounted() const { return m_mounted; }

    /**
     * @brief Get active log filename
     */
    const char* getFileName() const { return m_filename; }

    /**
     * @brief Convert a recorded flight CSV file to Google Earth KML format
     * @param csv_path Full path to input CSV file on SD card
     * @param kml_path Full path to output KML file on SD card
     * @return true if conversion succeeded
     */
    bool convertCsvToKml(const char *csv_path, const char *kml_path);

    /**
     * @brief Get count of logged records
     */
    uint32_t getRecordCount() const { return m_records_written; }

private:
    bool     m_mounted;
    bool     m_recording;
    File     m_file;
    char     m_filename[48];
    volatile uint32_t m_records_written;
    uint32_t m_last_log_ms;
    uint32_t m_last_flush_ms;

    // ---- perf-fix1: SD writing and KML conversion moved off the UI core ----
    // logSample() (UI core) only enqueues a snapshot; a writer task pinned
    // to Core 0 formats and writes rows, so SD flush latency never stalls
    // rendering. KML conversion runs in its own Core 0 task after stop.
    struct LogItem {
        FlightData data;
        uint32_t   now_ms;
    };
    struct KmlJob {
        FlightLogger *self;
        char csv[64];
        char kml[64];
    };
    QueueHandle_t m_queue = nullptr;
    volatile bool m_writer_busy = false;
    volatile bool m_kml_busy = false;
    volatile uint32_t m_dropped = 0;
    static void writerTaskTrampoline(void *arg);
    static void kmlTaskTrampoline(void *arg);
    void writerTaskLoop();
    bool drainQueue(uint32_t timeout_ms);
};

extern FlightLogger g_logger;
