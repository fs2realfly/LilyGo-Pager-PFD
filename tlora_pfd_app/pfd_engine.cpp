/**
 * @file pfd_engine.cpp
 * @brief High-performance Primary Flight Display (PFD) graphics engine implementation
 */

#include "pfd_engine.h"
#include <esp_heap_caps.h>
#include <math.h>

PFDEngine g_pfd;

// ==========================================
// Compact 5x7 Standard ASCII Bitmap Font
// ==========================================
static const uint8_t font5x7[] = {
    0x00, 0x00, 0x00, 0x00, 0x00, // (space)
    0x00, 0x00, 0x5F, 0x00, 0x00, // !
    0x00, 0x07, 0x00, 0x07, 0x00, // "
    0x14, 0x7F, 0x14, 0x7F, 0x14, // #
    0x24, 0x2A, 0x7F, 0x2A, 0x12, // $
    0x23, 0x13, 0x08, 0x64, 0x62, // %
    0x36, 0x49, 0x55, 0x22, 0x50, // &
    0x00, 0x05, 0x03, 0x00, 0x00, // '
    0x00, 0x1C, 0x22, 0x41, 0x00, // (
    0x00, 0x41, 0x22, 0x1C, 0x00, // )
    0x08, 0x2A, 0x1C, 0x2A, 0x08, // *
    0x08, 0x08, 0x3E, 0x08, 0x08, // +
    0x00, 0x50, 0x30, 0x00, 0x00, // ,
    0x08, 0x08, 0x08, 0x08, 0x08, // -
    0x00, 0x60, 0x60, 0x00, 0x00, // .
    0x20, 0x10, 0x08, 0x04, 0x02, // /
    0x3E, 0x51, 0x49, 0x45, 0x3E, // 0
    0x00, 0x42, 0x7F, 0x40, 0x00, // 1
    0x42, 0x61, 0x51, 0x49, 0x46, // 2
    0x21, 0x41, 0x45, 0x4B, 0x31, // 3
    0x18, 0x14, 0x12, 0x7F, 0x10, // 4
    0x27, 0x45, 0x45, 0x45, 0x39, // 5
    0x3C, 0x4A, 0x49, 0x49, 0x30, // 6
    0x01, 0x71, 0x09, 0x05, 0x03, // 7
    0x36, 0x49, 0x49, 0x49, 0x36, // 8
    0x06, 0x49, 0x49, 0x29, 0x1E, // 9
    0x00, 0x36, 0x36, 0x00, 0x00, // :
    0x00, 0x56, 0x36, 0x00, 0x00, // ;
    0x00, 0x08, 0x14, 0x22, 0x41, // <
    0x14, 0x14, 0x14, 0x14, 0x14, // =
    0x41, 0x22, 0x14, 0x08, 0x00, // >
    0x02, 0x01, 0x51, 0x09, 0x06, // ?
    0x32, 0x49, 0x79, 0x41, 0x3E, // @
    0x7E, 0x11, 0x11, 0x11, 0x7E, // A
    0x7F, 0x49, 0x49, 0x49, 0x36, // B
    0x3E, 0x41, 0x41, 0x41, 0x22, // C
    0x7F, 0x41, 0x41, 0x22, 0x1C, // D
    0x7F, 0x49, 0x49, 0x49, 0x41, // E
    0x7F, 0x09, 0x09, 0x01, 0x01, // F
    0x3E, 0x41, 0x41, 0x51, 0x32, // G
    0x7F, 0x08, 0x08, 0x08, 0x7F, // H
    0x00, 0x41, 0x7F, 0x41, 0x00, // I
    0x20, 0x40, 0x41, 0x3F, 0x01, // J
    0x7F, 0x08, 0x14, 0x22, 0x41, // K
    0x7F, 0x40, 0x40, 0x40, 0x40, // L
    0x7F, 0x02, 0x04, 0x02, 0x7F, // M
    0x7F, 0x04, 0x08, 0x10, 0x7F, // N
    0x3E, 0x41, 0x41, 0x41, 0x3E, // O
    0x7F, 0x09, 0x09, 0x09, 0x06, // P
    0x3E, 0x41, 0x51, 0x21, 0x5E, // Q
    0x7F, 0x09, 0x19, 0x29, 0x46, // R
    0x46, 0x49, 0x49, 0x49, 0x31, // S
    0x01, 0x01, 0x7F, 0x01, 0x01, // T
    0x3F, 0x40, 0x40, 0x40, 0x3F, // U
    0x1F, 0x20, 0x40, 0x20, 0x1F, // V
    0x7F, 0x20, 0x18, 0x20, 0x7F, // W
    0x63, 0x14, 0x08, 0x14, 0x63, // X
    0x03, 0x04, 0x78, 0x04, 0x03, // Y
    0x61, 0x51, 0x49, 0x45, 0x43, // Z
    0x00, 0x7F, 0x41, 0x41, 0x00, // [
    0x02, 0x04, 0x08, 0x10, 0x20, // backslash
    0x00, 0x41, 0x41, 0x7F, 0x00, // ]
    0x04, 0x02, 0x01, 0x02, 0x04, // ^
    0x40, 0x40, 0x40, 0x40, 0x40, // _
    0x00, 0x01, 0x02, 0x04, 0x00, // `
    0x20, 0x54, 0x54, 0x54, 0x78, // a
    0x7F, 0x48, 0x44, 0x44, 0x38, // b
    0x38, 0x44, 0x44, 0x44, 0x20, // c
    0x38, 0x44, 0x44, 0x48, 0x7F, // d
    0x38, 0x54, 0x54, 0x54, 0x18, // e
    0x08, 0x7E, 0x09, 0x01, 0x02, // f
    0x08, 0x14, 0x54, 0x54, 0x3C, // g
    0x7F, 0x08, 0x04, 0x04, 0x78, // h
    0x00, 0x44, 0x7D, 0x40, 0x00, // i
    0x20, 0x40, 0x44, 0x3D, 0x00, // j
    0x00, 0x7F, 0x10, 0x28, 0x44, // k
    0x00, 0x41, 0x7F, 0x40, 0x00, // l
    0x7C, 0x04, 0x18, 0x04, 0x78, // m
    0x7C, 0x08, 0x04, 0x04, 0x78, // n
    0x38, 0x44, 0x44, 0x44, 0x38, // o
    0x7C, 0x14, 0x14, 0x14, 0x08, // p
    0x08, 0x14, 0x14, 0x18, 0x7C, // q
    0x7C, 0x08, 0x04, 0x04, 0x08, // r
    0x48, 0x54, 0x54, 0x54, 0x20, // s
    0x04, 0x3F, 0x44, 0x40, 0x20, // t
    0x3C, 0x40, 0x40, 0x20, 0x7C, // u
    0x1C, 0x20, 0x40, 0x20, 0x1C, // v
    0x3C, 0x40, 0x30, 0x40, 0x3C, // w
    0x44, 0x28, 0x10, 0x28, 0x44, // x
    0x0C, 0x50, 0x50, 0x50, 0x3C, // y
    0x44, 0x64, 0x54, 0x4C, 0x44, // z
    0x08, 0x36, 0x41, 0x41, 0x00, // {
    0x00, 0x00, 0x77, 0x00, 0x00, // |
    0x00, 0x41, 0x41, 0x36, 0x08, // }
    0x08, 0x08, 0x2A, 0x1C, 0x08, // ~
};

