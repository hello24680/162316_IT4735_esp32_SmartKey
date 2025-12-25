/*
 * =====================================================================
 * WiFi Manager Implementation
 * =====================================================================
 */

#include "wifi_manager.h"
#include "config.h"
#include "led_controller.h"

void setupWiFi() {
  Serial.println("\n[WiFi] Connecting to WiFi...");
  Serial.printf("[WiFi] SSID: %s\n", WIFI_SSID);
  
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n[WiFi] ✓ Connected!");
    Serial.printf("[WiFi] IP Address: %s\n", WiFi.localIP().toString().c_str());
    Serial.printf("[WiFi] Signal Strength: %d dBm\n", WiFi.RSSI());
    
    // Blink LED 3 times to indicate WiFi success
    blinkLED(3, 200);
  } else {
    Serial.println("\n[WiFi] ✗ Connection failed!");
    Serial.println("[WiFi] Please check SSID and password, then reset ESP32");
    while(1) {
      blinkLED(1, 100);
      delay(900);
    }
  }
}

bool isWiFiConnected() {
  return WiFi.status() == WL_CONNECTED;
}
