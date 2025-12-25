/*
 * =====================================================================
 * Display Manager - Implementation
 * =====================================================================
 */

#include "display_manager.h"
#include "constants.h"
#include <LiquidCrystal_I2C.h>

// LCD instance
static LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLS, LCD_ROWS);

void initDisplay() {
    Serial.println("[LCD] Initializing...");
    
    lcd.init();
    lcd.backlight();
    
    // Test display
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Smart Lock");
    lcd.setCursor(0, 1);
    lcd.print("Initializing...");
    
    delay(1000);
    
    Serial.println("[LCD] ✓ Display initialized");
}

void displayReady() {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("    Ready");
    lcd.setCursor(0, 1);
    lcd.print("  Scan Card");
}

void displayProcessing() {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(" Processing...");
    lcd.setCursor(0, 1);
    lcd.print("  Please Wait");
}

void displaySuccess() {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Access Granted");
    lcd.setCursor(0, 1);
    lcd.print("   Welcome!");
}

void displayDenied() {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(" Access Denied");
    lcd.setCursor(0, 1);
    lcd.print("  Try Again");
}

void displayUnlocked(int countdown) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("   Unlocked");
    lcd.setCursor(0, 1);
    lcd.print("Auto-lock: ");
    lcd.print(countdown);
    lcd.print("s");
}

void displaySyncing() {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("  Syncing...");
    lcd.setCursor(0, 1);
    lcd.print("Update Config");
}

void displayOffline() {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(" Offline Mode");
    lcd.setCursor(0, 1);
    lcd.print("  Cache Only");
}