PFDEngine::PFDEngine() : m_canvas(nullptr), m_framebuffer(nullptr) {}

PFDEngine::~PFDEngine() {
    if (m_framebuffer) {
        free(m_framebuffer);
        m_framebuffer = nullptr;
    }
}

bool PFDEngine::begin(lv_obj_t *parent) {
    (void)parent; // perf-fix2: LVGL parent no longer needed

    size_t buf_size = PFD_SCREEN_WIDTH * PFD_SCREEN_HEIGHT * sizeof(uint16_t);
    // Allocate framebuffer in ESP32-S3 PSRAM
    m_framebuffer = (uint16_t *)ps_malloc(buf_size);
    if (!m_framebuffer) {
        m_framebuffer = (uint16_t *)malloc(buf_size);
    }
    if (!m_framebuffer) {
        Serial.println("[PFD] Error: Failed to allocate framebuffer");
        return false;
    }

    memset(m_framebuffer, 0, buf_size);

    // perf-fix2.2: internal-RAM staging buffer for direct pushes
    if (!m_stage) {
        m_stage = (uint16_t *)heap_caps_malloc(PFD_SCREEN_WIDTH * PFD_STAGE_ROWS * sizeof(uint16_t),
                                               MALLOC_CAP_INTERNAL | MALLOC_CAP_DMA);
        if (!m_stage) {
            m_stage = (uint16_t *)ps_malloc(PFD_SCREEN_WIDTH * PFD_STAGE_ROWS * sizeof(uint16_t));
        }
        if (!m_stage) {
            Serial.println("[PFD] Error: Failed to allocate staging buffer");
            return false;
        }
    }

    // perf-fix2: no LVGL canvas anymore. The framebuffer is pushed to
    // the panel directly by the caller (takeDirtyMask()/bandData()).
    (void)parent;
    m_dirty_mask = 0x07; // first push: all bands

    Serial.printf("[PFD] Framebuffer initialized, direct push (%dx%d, %d KB)\n", 
                  PFD_SCREEN_WIDTH, PFD_SCREEN_HEIGHT, (int)(buf_size / 1024));
    return true;
}

