/*
 * =====================================================================
 * WiFi Manager Header
 * =====================================================================
 * Manages WiFi connection and status
 */

#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <WiFi.h>

// Setup WiFi connection
void setupWiFi();

// Check if WiFi is connected
bool isWiFiConnected();

#endif // WIFI_MANAGER_H
