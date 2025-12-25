/*
 * =====================================================================
 * HTTP Client Implementation
 * =====================================================================
 */

#include "http_client.h"
#include "config.h"
#include "wifi_manager.h"
#include "storage_manager.h"
#include "constants.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>

static WiFiClient wifiClient;

void sendLogToServer(const char* openType, const char* cardId, bool status) {
  // Check WiFi connection
  if (!isWiFiConnected()) {
    Serial.println("[HTTP] ✗ WiFi not connected! Skipping log.");
    return;
  }
  
  HTTPClient http;
  
  // Construct full URL
  String url = String("http://") + SERVER_IP + ":" + String(SERVER_PORT) + API_PREFIX + "/log";
  
  Serial.printf("[HTTP] POST %s\n", url.c_str());
  
  // Begin HTTP connection
  http.begin(wifiClient, url);
  http.addHeader("Content-Type", "application/json");
  http.setTimeout(HTTP_TIMEOUT_MS);
  
  // Create JSON payload
  JsonDocument doc;
  doc["open_type"] = openType;
  doc["status"] = status;  // Changed from "open_status" to "status" to match server
  if (strlen(cardId) > 0) {
    doc["card_id"] = cardId;
  }
  
  String jsonPayload;
  serializeJson(doc, jsonPayload);
  
  Serial.printf("[HTTP] Payload: %s\n", jsonPayload.c_str());
  
  // Send POST request
  int httpResponseCode = http.POST(jsonPayload);
  
  // Handle response
  if (httpResponseCode == 201 || httpResponseCode == 200) {
    Serial.printf("[HTTP] ✓ Log sent successfully (HTTP %d)\n", httpResponseCode);
  } else if (httpResponseCode > 0) {
    Serial.printf("[HTTP] ✗ Error: HTTP %d\n", httpResponseCode);
  } else {
    Serial.printf("[HTTP] ✗ Connection Error: %s\n", http.errorToString(httpResponseCode).c_str());
  }
  
  http.end();
}

void syncCardsHTTP() {
  // Check WiFi connection
  if (!isWiFiConnected()) {
    Serial.println("[HTTP] ✗ WiFi not connected! Cannot sync cards.");
    return;
  }
  
  HTTPClient http;
  
  // Construct full URL - FIX: Changed from /cardIds to /card_id to match server route
  String url = String("http://") + SERVER_IP + ":" + String(SERVER_PORT) + API_PREFIX + "/card_id";
  
  Serial.printf("[HTTP] GET %s\n", url.c_str());
  
  // Begin HTTP connection
  http.begin(wifiClient, url);
  http.setTimeout(HTTP_TIMEOUT_MS);
  
  // Send GET request
  int httpResponseCode = http.GET();
  
  // Handle response
  if (httpResponseCode == 200) {
    String responseBody = http.getString();
    
    Serial.println("[HTTP] Response body:");
    Serial.println(responseBody);
    
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, responseBody);
    
    if (!error) {
      JsonArray cardsArray = doc.as<JsonArray>();
      
      Serial.printf("[HTTP] Found %d cards in response\n", cardsArray.size());
      
      String cards[MAX_CACHED_CARDS];
      int count = 0;
      
      // Extract card IDs (max 5)
      for (JsonObject card : cardsArray) {
        bool isDeleted = card["is_deleted"] | false;
        String cardId = card["id_card"].as<String>();
        
        Serial.printf("[HTTP] Card %d: %s (deleted=%d)\n", count+1, cardId.c_str(), isDeleted);
        
        if (!isDeleted && count < MAX_CACHED_CARDS) {
          cards[count++] = cardId;
        }
      }
      
      // Save to cache
      saveCardCache(cards, count);
      
      Serial.printf("[HTTP] ✓ Synced %d cards from server\n", count);
    } else {
      Serial.printf("[HTTP] ✗ JSON parsing error: %s\n", error.c_str());
    }
    
  } else if (httpResponseCode > 0) {
    Serial.printf("[HTTP] ✗ Error: HTTP %d\n", httpResponseCode);
  } else {
    Serial.printf("[HTTP] ✗ Connection Error: %s\n", http.errorToString(httpResponseCode).c_str());
  }
  
  http.end();
}
