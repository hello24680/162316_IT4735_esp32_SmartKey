/*
 * =====================================================================
 * Storage Manager - Header
 * =====================================================================
 * Manages local cache using Preferences API
 */

#ifndef STORAGE_MANAGER_H
#define STORAGE_MANAGER_H

#include <Arduino.h>
#include "types.h"

// ===== STORAGE MANAGER API =====
void initStorage();
void saveCardCache(String cards[], int count);
void loadCardCache();
void saveLockState(DoorState state);
DoorState loadLockState();
void clearCache();

// External card cache variable
extern CardCache cardCache;

#endif
