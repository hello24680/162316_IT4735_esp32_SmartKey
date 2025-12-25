/*
 * =====================================================================
 * MQTT Manager Header
 * =====================================================================
 * Manages MQTT connection and message handling
 */

#ifndef MQTT_MANAGER_H
#define MQTT_MANAGER_H

#include <PubSubClient.h>
#include <WiFi.h>

// Setup MQTT client
void setupMQTT();

// Reconnect to MQTT broker
void reconnectMQTT();

// MQTT callback for received messages
void mqttCallback(char* topic, byte* payload, unsigned int length);

// Maintain MQTT connection (call in loop)
void loopMQTT();

// Check if MQTT is connected
bool isMQTTConnected();

// Get MQTT client reference
PubSubClient& getMQTTClient();

#endif // MQTT_MANAGER_H