void PFDEngine::render(const FlightData &data) {
    if (!m_framebuffer) return;

    uint32_t t0_us = micros();
    uint32_t now_ms = millis();

    // perf-fix1.1: print accumulated stats at the top, so every render
    // path below (full / bars-only / skipped) is included in the counts.
    if (m_perf_last_log_ms != 0 && now_ms - m_perf_last_log_ms >= PFD_PERF_LOG_INTERVAL_MS) {
        float secs = (now_ms - m_perf_last_log_ms) / 1000.0f;
        float fps = (m_perf_frames + m_perf_skipped) / secs;
        float drawn = m_perf_frames / secs;
        float avg_ms = m_perf_frames ? (m_perf_render_us_sum / 1000.0f / m_perf_frames) : 0.0f;
        Serial.printf("[PERF] tick %.1f/s, drawn %.1f/s, skipped %lu, render avg %.2f ms max %.2f ms\n",
                      fps, drawn, (unsigned long)m_perf_skipped, avg_ms, m_perf_render_us_max / 1000.0f);
        m_perf_frames = 0;  m_perf_skipped = 0;
        m_perf_render_us_sum = 0;  m_perf_render_us_max = 0;
        m_perf_last_log_ms = now_ms;
    }
    if (m_perf_last_log_ms == 0) m_perf_last_log_ms = now_ms;

    float roll = data.roll;
    float pitch = data.pitch;
    if (PFD_INVERT_ROLL)  roll = -roll;
    if (PFD_INVERT_PITCH) pitch = -pitch;
    roll  += PFD_ROLL_OFFSET_DEG;
    pitch += PFD_PITCH_OFFSET_DEG;

    float speed = (PFD_SPEED_UNIT == PFD_SPEED_UNIT_KNOTS) ? data.ground_speed_kts : data.ground_speed_kmh;
    float alt = (PFD_ALT_UNIT == PFD_ALT_UNIT_FEET) ? data.altitude_gps_ft : data.altitude_gps_m;
    float heading_raw = (data.ground_speed_kts > 3.0f && data.gps_fixed) ? data.ground_track : data.heading_imu;

    // ---- perf-fix1: display-side smoothing (dt-based exponential follow) ----
    // Raw data is untouched (logger keeps recording true values); only the
    // *displayed* values are smoothed so 10 Hz GPS steps and IMU jitter do
    // not turn into visible stepping at render rate.
    if (!m_smooth_init) {
        m_f_pitch = pitch;  m_f_roll = roll;
        m_f_speed = speed;  m_f_alt = alt;  m_f_vsi = data.vertical_speed_fpm;
        float hr = heading_raw * (M_PI / 180.0f);
        m_f_hdg_sin = sinf(hr);  m_f_hdg_cos = cosf(hr);
        m_d_pitch = pitch;  m_d_roll = roll;
        m_d_speed = speed;  m_d_alt = alt;  m_d_vsi = data.vertical_speed_fpm;
        m_d_hdg = heading_raw;  m_d_slip = data.accel_y;
        m_last_frame_ms = now_ms;
        m_smooth_init = true;
    } else {
        float dt = (float)(now_ms - m_last_frame_ms);
        if (dt < 1.0f) dt = 1.0f;
        if (dt > 100.0f) dt = 100.0f;
        m_last_frame_ms = now_ms;
        float a_att  = dt / (dt + PFD_SMOOTH_TAU_ATT_MS);
        float a_tape = dt / (dt + PFD_SMOOTH_TAU_TAPE_MS);
        float a_hdg  = dt / (dt + PFD_SMOOTH_TAU_HDG_MS);
        m_f_pitch += (pitch - m_f_pitch) * a_att;
        m_f_roll  += (roll - m_f_roll) * a_att;
        m_f_speed += (speed - m_f_speed) * a_tape;
        m_f_alt   += (alt - m_f_alt) * a_tape;
        m_f_vsi   += (data.vertical_speed_fpm - m_f_vsi) * a_tape;
        float hr = heading_raw * (M_PI / 180.0f);
        m_f_hdg_sin += (sinf(hr) - m_f_hdg_sin) * a_hdg;
        m_f_hdg_cos += (cosf(hr) - m_f_hdg_cos) * a_hdg;
    }
    float heading = atan2f(m_f_hdg_sin, m_f_hdg_cos) * (180.0f / M_PI);
    if (heading < 0.0f) heading += 360.0f;

    // ---- perf-fix1: frame skip when nothing visibly changed ----
    float d_hdg = fabsf(heading - m_d_hdg);
    if (d_hdg > 180.0f) d_hdg = 360.0f - d_hdg;
    bool bars_due = (now_ms - m_last_bar_ms >= PFD_TOP_BAR_INTERVAL_MS);
    bool dynamic_changed =
        fabsf(m_f_pitch - m_d_pitch) > PFD_EPS_ATT_DEG ||
        fabsf(m_f_roll - m_d_roll) > PFD_EPS_ATT_DEG ||
        fabsf(m_f_speed - m_d_speed) > PFD_EPS_TAPE ||
        fabsf(m_f_alt - m_d_alt) > PFD_EPS_TAPE ||
        fabsf(m_f_vsi - m_d_vsi) > 5.0f ||
        fabsf(data.accel_y - m_d_slip) > 0.02f ||
        d_hdg > PFD_EPS_HDG_DEG;
    if (!dynamic_changed && !bars_due) {
        m_perf_skipped++;
        return; // framebuffer already shows this frame; no redraw, no flush
    }

    // ---- perf-fix1.1: bars-only frame ----
    // Nothing dynamic moved, only the status bars are due. Redraw just
    // the bars and invalidate just their strips, so LVGL flushes ~16%
    // of the screen instead of 100% (measured flush cost was ~130 ms
    // for a full frame vs ~16 ms for all CPU drawing).
    if (!dynamic_changed && bars_due) {
        drawTopStatusBar(data);
        drawBottomInfoBar(data);
        m_last_bar_ms = now_ms;
        markDirty(BAND_TOP);
        markDirty(BAND_BOT);
        uint32_t bars_us = micros() - t0_us;
        m_perf_frames++;
        m_perf_render_us_sum += bars_us;
        if (bars_us > m_perf_render_us_max) m_perf_render_us_max = bars_us;
        return;
    }

    // 1. Draw Central Artificial Horizon (Sky & Earth)
    drawAttitudeHorizon(m_f_pitch, m_f_roll);

    // 2. Draw Pitch Ladder
    drawPitchLadder(m_f_pitch, m_f_roll);

    // 3. Draw Roll Pointer & Scale Arc
    drawRollScale(m_f_roll, data.accel_y);

    // 4. Draw Center Miniature Aircraft Symbol
    drawAircraftSymbol();

    // 5. Draw Left Speed Tape (smoothed)
    drawSpeedTape(m_f_speed, PFD_SPEED_UNIT);

    // 6. Draw Right Altitude Tape & VSI (smoothed)
    drawAltitudeTape(m_f_alt, PFD_ALT_UNIT);
    drawVSI(m_f_vsi);

    // 7. Draw Bottom Compass Tape (smoothed heading)
    drawCompassTape(heading);

    // 8. Bottom info bar rides along with the compass redraw (it overprints
    //    the compass corners). Top status bar is throttled: its content
    //    changes at most at clock/blink rate.
    drawBottomInfoBar(data);
    bool drew_top_bar = false;
    if (bars_due) {
        drawTopStatusBar(data);
        m_last_bar_ms = now_ms;
        drew_top_bar = true;
    }

    m_d_pitch = m_f_pitch;  m_d_roll = m_f_roll;
    m_d_speed = m_f_speed;  m_d_alt = m_f_alt;  m_d_vsi = m_f_vsi;
    m_d_hdg = heading;      m_d_slip = data.accel_y;

    // perf-fix2: mark dirty bands for the caller's direct push.
    // The top band is only pushed when it was actually redrawn.
    if (drew_top_bar) markDirty(BAND_TOP);
    markDirty(BAND_MID);
    markDirty(BAND_BOT);

    // ---- perf-fix1: frame timing stats (printed at top of render) ----
    uint32_t render_us = micros() - t0_us;
    m_perf_frames++;
    m_perf_render_us_sum += render_us;
    if (render_us > m_perf_render_us_max) m_perf_render_us_max = render_us;
}

// ==========================================
// Sub-Component Drawing Routines
// ==========================================

void PFDEngine::drawAttitudeHorizon(float pitch, float roll) {
    float phi = roll * (M_PI / 180.0f);
    float sin_phi = sinf(phi);
    float cos_phi = cosf(phi);
    float delta_y = pitch * PFD_PIXELS_PER_DEG_PITCH;

    int cx = PFD_CENTER_X;
    int cy = PFD_CENTER_Y;
    int x_min = PFD_ATTITUDE_X_MIN;
    int x_max = PFD_ATTITUDE_X_MAX - 1;

    for (int y = PFD_ATTITUDE_Y_MIN; y < PFD_ATTITUDE_Y_MAX; y++) {
        // Distance function: dist(x,y) = -x*sin(phi) + Cy
        float Cy = cx * sin_phi + (y - cy) * cos_phi - delta_y;

        if (fabsf(sin_phi) < 0.001f) {
            // Level wings: entire row is either pure sky or pure ground
            uint16_t row_color = (Cy < 0) ? PFD_COLOR_SKY : PFD_COLOR_GROUND;
            drawFastHLine(x_min, y, PFD_ATTITUDE_WIDTH, row_color);
        } else {
            // Horizon intercept on this scanline: x0 = Cy / sin(phi)
            int x0 = (int)(Cy / sin_phi);

            if (sin_phi > 0) {
                // Right wing down: Left side is Ground, Right side is Sky
                if (x0 <= x_min) {
                    drawFastHLine(x_min, y, PFD_ATTITUDE_WIDTH, PFD_COLOR_SKY);
                } else if (x0 >= x_max) {
                    drawFastHLine(x_min, y, PFD_ATTITUDE_WIDTH, PFD_COLOR_GROUND);
                } else {
                    drawFastHLine(x_min, y, x0 - x_min, PFD_COLOR_GROUND);
                    drawPixel(x0, y, PFD_COLOR_HORIZON);
                    drawFastHLine(x0 + 1, y, x_max - x0, PFD_COLOR_SKY);
                }
            } else {
                // Left wing down: Left side is Sky, Right side is Ground
                if (x0 <= x_min) {
                    drawFastHLine(x_min, y, PFD_ATTITUDE_WIDTH, PFD_COLOR_GROUND);
                } else if (x0 >= x_max) {
                    drawFastHLine(x_min, y, PFD_ATTITUDE_WIDTH, PFD_COLOR_SKY);
                } else {
                    drawFastHLine(x_min, y, x0 - x_min, PFD_COLOR_SKY);
                    drawPixel(x0, y, PFD_COLOR_HORIZON);
                    drawFastHLine(x0 + 1, y, x_max - x0, PFD_COLOR_GROUND);
                }
            }
        }
    }
}

