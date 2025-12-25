/*
 * =====================================================================
 * Lock Controller - Implementation
 * =====================================================================
 */

#include "lock_controller.h"
#include "constants.h"
#include "storage_manager.h"
#include "display_manager.h"
#include <Arduino.h>
#include <ESP32Servo.h>

// Lock state
static DoorState currentState = LOCKED;
static unsigned long unlockStartTime = 0;

// Servo instance
static Servo doorServo;

void initLockController() {
    Serial.println("[Lock] Initializing...");
    
    // Setup LED pin
    pinMode(LED_PIN, OUTPUT);
    
    // Setup Servo
    doorServo.attach(SERVO_PIN);
    doorServo.write(SERVO_LOCKED);  // Start at locked position
    delay(500);  // Wait for servo to reach position
    
    // Load previous state (always reset to LOCKED for safety)
    currentState = LOCKED;
    digitalWrite(LED_PIN, LOW);
    saveLockState(LOCKED);
    
    Serial.println("[Lock] ✓ Controller initialized (LOCKED)");
    Serial.printf("[Lock] ✓ Servo attached to GPIO%d\n", SERVO_PIN);
}

void unlockDoor() {
    Serial.println("[Lock] 🔓 Unlocking door...");
    
    currentState = UNLOCKED;
    unlockStartTime = millis();
    
    // Turn on LED
    digitalWrite(LED_PIN, HIGH);
    
    // Move servo to unlock position
    doorServo.write(SERVO_UNLOCKED);
    
    // Save state
    saveLockState(UNLOCKED);
    
    Serial.printf("[Lock] ✓ Door unlocked (Servo: %d°, LED: ON)\n", SERVO_UNLOCKED);
}

void lockDoor() {
    Serial.println("[Lock] 🔒 Locking door...");
    
    currentState = LOCKED;
    
    // Turn off LED
    digitalWrite(LED_PIN, LOW);
    
    // Move servo to lock position
    doorServo.write(SERVO_LOCKED);
    
    // Save state
    saveLockState(LOCKED);
    
    displayReady();
    
    Serial.printf("[Lock] ✓ Door locked (Servo: %d°, LED: OFF)\n", SERVO_LOCKED);
}

void updateLockState() {
    // Auto-lock after timeout
    if (currentState == UNLOCKED) {
        unsigned long currentTime = millis();
        
        // Prevent overflow issues - if unlockStartTime is 0 or invalid, lock immediately
        if (unlockStartTime == 0 || currentTime < unlockStartTime) {
            lockDoor();
            return;
        }
        
        unsigned long elapsed = currentTime - unlockStartTime;
        
        // Check if timeout exceeded
        if (elapsed >= UNLOCK_DURATION_MS) {
            // Timeout - auto lock
            lockDoor();
        } else {
            // Calculate remaining seconds (countdown from UNLOCK_DURATION_MS)
            unsigned long remaining = UNLOCK_DURATION_MS - elapsed;
            int countdown = remaining / 1000;
            
            // Update display with countdown
            displayUnlocked(countdown);
        }
    }
}

DoorState getLockState() {
    return currentState;
}
