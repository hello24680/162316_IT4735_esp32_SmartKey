/*
 * =====================================================================
 * RFID Manager - Header
 * =====================================================================
 * Manages RFID card reading and validation
 */

#ifndef RFID_MANAGER_H
#define RFID_MANAGER_H

#include <Arduino.h>

// ===== RFID MANAGER API =====
void initRFID();
bool isCardPresent();
String readCardUID();           // Returns uppercase hex (e.g., "A1B2C3D4")
bool validateCard(String uid);  // Check against cached cards

#endif