void PFDEngine::drawPitchLadder(float pitch, float roll) {
    float phi = roll * (M_PI / 180.0f);
    float sin_phi = sinf(phi);
    float cos_phi = cosf(phi);

    int cx = PFD_CENTER_X;
    int cy = PFD_CENTER_Y;

    for (int deg = -PFD_PITCH_LADDER_MAX; deg <= PFD_PITCH_LADDER_MAX; deg += PFD_PITCH_LADDER_STEP) {
        if (deg == 0) continue; // 0 deg is the main horizon line

        float d = (deg - pitch) * PFD_PIXELS_PER_DEG_PITCH;
        if (fabsf(d) > 85.0f) continue; // Off screen

        // Center of this pitch rung (+d points along upward pitch axis into the sky)
        float rx = cx + d * sin_phi;
        float ry = cy - d * cos_phi;

        if (ry < (PFD_ATTITUDE_Y_MIN + 4) || ry > (PFD_ATTITUDE_Y_MAX - 4)) continue;

        bool is_major = (abs(deg) % 10 == 0);
        float half_w = is_major ? 28.0f : 16.0f;
        float tip_len = 6.0f;

        // Endpoints of the rung
        int x1 = (int)(rx - half_w * cos_phi);
        int y1 = (int)(ry - half_w * sin_phi);
        int x2 = (int)(rx + half_w * cos_phi);
        int y2 = (int)(ry + half_w * sin_phi);

        // Positive pitch rungs are solid; negative pitch rungs are dashed
        if (deg > 0) {
            drawLine(x1, y1, x2, y2, PFD_COLOR_TEXT_WHITE);
            // Downward tips pointing toward horizon
            int tx1 = (int)(x1 - tip_len * sin_phi);
            int ty1 = (int)(y1 + tip_len * cos_phi);
            int tx2 = (int)(x2 - tip_len * sin_phi);
            int ty2 = (int)(y2 + tip_len * cos_phi);
            drawLine(x1, y1, tx1, ty1, PFD_COLOR_TEXT_WHITE);
            drawLine(x2, y2, tx2, ty2, PFD_COLOR_TEXT_WHITE);
        } else {
            // Dashed lines for negative pitch
            float qx = (x2 - x1) / 4.0f;
            float qy = (y2 - y1) / 4.0f;
            drawLine(x1, y1, (int)(x1 + qx), (int)(y1 + qy), PFD_COLOR_TEXT_WHITE);
            drawLine((int)(x2 - qx), (int)(y2 - qy), x2, y2, PFD_COLOR_TEXT_WHITE);
            // Upward tips pointing toward horizon
            int tx1 = (int)(x1 + tip_len * sin_phi);
            int ty1 = (int)(y1 - tip_len * cos_phi);
            int tx2 = (int)(x2 + tip_len * sin_phi);
            int ty2 = (int)(y2 - tip_len * cos_phi);
            drawLine(x1, y1, tx1, ty1, PFD_COLOR_TEXT_WHITE);
            drawLine(x2, y2, tx2, ty2, PFD_COLOR_TEXT_WHITE);
        }

        // Degree label for major rungs
        if (is_major) {
            char num_str[8];
            snprintf(num_str, sizeof(num_str), "%d", abs(deg));
            drawString(x1 - 16, y1 - 3, num_str, PFD_COLOR_TEXT_WHITE, 0, 1);
            drawString(x2 + 4,  y2 - 3, num_str, PFD_COLOR_TEXT_WHITE, 0, 1);
        }
    }
}

void PFDEngine::drawAircraftSymbol() {
    int cx = PFD_CENTER_X;
    int cy = PFD_CENTER_Y;

    // Center dot (yellow with black outline)
    fillRect(cx - 2, cy - 2, 5, 5, PFD_COLOR_AIRCRAFT);
    drawRect(cx - 3, cy - 3, 7, 7, 0x0000);

    // Left wing bar
    fillRect(cx - 42, cy - 2, 28, 4, PFD_COLOR_AIRCRAFT);
    fillRect(cx - 16, cy - 2, 4, 8, PFD_COLOR_AIRCRAFT); // downward tip
    drawRect(cx - 43, cy - 3, 30, 6, 0x0000);

    // Right wing bar
    fillRect(cx + 14, cy - 2, 28, 4, PFD_COLOR_AIRCRAFT);
    fillRect(cx + 12, cy - 2, 4, 8, PFD_COLOR_AIRCRAFT); // downward tip
    drawRect(cx + 13, cy - 3, 30, 6, 0x0000);
}

void PFDEngine::drawRollScale(float roll, float slip_accel_y) {
    int cx = PFD_CENTER_X;
    int cy = PFD_CENTER_Y;
    float r = PFD_ROLL_ARC_RADIUS;

    // Roll angle tick marks at 0, +/-10, +/-20, +/-30, +/-45, +/-60 deg
    const int tick_angles[] = {0, 10, -10, 20, -20, 30, -30, 45, -45, 60, -60};
    for (int i = 0; i < 11; i++) {
        float rad = (tick_angles[i] - 90) * (M_PI / 180.0f);
        float len = (abs(tick_angles[i]) % 30 == 0) ? 8.0f : 5.0f;
        int x0 = (int)(cx + r * cosf(rad));
        int y0 = (int)(cy + r * sinf(rad));
        int x1 = (int)(cx + (r + len) * cosf(rad));
        int y1 = (int)(cy + (r + len) * sinf(rad));
        drawLine(x0, y0, x1, y1, PFD_COLOR_TEXT_WHITE);
    }

    // Roll pointer (pointer triangle rotates with bank angle)
    float roll_rad = (-roll - 90.0f) * (M_PI / 180.0f);
    int px = (int)(cx + (r - 2) * cosf(roll_rad));
    int py = (int)(cy + (r - 2) * sinf(roll_rad));
    fillRect(px - 2, py - 2, 5, 5, PFD_COLOR_TEXT_YELLOW);

    // Turn & Slip Coordinator Ball (under roll pointer)
    int slip_cx = cx + (int)(slip_accel_y * 30.0f);
    slip_cx = constrain(slip_cx, cx - 25, cx + 25);
    int slip_cy = PFD_ATTITUDE_Y_MIN + 12;
    drawRect(cx - 15, slip_cy - 4, 30, 8, PFD_COLOR_TAPE_BORDER);
    fillRect(slip_cx - 3, slip_cy - 3, 6, 6, PFD_COLOR_SLIP_BALL);
}

