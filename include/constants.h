/*
 * =====================================================================
 * ESP32 Smart Lock - Hardware Constants
 * =====================================================================
 * Pin definitions and timing constants
 */

#ifndef CONSTANTS_H
#define CONSTANTS_H

// ===== RFID RC522 PINS (SPI) =====
#define RFID_SDA_PIN    5
#define RFID_RST_PIN    27
// SPI pins (default): SCK=18, MISO=19, MOSI=23

// ===== LCD I2C =====
#define LCD_ADDRESS     0x27    // Try 0x3F if 0x27 doesn't work
#define LCD_COLS        16
#define LCD_ROWS        2
// I2C pins: SDA=21, SCL=22

// ===== LED (Built-in) =====
#define LED_PIN         2

// ===== SERVO MOTOR =====
#define SERVO_PIN       13      // GPIO13 for servo control
#define SERVO_LOCKED    0       // Servo angle when locked (0 degrees)
#define SERVO_UNLOCKED  90      // Servo angle when unlocked (90 degrees)

// ===== TIMING CONSTANTS (milliseconds) =====
#define HTTP_TIMEOUT_MS         5000    // 5s
#define UNLOCK_DURATION_MS      7000    // LED on for 7s (mock unlock)
#define DISPLAY_MESSAGE_MS      2000    // Show message for 2s

// ===== SECURITY LIMITS =====
#define MAX_CACHED_CARDS        5       // Max 5 cards in cache

// ===== PREFERENCES STORAGE KEYS =====
#define PREF_NAMESPACE      "smartlock"
#define PREF_CARDS          "cards"
#define PREF_CARD_COUNT     "card_count"
#define PREF_LOCK_STATE     "lock_state"

#endif
