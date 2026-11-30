/**
 * @file config.h
 * @brief Configuration parameters for T-LoRa Pager PFD & Flight Data Recorder
 */

#pragma once

#include <Arduino.h>

// ==========================================
// Display Dimensions & Layout
// ==========================================
#define PFD_SCREEN_WIDTH        480
#define PFD_SCREEN_HEIGHT       222

// Attitude display boundaries
#define PFD_TOP_BAR_HEIGHT      22
#define PFD_BOTTOM_BAR_HEIGHT   26

#define PFD_ATTITUDE_X_MIN      72
#define PFD_ATTITUDE_X_MAX      408
#define PFD_ATTITUDE_WIDTH      (PFD_ATTITUDE_X_MAX - PFD_ATTITUDE_X_MIN) // 336 px

#define PFD_ATTITUDE_Y_MIN      PFD_TOP_BAR_HEIGHT                        // 22 px
#define PFD_ATTITUDE_Y_MAX      (PFD_SCREEN_HEIGHT - PFD_BOTTOM_BAR_HEIGHT) // 196 px
#define PFD_ATTITUDE_HEIGHT     (PFD_ATTITUDE_Y_MAX - PFD_ATTITUDE_Y_MIN) // 174 px

#define PFD_CENTER_X            240
#define PFD_CENTER_Y            109

// Tape dimensions
#define PFD_SPEED_TAPE_WIDTH    72
#define PFD_ALT_TAPE_WIDTH      72
#define PFD_VSI_TAPE_WIDTH      16

// ==========================================
// Attitude Display Parameters
// ==========================================
#define PFD_PIXELS_PER_DEG_PITCH 2.5f    // 2.5 pixels per degree of pitch
#define PFD_PITCH_LADDER_STEP    5      // Draw ladder bar every 5 degrees
#define PFD_PITCH_LADDER_MAX     30     // Visible pitch range +/- 30 degrees
#define PFD_ROLL_ARC_RADIUS      75     // Radius of roll pointer arc in pixels

// Attitude calibration / orientation offsets
#define PFD_INVERT_ROLL          false
#define PFD_INVERT_PITCH         false
#define PFD_ROLL_OFFSET_DEG      0.0f
#define PFD_PITCH_OFFSET_DEG     0.0f

// ==========================================
// IMU Mounting & Handheld Cockpit Orientation
// ==========================================
// Handheld orientation: device held vertically facing user (screen perpendicular to horizontal plane).
// Rotating by -90 degrees around Y (pitch axis) converts vertical upright position
// to baseline level flight (Pitch = 0, Roll = 0).
#define IMU_HANDHELD_VERTICAL_MODE true
#define IMU_MOUNT_PITCH_OFFSET_DEG (-90.0f)
#define IMU_MOUNT_HEADING_OFFSET_DEG (+90.0f) // Landscape mount offset (+90 deg aligns PFD forward heading)


// ==========================================
// Performance / Smoothness (perf-fix1)
// ==========================================
// Display-side smoothing time constants (exponential follow, dt-based).
// Attitude follows fast; tape values (GPS-rate) follow slower so 10 Hz
// GPS steps are interpolated into continuous motion at render rate.
#define PFD_SMOOTH_TAU_ATT_MS    45.0f   // pitch / roll
#define PFD_SMOOTH_TAU_TAPE_MS   120.0f  // speed / altitude / VSI
#define PFD_SMOOTH_TAU_HDG_MS    100.0f  // heading (circular, sin/cos)

// A frame is skipped entirely (no redraw, no LCD flush) when every
// displayed value moved less than these epsilons since the last drawn
// frame and the status bars are not due for their periodic refresh.
#define PFD_EPS_ATT_DEG          0.02f
#define PFD_EPS_TAPE             0.02f
#define PFD_EPS_HDG_DEG          0.05f

// Top status bar refresh interval (clock is 1 s, REC blink is 500 ms;
// 250 ms keeps both exact while cutting 29 of 30 redraws).
#define PFD_TOP_BAR_INTERVAL_MS  250

// Serial perf summary interval: [PERF] fps / render ms / flush ms.
#define PFD_PERF_LOG_INTERVAL_MS 5000
// perf-fix2.2: rows per internal-RAM staging chunk for direct push
#define PFD_STAGE_ROWS          48