void PFDEngine::drawSpeedTape(float speed, int unit) {
    int w = PFD_SPEED_TAPE_WIDTH;
    int y0 = PFD_ATTITUDE_Y_MIN;
    int h = PFD_ATTITUDE_HEIGHT;
    int cy = PFD_CENTER_Y;

    // Background
    fillRect(0, y0, w, h, PFD_COLOR_TAPE_BG);
    drawFastVLine(w - 1, y0, h, PFD_COLOR_TAPE_BORDER);

    // Ticks every 10 and 5 units
    float scale = 3.0f; // 3 pixels per unit
    int start_val = ((int)(speed - 30) / 10) * 10;
    if (start_val < 0) start_val = 0;

    for (int v = start_val; v <= speed + 30; v += 5) {
        int ty = cy - (int)((v - speed) * scale);
        if (ty < y0 || ty >= (y0 + h)) continue;

        if (v % 10 == 0) {
            drawFastHLine(w - 14, ty, 13, PFD_COLOR_TEXT_WHITE);
            char s[8];
            snprintf(s, sizeof(s), "%3d", v);
            drawString(4, ty - 3, s, PFD_COLOR_TEXT_WHITE, PFD_COLOR_TAPE_BG, 1);
        } else {
            drawFastHLine(w - 8, ty, 7, PFD_COLOR_TEXT_WHITE);
        }
    }

    // ==========================================
    // Center Speed Readout Window
    // (+50% enlarged box & font size 3, Garmin G1000 chevron pointer badge)
    // ==========================================
    int spd_box_top = cy - 17;    // Height 34 px (+55% enlarged from 22 px)
    int spd_box_h   = 34;
    int spd_rect_w  = w + 4;      // 76 px wide (+10% wider rectangle)
    int spd_tip_x   = w + 16;     // 88 px chevron pointer tip extending into attitude area

    // 1. Solid pure-black badge (masking background tape ticks completely)
    fillRect(0, spd_box_top, spd_rect_w, spd_box_h, 0x0000);
    int dx = spd_tip_x - spd_rect_w;
    for (int py = 0; py <= 17; py++) {
        int tx = spd_tip_x - (py * dx) / 17;
        int span = tx - spd_rect_w + 1;
        if (span > 0) {
            drawFastHLine(spd_rect_w, cy - py, span, 0x0000);
            drawFastHLine(spd_rect_w, cy + py, span, 0x0000);
        }
    }

    // 2. High-visibility bold 3-layer orange-red border (加粗橙红色立体外框)
    // Layer 1 (Outer border)
    drawFastHLine(0, spd_box_top, spd_rect_w, PFD_COLOR_ORANGE_RED);
    drawFastHLine(0, spd_box_top + spd_box_h - 1, spd_rect_w, PFD_COLOR_ORANGE_RED);
    drawLine(spd_rect_w - 1, spd_box_top, spd_tip_x, cy, PFD_COLOR_ORANGE_RED);
    drawLine(spd_rect_w - 1, spd_box_top + spd_box_h - 1, spd_tip_x, cy, PFD_COLOR_ORANGE_RED);

    // Layer 2 (1 pixel inset)
    drawFastHLine(0, spd_box_top + 1, spd_rect_w - 1, PFD_COLOR_ORANGE_RED);
    drawFastHLine(0, spd_box_top + spd_box_h - 2, spd_rect_w - 1, PFD_COLOR_ORANGE_RED);
    drawLine(spd_rect_w - 2, spd_box_top + 1, spd_tip_x - 1, cy, PFD_COLOR_ORANGE_RED);
    drawLine(spd_rect_w - 2, spd_box_top + spd_box_h - 2, spd_tip_x - 1, cy, PFD_COLOR_ORANGE_RED);

    // Layer 3 (2 pixels inset, bold contour)
    drawFastHLine(0, spd_box_top + 2, spd_rect_w - 2, PFD_COLOR_ORANGE_RED);
    drawFastHLine(0, spd_box_top + spd_box_h - 3, spd_rect_w - 2, PFD_COLOR_ORANGE_RED);
    drawLine(spd_rect_w - 3, spd_box_top + 2, spd_tip_x - 2, cy, PFD_COLOR_ORANGE_RED);
    drawLine(spd_rect_w - 3, spd_box_top + spd_box_h - 3, spd_tip_x - 2, cy, PFD_COLOR_ORANGE_RED);

    // Center white index pointer tick at chevron tip
    drawFastHLine(spd_tip_x - 4, cy, 6, PFD_COLOR_TEXT_WHITE);

    // 3. Current speed readout text (+50% enlarged size 3, bold orange-red font)
    char cur_spd[12];
    int spd_int = (int)(speed + 0.5f);
    if (spd_int < 0) spd_int = 0;
    snprintf(cur_spd, sizeof(cur_spd), "%d", spd_int);
    int num_chars = strlen(cur_spd);
    // Size 3: 18 px advance, 15 px glyph width. Total width = (num_chars - 1)*18 + 15
    int text_w = (num_chars > 0) ? ((num_chars - 1) * 18 + 15) : 0;
    int text_x = (spd_rect_w - text_w) / 2;
    if (text_x < 4) text_x = 4;
    int text_y = cy - 10;

    // Bold typography: 1px horizontal and vertical stroke offset overlays
    drawString(text_x,     text_y,     cur_spd, PFD_COLOR_ORANGE_RED, 0x0000, 3);
    drawString(text_x + 1, text_y,     cur_spd, PFD_COLOR_ORANGE_RED, 0,      3);
    drawString(text_x,     text_y + 1, cur_spd, PFD_COLOR_ORANGE_RED, 0,      3);
    drawString(text_x + 1, text_y + 1, cur_spd, PFD_COLOR_ORANGE_RED, 0,      3);

    // Unit label at bottom of tape (+100% enlarged size 2 font, high-visibility cyan pill badge)
    const char *unit_str = (unit == PFD_SPEED_UNIT_KNOTS) ? "KTS" : "KMH";
    int ubox_w = 48;
    int ubox_h = 20;
    int ubox_x = (w - ubox_w) / 2; // 12 px (centered)
    int ubox_y = y0 + h - 22;     // 174 px
    // Solid deep black badge masking background ticks
    fillRect(ubox_x, ubox_y, ubox_w, ubox_h, 0x0000);
    // Double aviation cyan border for high-contrast visibility
    drawRect(ubox_x, ubox_y, ubox_w, ubox_h, PFD_COLOR_TEXT_CYAN);
    drawRect(ubox_x + 1, ubox_y + 1, ubox_w - 2, ubox_h - 2, PFD_COLOR_TEXT_CYAN);
    // Draw font size 2 (+100% enlarged) in vibrant cyan
    int unit_len = strlen(unit_str);
    int utext_w = (unit_len > 0) ? ((unit_len - 1) * 12 + 10) : 0;
    int utext_x = ubox_x + (ubox_w - utext_w) / 2;
    int utext_y = ubox_y + (ubox_h - 14) / 2;
    drawString(utext_x, utext_y, unit_str, PFD_COLOR_TEXT_CYAN, 0x0000, 2);
}

