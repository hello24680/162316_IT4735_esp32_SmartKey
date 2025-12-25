/*
 * =====================================================================
 * HTTP Client Header
 * =====================================================================
 * Handles HTTP requests to server
 */

#ifndef HTTP_CLIENT_H
#define HTTP_CLIENT_H

#include <Arduino.h>

// Send log to server via HTTP POST
void sendLogToServer(const char* openType, const char* cardId, bool status);

// Sync cards from server via HTTP GET
void syncCardsHTTP();

#endif // HTTP_CLIENT_H
