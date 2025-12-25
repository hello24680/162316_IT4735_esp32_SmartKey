/*
 * =====================================================================
 * Storage Manager - Implementation
 * =====================================================================
 */

#include "storage_manager.h"
#include "constants.h"
#include <Preferences.h>

// Preferences instance
static Preferences preferences;

// Global card cache
CardCache cardCache;

void initStorage() {
    Serial.println("[Storage] Initializing...");
    
    preferences.begin(PREF_NAMESPACE, false);  // Read-write mode
    
    // Load cached data
    loadCardCache();
    
    Serial.printf("[Storage] ✓ Initialized (%d cards cached)\n", cardCache.count);
}

void saveCardCache(String cards[], int count) {
    // Limit to max cards
    if (count > MAX_CACHED_CARDS) {
        count = MAX_CACHED_CARDS;
    }
    
    // Save count
    preferences.putInt(PREF_CARD_COUNT, count);
    
    // Save each card
    for (int i = 0; i < count; i++) {
        String key = String(PREF_CARDS) + String(i);
        preferences.putString(key.c_str(), cards[i]);
        Serial.printf("[Storage] Cached card %d: %s\n", i+1, cards[i].c_str());
    }
    
    // Update global cache
    cardCache.count = count;
    for (int i = 0; i < count; i++) {
        cardCache.cards[i] = cards[i];
    }
    
    Serial.printf("[Storage] ✓ Saved %d cards\n", count);
}

void loadCardCache() {
    // Load count
    cardCache.count = preferences.getInt(PREF_CARD_COUNT, 0);
    
    // Load each card
    for (int i = 0; i < cardCache.count; i++) {
        String key = String(PREF_CARDS) + String(i);
        cardCache.cards[i] = preferences.getString(key.c_str(), "");
        Serial.printf("[Storage] Loaded card %d: %s\n", i+1, cardCache.cards[i].c_str());
    }
    
    if (cardCache.count == 0) {
        Serial.println("[Storage] ⚠ No cards in cache - online sync required");
    }
}

void saveLockState(DoorState state) {
    preferences.putInt(PREF_LOCK_STATE, state);
    Serial.printf("[Storage] Lock state saved: %s\n", stateToString(state));
}

DoorState loadLockState() {
    int state = preferences.getInt(PREF_LOCK_STATE, LOCKED);
    Serial.printf("[Storage] Lock state loaded: %s\n", stateToString((DoorState)state));
    return (DoorState)state;
}

void clearCache() {
    Serial.println("[Storage] Clearing cache...");
    preferences.clear();
    cardCache.count = 0;
    Serial.println("[Storage] ✓ Cache cleared");
}