void PFDEngine::drawAltitudeTape(float altitude, int unit) {
    int x0 = PFD_ATTITUDE_X_MAX;
    int w = PFD_ALT_TAPE_WIDTH;
    int y0 = PFD_ATTITUDE_Y_MIN;
    int h = PFD_ATTITUDE_HEIGHT;
    int cy = PFD_CENTER_Y;

    // Background
    fillRect(x0, y0, w, h, PFD_COLOR_TAPE_BG);
    drawFastVLine(x0, y0, h, PFD_COLOR_TAPE_BORDER);

    // Ticks every 100 ft or 20 m
    int step = (unit == PFD_ALT_UNIT_FEET) ? 100 : 20;
    float scale = (unit == PFD_ALT_UNIT_FEET) ? 0.35f : 1.5f;

    int start_val = ((int)(altitude - (35.0f / scale)) / step) * step;
    if (start_val < 0) start_val = 0;

    for (int v = start_val; v <= altitude + (35.0f / scale); v += (step / 2)) {
        int ty = cy - (int)((v - altitude) * scale);
        if (ty < y0 || ty >= (y0 + h)) continue;

        if (v % step == 0) {
            drawFastHLine(x0, ty, 14, PFD_COLOR_TEXT_WHITE);
            char s[10];
            snprintf(s, sizeof(s), "%4d", v);
            drawString(x0 + 16, ty - 3, s, PFD_COLOR_TEXT_WHITE, PFD_COLOR_TAPE_BG, 1);
        } else {
            drawFastHLine(x0, ty, 8, PFD_COLOR_TEXT_WHITE);
        }
    }

    // Center altitude readout window
    fillRect(x0 + 2, cy - 11, w - 4, 22, 0x0000);
    drawRect(x0 + 2, cy - 11, w - 4, 22, PFD_COLOR_TEXT_GREEN);
    // Pointer chevron pointing to center
    drawLine(x0 + 2, cy - 6, x0 - 4, cy, PFD_COLOR_TEXT_GREEN);
    drawLine(x0 + 2, cy + 6, x0 - 4, cy, PFD_COLOR_TEXT_GREEN);

    char cur_alt[12];
    snprintf(cur_alt, sizeof(cur_alt), "%4.0f", altitude);
    drawString(x0 + 10, cy - 5, cur_alt, PFD_COLOR_TEXT_GREEN, 0x0000, 2);

    // Unit label at bottom of tape (+100% enlarged size 2 font, high-visibility cyan pill badge)
    const char *unit_str = (unit == PFD_ALT_UNIT_FEET) ? "FT" : "M";
    int ubox_w = 48;
    int ubox_h = 20;
    int ubox_x = x0 + (w - ubox_w) / 2; // 420 px (centered)
    int ubox_y = y0 + h - 22;          // 174 px
    // Solid deep black badge masking background ticks
    fillRect(ubox_x, ubox_y, ubox_w, ubox_h, 0x0000);
    // Double aviation cyan border for high-contrast visibility
    drawRect(ubox_x, ubox_y, ubox_w, ubox_h, PFD_COLOR_TEXT_CYAN);
    drawRect(ubox_x + 1, ubox_y + 1, ubox_w - 2, ubox_h - 2, PFD_COLOR_TEXT_CYAN);
    // Draw font size 2 (+100% enlarged) in vibrant cyan
    int unit_len = strlen(unit_str);
    int utext_w = (unit_len > 0) ? ((unit_len - 1) * 12 + 10) : 0;
    int utext_x = ubox_x + (ubox_w - utext_w) / 2;
    int utext_y = ubox_y + (ubox_h - 14) / 2;
    drawString(utext_x, utext_y, unit_str, PFD_COLOR_TEXT_CYAN, 0x0000, 2);
}

void PFDEngine::drawVSI(float vsi) {
    // Vertical Speed Indicator column
    int x = PFD_ATTITUDE_X_MAX - PFD_VSI_TAPE_WIDTH;
    int y0 = PFD_ATTITUDE_Y_MIN + 10;
    int h = PFD_ATTITUDE_HEIGHT - 20;
    int cy = PFD_CENTER_Y;

    fillRect(x, y0, PFD_VSI_TAPE_WIDTH, h, 0x0841); // Very dark translucent
    drawRect(x, y0, PFD_VSI_TAPE_WIDTH, h, PFD_COLOR_TAPE_BORDER);
    drawFastHLine(x, cy, PFD_VSI_TAPE_WIDTH, PFD_COLOR_TEXT_WHITE); // Zero mark

    // VSI bar (+/- 2000 fpm scale)
    int bar_h = (int)((vsi / 2000.0f) * (h / 2.0f));
    bar_h = constrain(bar_h, -h / 2, h / 2);

    if (bar_h > 0) {
        // Climbing
        fillRect(x + 2, cy - bar_h, PFD_VSI_TAPE_WIDTH - 4, bar_h, PFD_COLOR_VSI_BAR);
    } else if (bar_h < 0) {
        // Descending
        fillRect(x + 2, cy, PFD_VSI_TAPE_WIDTH - 4, -bar_h, PFD_COLOR_TEXT_AMBER);
    }
}

