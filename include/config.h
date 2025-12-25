/*
 * =====================================================================
 * Configuration Header
 * =====================================================================
 * Contains all configuration constants and defines
 */

#ifndef CONFIG_H
#define CONFIG_H

// =====================================================================
// CONFIGURATION - UPDATE THESE VALUES
// =====================================================================

// WiFi credentials
extern const char* WIFI_SSID;
extern const char* WIFI_PASSWORD;

// Server configuration
extern const char* SERVER_IP;
extern const int SERVER_PORT;
extern const char* API_PREFIX;

// MQTT configuration
extern const char* MQTT_BROKER;
extern const int MQTT_PORT;
extern const char* MQTT_TOPIC;

// Mock data configuration
extern const char* MOCK_CARD_ID;

// Timing configuration
extern const unsigned long SEND_INTERVAL;
extern const int HTTP_TIMEOUT;

// LED configuration
extern const int LED_PIN;

// Mock data types
extern const char* mockTypes[];
extern const int mockTypesCount;

#endif // CONFIG_H
