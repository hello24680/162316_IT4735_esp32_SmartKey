/*
 * =====================================================================
 * ESP32 Smart Lock - RFID Demo
 * =====================================================================
 * 
 * FEATURES (Demo Version):
 * - RFID card scanning and validation
 * - LCD 16x2 display for status
 * - LED mock unlock (GPIO2)
 * - WiFi + MQTT commands (U/C/D)
 * - HTTP sync cards & post logs
 * - Local cache (max 5 cards)
 * 
 * =====================================================================
 * HARDWARE CONNECTIONS:
 * =====================================================================
 * RFID RC522:
 *   SDA -> GPIO5, RST -> GPIO27
 *   SCK -> GPIO18, MISO -> GPIO19, MOSI -> GPIO23
 * 
 * LCD I2C:
 *   SDA -> GPIO21, SCL -> GPIO22
 * 
 * LED: Built-in GPIO2
 * 
 * =====================================================================
 * CONFIGURATION:
 * =====================================================================
 * Edit src/config.cpp:
 *   - WIFI_SSID
 *   - WIFI_PASSWORD
 *   - SERVER_IP
 * 
 * =====================================================================
 */

#include <Arduino.h>
#include "config.h"
#include "wifi_manager.h"
#include "mqtt_manager.h"
#include "http_client.h"
#include "storage_manager.h"
#include "display_manager.h"
#include "rfid_manager.h"
#include "lock_controller.h"

// =====================================================================
// GLOBAL VARIABLES
// =====================================================================
static unsigned long lastSyncTime = 0;
const unsigned long SYNC_INTERVAL_MS = 60000;  // Sync every 30 seconds

// =====================================================================
// SETUP
// =====================================================================

void setup() {
  // Initialize Serial
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n\n=====================================================================");
  Serial.println("ESP32 Smart Lock - RFID Demo");
  Serial.println("=====================================================================\n");
  
  // Initialize modules
  initStorage();        // Load cached cards
  initDisplay();        // LCD screen
  initRFID();          // RFID reader
  initLockController(); // LED & state
  
  // Setup network
  setupWiFi();
  setupMQTT();
  
  // Sync cards on first boot
  if (cardCache.count == 0 && isWiFiConnected()) {
    displaySyncing();
    syncCardsHTTP();
  }
  
  // Initialize last sync time
  lastSyncTime = millis();
  
  displayReady();
  
  Serial.println("=====================================================================");
  Serial.println("✓ Setup Complete - Ready to scan cards!");
  Serial.println("=====================================================================\n");
}

// =====================================================================
// MAIN LOOP
// =====================================================================

void loop() {
  // Maintain connections
  loopMQTT();
  
  // Update lock state (auto-lock timer)
  updateLockState();
  
  // Auto-sync cards every 30 seconds (if WiFi connected and door is locked)
  if (isWiFiConnected() && getLockState() == LOCKED) {
    unsigned long currentTime = millis();
    if (currentTime - lastSyncTime >= SYNC_INTERVAL_MS) {
      Serial.println("[Main] Auto-sync triggered (30s interval)");
      displaySyncing();
      syncCardsHTTP();
      lastSyncTime = currentTime;
      delay(1000);  // Show sync message briefly
      displayReady();
    }
  }
  
  // Check for RFID card
  if (isCardPresent()) {
    // Show processing
    displayProcessing();
    
    // Read card UID
    String uid = readCardUID();
    
    // Validate against cache
    if (validateCard(uid)) {
      // Success - Access granted
      Serial.println("[Main] ✓ Access granted");
      displaySuccess();
      unlockDoor();
      sendLogToServer("card", uid.c_str(), true);
    } else {
      // Failed - Access denied (gửi log để track)
      Serial.println("[Main] ✗ Access denied - Card not in cache");
      displayDenied();
      sendLogToServer("card", uid.c_str(), false);  // Gửi log với status=false
    }
    
    // Show result for 2 seconds
    delay(2000);
    
    // Return to ready if locked
    if (getLockState() == LOCKED) {
      displayReady();
    }
  }
  
  delay(100);  // Loop delay
}