void PFDEngine::drawCompassTape(float heading) {
    int y0 = PFD_SCREEN_HEIGHT - PFD_BOTTOM_BAR_HEIGHT;
    int h = PFD_BOTTOM_BAR_HEIGHT;
    int cx = PFD_CENTER_X;

    fillRect(0, y0, PFD_SCREEN_WIDTH, h, 0x0000);
    drawFastHLine(0, y0, PFD_SCREEN_WIDTH, PFD_COLOR_TAPE_BORDER);

    // Defensive normalization to [0.0, 360.0) deg
    while (heading < 0.0f)    heading += 360.0f;
    while (heading >= 360.0f) heading -= 360.0f;

    float scale = 2.4f; // 2.4 pixels per degree
    int start_deg = (int)(heading - 50);
    int end_deg   = (int)(heading + 50);

    for (int d = start_deg; d <= end_deg; d++) {
        int norm_d = (d % 360 + 360) % 360;
        int tx = cx + (int)((d - heading) * scale);
        if (tx < 10 || tx >= (PFD_SCREEN_WIDTH - 10)) continue;

        if (norm_d % 10 == 0) {
            drawFastVLine(tx, y0, 8, PFD_COLOR_TEXT_WHITE);
            char lbl[8];
            if (norm_d == 0)        strcpy(lbl, "N");
            else if (norm_d == 90)  strcpy(lbl, "E");
            else if (norm_d == 180) strcpy(lbl, "S");
            else if (norm_d == 270) strcpy(lbl, "W");
            else snprintf(lbl, sizeof(lbl), "%02d", norm_d / 10);

            uint16_t col = (norm_d % 90 == 0) ? PFD_COLOR_TEXT_YELLOW : PFD_COLOR_TEXT_WHITE;
            drawString(tx - 3, y0 + 10, lbl, col, 0x0000, 1);
        } else if (norm_d % 5 == 0) {
            drawFastVLine(tx, y0, 4, PFD_COLOR_TEXT_WHITE);
        }
    }

    // Lubber Line pointer triangle & enlarged digital heading box (+100% size)
    // Box dimensions enlarged by 100% (width 48 -> 96 px, height 18 -> 26 px, font size 1 -> 2)
    int box_w = 96;
    int box_h = 26;
    int box_x = cx - (box_w / 2); // 240 - 48 = 192
    int box_y = y0 - 3;           // 196 - 3 = 193 (bottom is at 219, perfectly fitting screen)

    // Solid downward-pointing lubber triangle pointing to the top center of the heading box
    int ptr_y = box_y;
    drawLine(cx - 6, ptr_y - 6, cx, ptr_y, PFD_COLOR_TEXT_YELLOW);
    drawLine(cx + 6, ptr_y - 6, cx, ptr_y, PFD_COLOR_TEXT_YELLOW);
    drawLine(cx - 6, ptr_y - 6, cx + 6, ptr_y - 6, PFD_COLOR_TEXT_YELLOW);
    for (int dy = 1; dy < 6; dy++) {
        int span = 6 - dy;
        drawFastHLine(cx - span, ptr_y - 6 + dy, span * 2 + 1, PFD_COLOR_TEXT_YELLOW);
    }

    // Heading box background & bold double border
    fillRect(box_x, box_y, box_w, box_h, 0x0000);
    drawRect(box_x, box_y, box_w, box_h, PFD_COLOR_TEXT_YELLOW);
    drawRect(box_x + 1, box_y + 1, box_w - 2, box_h - 2, PFD_COLOR_TEXT_YELLOW);

    // Format 3-digit heading + degree indicator, strictly [000, 359]
    int hdg_int = ((int)(heading + 0.5f)) % 360;
    if (hdg_int < 0) hdg_int += 360;
    char hdg_box[10];
    snprintf(hdg_box, sizeof(hdg_box), "%03d*", hdg_int);

    // Draw enlarged font (size 2: 12x14 px per char, 4 chars = 46 px visible width) centered inside box
    drawString(cx - 23, box_y + 6, hdg_box, PFD_COLOR_TEXT_YELLOW, 0x0000, 2);
}

void PFDEngine::drawTopStatusBar(const FlightData &data) {
    int h = PFD_TOP_BAR_HEIGHT;
    fillRect(0, 0, PFD_SCREEN_WIDTH, h, 0x0000);
    drawFastHLine(0, h - 1, PFD_SCREEN_WIDTH, PFD_COLOR_TAPE_BORDER);

    // Left: GNSS Status
    char gnss_buf[32];
    if (data.gps_fixed) {
        snprintf(gnss_buf, sizeof(gnss_buf), "GPS %s (%dS) HDOP:%.1f", 
                 (data.fix_type == 3) ? "3D" : "2D", data.satellites, data.hdop);
        drawString(6, 6, gnss_buf, PFD_COLOR_TEXT_GREEN, 0x0000, 1);
    } else if (data.gps_connected) {
        bool rx_dot = (millis() / 500) % 2;
        if (data.satellites > 0) {
            snprintf(gnss_buf, sizeof(gnss_buf), "GPS RX%c (%dS/%dV) NO_FIX", 
                     rx_dot ? '*' : ' ', data.satellites, data.satellites_visible);
        } else {
            snprintf(gnss_buf, sizeof(gnss_buf), "GPS RX%c (%dS) NO_FIX", 
                     rx_dot ? '*' : ' ', data.satellites_visible);
        }
        drawString(6, 6, gnss_buf, PFD_COLOR_TEXT_AMBER, 0x0000, 1);
    } else {
        drawString(6, 6, "GPS: NO SIGNAL", PFD_COLOR_TEXT_RED, 0x0000, 1);
    }

    // Center: Clock (UTC or Uptime until GPS syncs)
    char time_buf[24];
    if (data.utc_year > 0 || data.utc_hour > 0 || data.utc_minute > 0 || data.utc_second > 0) {
        snprintf(time_buf, sizeof(time_buf), "%02d:%02d:%02d UTC", 
                 data.utc_hour, data.utc_minute, data.utc_second);
    } else {
        uint32_t up_sec = millis() / 1000;
        snprintf(time_buf, sizeof(time_buf), "+%02d:%02d:%02d RUN",
                 up_sec / 3600, (up_sec % 3600) / 60, up_sec % 60);
    }
    drawString(195, 6, time_buf, PFD_COLOR_TEXT_WHITE, 0x0000, 1);

    // Right: SD Card Logger Status & Battery
    if (data.kml_converting) {
        drawString(335, 6, "[KML...]", PFD_COLOR_TEXT_AMBER, 0x0000, 1);
    } else if (data.is_recording) {
        bool blink = (millis() / 500) % 2;
        uint16_t rec_col = blink ? PFD_COLOR_TEXT_RED : PFD_COLOR_TEXT_WHITE;
        drawString(335, 6, "[* REC]", rec_col, 0x0000, 1);
    } else if (data.sd_mounted) {
        drawString(335, 6, "[SD RDY]", PFD_COLOR_TEXT_GREEN, 0x0000, 1);
    } else {
        drawString(335, 6, "[NO SD]", PFD_COLOR_TEXT_AMBER, 0x0000, 1);
    }

    char bat_buf[16];
    snprintf(bat_buf, sizeof(bat_buf), "%.2fV %d%%", data.battery_volts, data.battery_percent);
    drawString(405, 6, bat_buf, data.is_charging ? PFD_COLOR_TEXT_GREEN : PFD_COLOR_TEXT_WHITE, 0x0000, 1);
}

void PFDEngine::drawBottomInfoBar(const FlightData &data) {
    // Left: Wi-Fi status banner when active, or Log record count
    if (data.wifi_enabled) {
        char wf_buf[32];
        snprintf(wf_buf, sizeof(wf_buf), "WIFI: %s", data.wifi_ip);
        drawString(6, PFD_SCREEN_HEIGHT - 12, wf_buf, PFD_COLOR_TEXT_GREEN, 0x0000, 1);
    } else if (data.is_recording) {
        char rec_buf[32];
        snprintf(rec_buf, sizeof(rec_buf), "LOGS: %lu", (unsigned long)data.log_count);
        drawString(6, PFD_SCREEN_HEIGHT - 12, rec_buf, PFD_COLOR_TEXT_WHITE, 0x0000, 1);
    }

    // Current G-Load readout at bottom-right corner
    char g_buf[16];
    snprintf(g_buf, sizeof(g_buf), "G:%.2f", data.g_load);
    uint16_t g_col = (data.g_load > 2.0f) ? PFD_COLOR_TEXT_AMBER : PFD_COLOR_TEXT_WHITE;
    drawString(432, PFD_SCREEN_HEIGHT - 12, g_buf, g_col, 0x0000, 1);
}

