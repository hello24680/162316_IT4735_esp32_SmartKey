/*
 * =====================================================================
 * LED Controller Header
 * =====================================================================
 * Controls LED indicators for status feedback
 */

#ifndef LED_CONTROLLER_H
#define LED_CONTROLLER_H

#include <Arduino.h>

// Initialize LED
void initLED();

// Blink LED multiple times
void blinkLED(int times, int delayMs);

// Set LED state (on/off)
void setLED(bool state);

#endif // LED_CONTROLLER_H
