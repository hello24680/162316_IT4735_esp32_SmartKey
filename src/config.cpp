/*
 * =====================================================================
 * Configuration Implementation
 * =====================================================================
 */

#include "config.h"

// =====================================================================
// CONFIGURATION VALUES - UPDATE THESE
// =====================================================================

// WiFi credentials
const char* WIFI_SSID = "POCO X4 GT";        // TODO 1: Replace with your WiFi SSID
const char* WIFI_PASSWORD = "12101210";     // TODO 2: Replace with your WiFi password

// Server configuration
const char* SERVER_IP = "10.126.99.218";         // TODO 3: Replace with your server IP (use ipconfig)
const int SERVER_PORT = 2701;
const char* API_PREFIX = "/api/v1";

// MQTT configuration
const char* MQTT_BROKER = "broker.hivemq.com";  // Changed from mqtt.eclipseprojects.io if needed
const int MQTT_PORT = 1883;
const char* MQTT_TOPIC = "/iot/20251/mqtt/hedspi";

// Mock data configuration
const char* MOCK_CARD_ID = "CARD_12345";         // Fixed card ID for testing

// Timing configuration
const unsigned long SEND_INTERVAL = 5000;        // Send data every 5 seconds
const int HTTP_TIMEOUT = 5000;                   // HTTP request timeout (5 seconds)

// LED configuration
const int LED_PIN = 2;                           // Built-in LED on ESP32

// Mock data types (sequential rotation)
const char* mockTypes[] = {"card", "password", "online"};
const int mockTypesCount = 3;