// ==========================================
// Fast 2D Drawing Primitives
// ==========================================

void PFDEngine::drawPixel(int x, int y, uint16_t color) {
    if (x < 0 || x >= PFD_SCREEN_WIDTH || y < 0 || y >= PFD_SCREEN_HEIGHT) return;
    m_framebuffer[y * PFD_SCREEN_WIDTH + x] = color;
}

void PFDEngine::drawFastHLine(int x, int y, int w, uint16_t color) {
    if (y < 0 || y >= PFD_SCREEN_HEIGHT || w <= 0) return;
    if (x < 0) { w += x; x = 0; }
    if (x + w > PFD_SCREEN_WIDTH) w = PFD_SCREEN_WIDTH - x;
    if (w <= 0) return;

    // perf-fix1: write two pixels per 32-bit store (framebuffer is
    // 4-byte aligned; handle a leading odd pixel for alignment).
    uint16_t *dst = &m_framebuffer[y * PFD_SCREEN_WIDTH + x];
    if ((reinterpret_cast<uintptr_t>(dst) & 0x2) && w > 0) {
        *dst++ = color;
        w--;
    }
    uint32_t pair = ((uint32_t)color << 16) | color;
    uint32_t *d32 = reinterpret_cast<uint32_t *>(dst);
    int pairs = w >> 1;
    for (int i = 0; i < pairs; i++) {
        d32[i] = pair;
    }
    if (w & 1) {
        dst[pairs * 2] = color;
    }
}

void PFDEngine::drawFastVLine(int x, int y, int h, uint16_t color) {
    if (x < 0 || x >= PFD_SCREEN_WIDTH || h <= 0) return;
    if (y < 0) { h += y; y = 0; }
    if (y + h > PFD_SCREEN_HEIGHT) h = PFD_SCREEN_HEIGHT - y;
    if (h <= 0) return;

    uint16_t *dst = &m_framebuffer[y * PFD_SCREEN_WIDTH + x];
    for (int i = 0; i < h; i++) {
        *dst = color;
        dst += PFD_SCREEN_WIDTH;
    }
}

void PFDEngine::drawLine(int x0, int y0, int x1, int y1, uint16_t color) {
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx - dy;

    while (true) {
        drawPixel(x0, y0, color);
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x0 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y0 += sy;
        }
    }
}

void PFDEngine::fillRect(int x, int y, int w, int h, uint16_t color) {
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > PFD_SCREEN_WIDTH)  w = PFD_SCREEN_WIDTH - x;
    if (y + h > PFD_SCREEN_HEIGHT) h = PFD_SCREEN_HEIGHT - y;
    if (w <= 0 || h <= 0) return;

    // perf-fix1: delegate to the 32-bit fast line fill.
    for (int j = 0; j < h; j++) {
        drawFastHLine(x, y + j, w, color);
    }
}

void PFDEngine::drawRect(int x, int y, int w, int h, uint16_t color) {
    drawFastHLine(x, y, w, color);
    drawFastHLine(x, y + h - 1, w, color);
    drawFastVLine(x, y, h, color);
    drawFastVLine(x + w - 1, y, h, color);
}

// ==========================================
// Text & Font Rendering
// ==========================================

void PFDEngine::drawChar(int x, int y, char c, uint16_t fg_color, uint16_t bg_color, uint8_t size) {
    if (c < 32 || c > 126) c = '?';
    const uint8_t *glyph = &font5x7[(c - 32) * 5];

    for (int col = 0; col < 5; col++) {
        uint8_t line = glyph[col];
        for (int row = 0; row < 7; row++) {
            if (line & 0x01) {
                if (size == 1) {
                    drawPixel(x + col, y + row, fg_color);
                } else {
                    fillRect(x + col * size, y + row * size, size, size, fg_color);
                }
            } else if (bg_color != 0) {
                if (size == 1) {
                    drawPixel(x + col, y + row, bg_color);
                } else {
                    fillRect(x + col * size, y + row * size, size, size, bg_color);
                }
            }
            line >>= 1;
        }
    }
}

void PFDEngine::drawString(int x, int y, const char *str, uint16_t fg_color, uint16_t bg_color, uint8_t size) {
    while (*str) {
        drawChar(x, y, *str, fg_color, bg_color, size);
        x += 6 * size;
        str++;
    }
}

// ============================================================================
// perf-fix2: direct-push band interface (LVGL bypass)
// ============================================================================

uint8_t PFDEngine::takeDirtyMask()
{
    uint8_t m = m_dirty_mask;
    m_dirty_mask = 0;
    return m;
}

void PFDEngine::bandRect(uint8_t band, uint16_t &y0, uint16_t &y1) const
{
    switch (band) {
    case BAND_TOP: y0 = 0;                      y1 = PFD_TOP_BAR_HEIGHT - 1;   break;
    case BAND_BOT: y0 = PFD_SCREEN_HEIGHT - 26; y1 = PFD_SCREEN_HEIGHT - 1;    break;
    default:       y0 = PFD_TOP_BAR_HEIGHT;     y1 = PFD_SCREEN_HEIGHT - 27;   break; // BAND_MID
    }
}

int PFDEngine::bandChunkCount(uint8_t band) const
{
    uint16_t y0, y1;
    bandRect(band, y0, y1);
    int total = y1 - y0 + 1;
    return (total + PFD_STAGE_ROWS - 1) / PFD_STAGE_ROWS;
}

uint16_t *PFDEngine::stageChunk(uint8_t band, int chunk, uint16_t &y, uint16_t &h)
{
    if (!m_stage || !m_framebuffer) return nullptr;
    uint16_t y0, y1;
    bandRect(band, y0, y1);
    int total = y1 - y0 + 1;
    int start = chunk * PFD_STAGE_ROWS;
    if (start >= total) return nullptr;
    int rows = total - start;
    if (rows > PFD_STAGE_ROWS) rows = PFD_STAGE_ROWS;
    y = y0 + start;
    h = (uint16_t)rows;

    // One pass over PSRAM: copy rows into internal RAM, applying the
    // RGB565 byte swap the ST7796 expects on the wire.
    for (int r = 0; r < rows; r++) {
        uint32_t *dst = (uint32_t *)(m_stage + (size_t)r * PFD_SCREEN_WIDTH);
        uint32_t *src = (uint32_t *)(m_framebuffer + (size_t)(y + r) * PFD_SCREEN_WIDTH);
        for (int x = 0; x < PFD_SCREEN_WIDTH / 2; x++) {
            uint32_t v = src[x];
            dst[x] = ((v & 0x00FF00FFu) << 8) | ((v & 0xFF00FF00u) >> 8);
        }
    }
    return m_stage;
}
