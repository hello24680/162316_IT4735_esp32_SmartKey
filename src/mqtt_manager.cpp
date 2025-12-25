/*
 * =====================================================================
 * MQTT Manager Implementation
 * =====================================================================
 */

#include "mqtt_manager.h"
#include "config.h"
#include "wifi_manager.h"
#include "lock_controller.h"
#include "display_manager.h"
#include "http_client.h"
#include "led_controller.h"

static WiFiClient mqttWifiClient;
static PubSubClient mqttClient(mqttWifiClient);

// Forward declarations
void syncCardsHTTP();

void mqttCallback(char* topic, byte* payload, unsigned int length) {
  Serial.println("\n=====================================================================");
  Serial.printf("[MQTT] ✉ Message received on topic: %s\n", topic);
  Serial.print("[MQTT] Payload: ");
  
  String message = "";
  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  Serial.println(message);
  
  // Handle commands
  if (message == "U") {
    Serial.println("[MQTT] 🔓 UNLOCK command received!");
    Serial.println("[MQTT] Action: Remote unlock");
    
    // Unlock door
    unlockDoor();
    displaySuccess();
    
    // Send log
    sendLogToServer("online", "", true);
    
  } else if (message == "D") {
    Serial.println("[MQTT] 📥 DOWNLOAD config command received!");
    Serial.println("[MQTT] Action: Sync password configuration");
    displaySyncing();
    // Note: Password sync not implemented in demo
    delay(1000);
    displayReady();
    
  } else if (message == "C") {
    Serial.println("[MQTT] 💳 UPDATE card list command received!");
    Serial.println("[MQTT] Action: Sync card list from server");
    displaySyncing();
    syncCardsHTTP();  // Fetch cards from server
    delay(1000);
    displayReady();
    
  } else {
    Serial.printf("[MQTT] ⚠ Unknown command: %s\n", message.c_str());
  }
  
  Serial.println("=====================================================================\n");
}

void setupMQTT() {
  Serial.println("\n[MQTT] Configuring MQTT client...");
  Serial.printf("[MQTT] Broker: %s:%d\n", MQTT_BROKER, MQTT_PORT);
  Serial.printf("[MQTT] Subscribe Topic: %s\n", MQTT_TOPIC);
  
  mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
  mqttClient.setCallback(mqttCallback);
  
  reconnectMQTT();
}

void reconnectMQTT() {
  if (!isWiFiConnected()) {
    return;
  }
  
  int attempts = 0;
  while (!mqttClient.connected() && attempts < 5) {
    Serial.print("[MQTT] Attempting connection... ");
    
    // Generate unique client ID
    String clientId = "ESP32Client-";
    clientId += String(random(0xffff), HEX);
    
    if (mqttClient.connect(clientId.c_str())) {
      Serial.println("✓ Connected!");
      
      // Subscribe to command topic
      if (mqttClient.subscribe(MQTT_TOPIC)) {
        Serial.printf("[MQTT] ✓ Subscribed to: %s\n", MQTT_TOPIC);
        blinkLED(2, 200);
      } else {
        Serial.println("[MQTT] ✗ Subscription failed!");
      }
    } else {
      Serial.printf("✗ Failed (rc=%d). Retrying...\n", mqttClient.state());
      delay(2000);
    }
    attempts++;
  }
  
  if (!mqttClient.connected()) {
    Serial.println("[MQTT] ⚠ Connection failed after 5 attempts. Will retry later.");
  }
}

void loopMQTT() {
  if (!mqttClient.connected()) {
    reconnectMQTT();
  }
  mqttClient.loop();
}

bool isMQTTConnected() {
  return mqttClient.connected();
}

PubSubClient& getMQTTClient() {
  return mqttClient;
}
