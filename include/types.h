/*
 * =====================================================================
 * ESP32 Smart Lock - Type Definitions
 * =====================================================================
 * Data structures and enums used across the project
 */

#ifndef TYPES_H
#define TYPES_H

#include <Arduino.h>

// ===== DOOR STATE ENUM =====
enum DoorState {
    LOCKED,      // Door locked, LED off
    UNLOCKED     // Door unlocked, LED on
};

// ===== CARD CACHE STRUCTURE =====
struct CardCache {
    String cards[5];  // Max 5 cards for demo
    int count;
};

// ===== HELPER FUNCTIONS =====
inline const char* stateToString(DoorState state) {
    switch(state) {
        case LOCKED: return "LOCKED";
        case UNLOCKED: return "UNLOCKED";
        default: return "UNKNOWN";
    }
}

#endif
