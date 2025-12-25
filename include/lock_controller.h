/*
 * =====================================================================
 * Lock Controller - Header
 * =====================================================================
 * Manages door lock state (LED mock for demo)
 */

#ifndef LOCK_CONTROLLER_H
#define LOCK_CONTROLLER_H

#include "types.h"

// ===== LOCK CONTROLLER API =====
void initLockController();
void unlockDoor();
void lockDoor();
void updateLockState();  // Called in loop() for auto-lock
DoorState getLockState();

#endif
