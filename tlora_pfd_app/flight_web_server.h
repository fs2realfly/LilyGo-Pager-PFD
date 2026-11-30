/**
 * @file flight_web_server.h
 * @brief Embedded Web Server for Flight Log access, download, and deletion via Wi-Fi SoftAP
 */

#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include "config.h"
#include "flight_data.h"
#include "flight_logger.h"

class FlightWebServer {
public:
    FlightWebServer();
    ~FlightWebServer();

    /**
     * @brief Start Wi-Fi SoftAP and launch the Web Server
     * @return true if started successfully
     */
    bool begin();

    /**
     * @brief Stop Web Server and turn off Wi-Fi radio to save power
     */
    void stop();

    /**
     * @brief Toggle Wi-Fi and Web Server state on/off
     * @return true if Wi-Fi is now active
     */
    bool toggle();

    /**
     * @brief Handle incoming HTTP client requests (call in main loop)
     */
    void loop();

    /**
     * @brief Check if Wi-Fi and Web Server are running
     */
    bool isRunning() const { return m_running; }

    /**
     * @brief Get IP address of SoftAP interface
     */
    IPAddress getIP() const { return m_ap_ip; }

    /**
     * @brief Get SSID of SoftAP
     */
    const char* getSSID() const { return WIFI_AP_SSID; }

private:
    bool       m_running;
    WebServer *m_server;
    IPAddress  m_ap_ip;

    void setupRoutes();
    void handleRoot();
    void handleFileList();
    void handleStatus();
    void handleDownload();
    void handleDelete();
    void handleConvertKml();
    void handleNotFound();
};

extern FlightWebServer g_web_server;
