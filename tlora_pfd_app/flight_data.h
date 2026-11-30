/**
 * @file flight_data.h
 * @brief Unified telemetry data structure for Aviation PFD and Flight Recorder
 */

#pragma once

#include <Arduino.h>

struct FlightData {
    // ==========================================
    // Attitude & Inertial Dynamics (BHI260AP)
    // ==========================================
    float roll;             // Bank angle: -180.0 to +180.0 deg (+ = right wing down)
    float pitch;            // Pitch angle: -90.0 to +90.0 deg (+ = nose up)
    float heading_imu;      // Magnetic / IMU Heading: 0.0 to 359.9 deg
    float roll_rate;        // Angular velocity around roll axis (deg/s)
    float pitch_rate;       // Angular velocity around pitch axis (deg/s)
    float yaw_rate;         // Angular velocity around yaw axis (deg/s)
    float accel_x;          // Forward/Backward acceleration (g)
    float accel_y;          // Lateral acceleration (g) -> drives Turn & Slip ball
    float accel_z;          // Vertical acceleration (g) -> G-meter
    float g_load;           // Total/vertical G force (+1.0 at level flight)
    float max_g;            // Peak positive G recorded this session
    float min_g;            // Peak negative G recorded this session

    // ==========================================
    // GNSS Navigation & Position (MIA-M10Q)
    // ==========================================
    bool     gps_fixed;     // Satellite fix established
    uint8_t  fix_type;      // 0 = None, 2 = 2D Fix, 3 = 3D Fix
    uint8_t  satellites;    // Number of satellites used in fix
    uint8_t  satellites_visible; // Number of satellites tracked in view (GSV)
    bool     gps_connected; // True when GPS UART link is actively receiving packets
    float    hdop;          // Horizontal Dilution of Precision
    double   latitude;      // Decimal degrees (+ = North)
    double   longitude;     // Decimal degrees (+ = East)
    float    altitude_gps_m;// GPS altitude (meters MSL)
    float    altitude_gps_ft;// GPS altitude (feet MSL)
    float    ground_speed_kmh;// Ground speed (km/h)
    float    ground_speed_kts;// Ground speed (knots)
    float    ground_track;  // GPS ground track angle (0.0 to 359.9 deg)
    float    vertical_speed_mps; // Climb/Descent rate (m/s)
    float    vertical_speed_fpm; // Climb/Descent rate (feet/minute)

    // UTC Date & Time
    uint16_t utc_year;
    uint8_t  utc_month;
    uint8_t  utc_day;
    uint8_t  utc_hour;
    uint8_t  utc_minute;
    uint8_t  utc_second;
    uint16_t utc_millis;

    // ==========================================
    // System Status & Flight Data Recorder
    // ==========================================
    bool     sd_mounted;    // MicroSD card inserted and ready
    bool     is_recording;  // Black box logging active
    bool     kml_converting; // Background KML conversion running (perf-fix1)
    uint32_t log_count;     // Number of flight records saved
    char     current_logfile[48]; // Active log file name
    float    battery_volts; // Battery terminal voltage (V)
    uint8_t  battery_percent; // Battery SOC (0 - 100%)
    bool     is_charging;   // External USB power connected
    bool     wifi_enabled;        // Wi-Fi AP active
    char     wifi_ip[16];         // Wi-Fi AP IP address (e.g. "192.168.4.1")
    char     wifi_ssid[32];       // Wi-Fi AP SSID
    uint32_t uptime_ms;     // System uptime in milliseconds

    void init() {
        memset(this, 0, sizeof(FlightData));
        g_load = 1.0f;
        max_g  = 1.0f;
        min_g  = 1.0f;
        strncpy(wifi_ip, "192.168.4.1", sizeof(wifi_ip) - 1);
        strncpy(wifi_ssid, "TLora-Flight-Data", sizeof(wifi_ssid) - 1);
    }

    void updateGForces(float ax, float ay, float az) {
        accel_x = ax;
        accel_y = ay;
        accel_z = az;
        g_load = sqrtf(ax * ax + ay * ay + az * az);
        if (g_load > max_g) max_g = g_load;
        if (g_load < min_g && g_load > 0.01f) min_g = g_load;
    }
};

extern FlightData g_flight;
