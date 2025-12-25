/*
 * =====================================================================
 * LED Controller Implementation
 * =====================================================================
 */

#include "led_controller.h"
#include "config.h"

void initLED() {
  pinMode(LED_PIN, OUTPUT);
  setLED(false);
}

void blinkLED(int times, int delayMs) {
  for (int i = 0; i < times; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(delayMs);
    digitalWrite(LED_PIN, LOW);
    delay(delayMs);
  }
}

void setLED(bool state) {
  digitalWrite(LED_PIN, state ? HIGH : LOW);
}
