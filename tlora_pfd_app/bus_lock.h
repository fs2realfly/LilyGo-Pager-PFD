/**
 * @file bus_lock.h
 * @brief Shared SPI bus mutex (perf-fix2.1)
 *
 * On the T-LoRa Pager the ST7796 display and the MicroSD card sit on
 * the SAME SPI bus, and Arduino SPI transfers are not thread-safe
 * across cores. A Core 0 SD transfer (writer task / KML conversion)
 * interleaved with a Core 1 display push corrupts both streams --
 * this was the "garbled screen for ~2 s when stopping a recording"
 * bug (KML conversion runs on Core 0 while the UI keeps pushing).
 *
 * Rule: every app-level SD operation and every display push takes
 * this mutex. Long operations (KML streaming) take it per chunk so
 * the display stays alive between chunks.
 */
#pragma once

#include <Arduino.h>

extern SemaphoreHandle_t g_bus_mutex;

struct BusGuard {
    BusGuard()  { if (g_bus_mutex) xSemaphoreTake(g_bus_mutex, portMAX_DELAY); }
    ~BusGuard() { if (g_bus_mutex) xSemaphoreGive(g_bus_mutex); }
    BusGuard(const BusGuard &) = delete;
    BusGuard &operator=(const BusGuard &) = delete;
};