// ==========================================
// Units & Scaling
// ==========================================
// Speed: 0 = Knots, 1 = km/h, 2 = mph
#define PFD_SPEED_UNIT_KNOTS     0
#define PFD_SPEED_UNIT_KMH       1
#define PFD_SPEED_UNIT_MPH       2
#define PFD_SPEED_UNIT           PFD_SPEED_UNIT_KNOTS

// Altitude: 0 = Feet, 1 = Meters
#define PFD_ALT_UNIT_FEET        0
#define PFD_ALT_UNIT_METERS      1
#define PFD_ALT_UNIT             PFD_ALT_UNIT_FEET

// Conversion constants
#define MPS_TO_KNOTS             1.943844f
#define KPH_TO_KNOTS             0.539957f
#define METERS_TO_FEET           3.28084f
#define FEET_TO_METERS           0.3048f

// ==========================================
// Flight Recorder (SD Card Black Box)
// ==========================================
#define RECORDER_LOG_DIR         "/flight_logs"
#define RECORDER_RATE_HZ         10      // 10 Hz logging frequency
#define RECORDER_FLUSH_INTERVAL  50      // Flush to SD every 50 records (5 seconds)

// ==========================================
// Color Definitions (RGB565)
// ==========================================
#define PFD_COLOR_SKY            0x3C7D  // ui-fix1: brighter azure (ref #3E8FE8)  // Garmin Deep Aviation Cyan Blue
#define PFD_COLOR_GROUND         0x8B29  // ui-fix1: lighter earth brown (ref #8B6748)  // Aviation Earth Brown
#define PFD_COLOR_HORIZON        0xFFFF  // Horizon Dividing Line
#define PFD_COLOR_AIRCRAFT       0xFE87  // ui-fix1: warm yellow (ref #FFD23F)  // Bright Yellow Miniature Aircraft
#define PFD_COLOR_TAPE_BG        0x1A75  // ui-fix1: royal blue tapes (ref #1D4EAF), was dark charcoal
#define PFD_COLOR_TAPE_BLUE_D    0x11AF  // ui-fix1: darker royal blue (ref #14377D), VSI strip
#define PFD_COLOR_SLATE          0x9D99  // ui-fix1: light slate (ref #9FB3C8), secondary text  // Very Dark Charcoal for Tape Background
#define PFD_COLOR_TAPE_BORDER    0x9D99  // ui-fix1: light slate  // Slate Grey
#define PFD_COLOR_TEXT_WHITE     0xFFFF
#define PFD_COLOR_TEXT_YELLOW    0xFE87
#define PFD_COLOR_TEXT_GREEN     0x370C  // ui-fix1: value green (ref #35E065)
#define PFD_COLOR_TEXT_RED       0xF800
#define PFD_COLOR_TEXT_AMBER     0xFDA0
#define PFD_COLOR_TEXT_CYAN      0x4EDD  // ui-fix1: label cyan (ref #4FD8E8)  // Electric Aviation Cyan for Units & Annunciators
#define PFD_COLOR_ORANGE_RED     0xFAA0  // Vivid Aviation Orange-Red (#FF5500)
#define PFD_COLOR_VSI_BAR        0x370C
#define PFD_COLOR_SLIP_BALL      0xFFFF

// ==========================================
// GNSS / GPS Configuration (u-blox MIA-M10Q)
// ==========================================
// Hardware wiring for T-LoRa Pager:
// Net GPS_TX (MIA-M10Q TX) -> ESP32 GPIO 4 (ESP32 RX)
// Net GPS_RX (MIA-M10Q RX) -> ESP32 GPIO 12 (ESP32 TX)
#undef GPS_RX
#undef GPS_TX
#define GPS_RX                   4
#define GPS_TX                   12
#define GPS_BAUDRATE             38400   // MIA-M10Q factory default baud rate

// ==========================================
// Power & Shutdown Configuration
// ==========================================
#define POWER_OFF_HOLD_TIME_MS   2000    // Hold BOOT button for 2s to power off into Ship Mode

// ==========================================
// Wi-Fi & Web Flight Data Manager
// ==========================================
#define WIFI_AP_SSID             "TLora-Flight-Data"
#define WIFI_AP_PASSWORD         "12345678"
#define WIFI_AP_CHANNEL          1
#define WIFI_AP_MAX_CONN         4
#define WIFI_WEB_PORT            80
