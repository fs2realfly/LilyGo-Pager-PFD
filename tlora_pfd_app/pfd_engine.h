/**
 * @file pfd_engine.h
 * @brief High-performance Primary Flight Display (PFD) graphics engine for LilyGo T-LoRa Pager
 */

#pragma once

#include <Arduino.h>
#include <lvgl.h>
#include "config.h"
#include "flight_data.h"

class PFDEngine {
public:
    PFDEngine();
    ~PFDEngine();

    /**
     * @brief Initialize PFD display canvas and graphics buffers in PSRAM
     * @param parent LVGL parent object (typically lv_screen_active())
     * @return true if initialized successfully
     */
    bool begin(lv_obj_t *parent = nullptr);

    /**
     * @brief Render a complete PFD frame using current flight telemetry
     * @param data Reference to current flight data
     */
    void render(const FlightData &data);

    // perf-fix2: LVGL is bypassed. render() only draws into the PSRAM
    // framebuffer and marks dirty bands; the caller pushes each dirty
    // band straight to the panel via LilyGoLoRaPager::pushColors().
    // Bands are full-width horizontal strips (contiguous in the fb):
    //   BAND_TOP: status bar   BAND_MID: attitude + tapes   BAND_BOT: compass
    static constexpr uint8_t BAND_TOP = 0;
    static constexpr uint8_t BAND_MID = 1;
    static constexpr uint8_t BAND_BOT = 2;
    uint8_t  takeDirtyMask();
    void     bandRect(uint8_t band, uint16_t &y0, uint16_t &y1) const;
    // perf-fix2.2: staged push. The framebuffer itself is never swapped
    // or pushed directly (PSRAM passes were the hidden cost in fix2/2.1);
    // each band is copied chunk-wise into an internal-RAM staging buffer
    // WITH the RGB565 byte swap applied, and the caller pushes the chunk
    // from fast internal RAM.
    int       bandChunkCount(uint8_t band) const;
    uint16_t *stageChunk(uint8_t band, int chunk, uint16_t &y, uint16_t &h);

    /**
     * @brief Get pointer to underlying LVGL canvas object
     */
    lv_obj_t* getCanvas() const { return m_canvas; }

private:
    lv_obj_t *m_canvas;      // perf-fix2: unused (kept for ABI compat)
    uint16_t *m_framebuffer; // 480 x 222 x 2 bytes (RGB565)
    uint8_t   m_dirty_mask = 0;  // perf-fix2: dirty band bitmask
    uint16_t *m_stage = nullptr; // perf-fix2.2: internal-RAM staging buffer
    void markDirty(uint8_t band) { m_dirty_mask |= (uint8_t)(1u << band); }

    // ---- perf-fix1: display smoothing + frame-skip state ----
    bool     m_smooth_init = false;
    float    m_f_pitch = 0.0f, m_f_roll = 0.0f;      // filtered attitude
    float    m_f_speed = 0.0f, m_f_alt = 0.0f, m_f_vsi = 0.0f; // filtered tapes
    float    m_f_hdg_sin = 0.0f, m_f_hdg_cos = 1.0f; // filtered heading (circular)
    float    m_d_pitch = 0.0f, m_d_roll = 0.0f;      // last *drawn* values
    float    m_d_speed = 0.0f, m_d_alt = 0.0f, m_d_vsi = 0.0f, m_d_hdg = 0.0f;
    float    m_d_slip = 0.0f;
    uint32_t m_last_frame_ms = 0;
    uint32_t m_last_bar_ms = 0;
    // ---- perf-fix1: frame timing stats ----
    uint32_t m_perf_frames = 0, m_perf_skipped = 0;
    uint32_t m_perf_render_us_sum = 0, m_perf_render_us_max = 0;
    uint32_t m_perf_last_log_ms = 0;

    // Sub-component renderers
    void drawAttitudeHorizon(float pitch, float roll);
    void drawPitchLadder(float pitch, float roll);
    void drawAircraftSymbol();
    void drawRollScale(float roll, float slip_accel_y);
    void drawSpeedTape(float speed, int unit);
    void drawAltitudeTape(float altitude, int unit, float vsi_fpm);
    void drawAttitudeInfo(int heading, float altitude, int unit);
    void drawVSI(float vsi);
    void drawCompassTape(float heading);
    void drawTopStatusBar(const FlightData &data);
    void drawBottomInfoBar(const FlightData &data);

    // Fast 2D Drawing primitives
    void drawPixel(int x, int y, uint16_t color);
    void drawLine(int x0, int y0, int x1, int y1, uint16_t color);
    void drawThickLine(int x0, int y0, int x1, int y1, int width, uint16_t color);
    void drawFastHLine(int x, int y, int w, uint16_t color);
    void drawFastVLine(int x, int y, int h, uint16_t color);
    void fillRect(int x, int y, int w, int h, uint16_t color);
    void drawRect(int x, int y, int w, int h, uint16_t color);

    // Text & Number Drawing
    void drawChar(int x, int y, char c, uint16_t fg_color, uint16_t bg_color, uint8_t size = 1);
    void drawString(int x, int y, const char *str, uint16_t fg_color, uint16_t bg_color, uint8_t size = 1);
    void drawRotatedString(int cx, int cy, float angle_rad, const char *str, uint16_t fg_color, uint16_t bg_color);
};

extern PFDEngine g_pfd;
