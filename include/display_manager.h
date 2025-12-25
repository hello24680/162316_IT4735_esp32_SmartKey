/*
 * =====================================================================
 * Display Manager - Header
 * =====================================================================
 * Manages LCD 16x2 I2C display
 */

#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <Arduino.h>

// ===== DISPLAY MANAGER API =====
void initDisplay();
void displayReady();
void displayProcessing();
void displaySuccess();
void displayDenied();
void displayUnlocked(int countdown);
void displaySyncing();
void displayOffline();

#endif
