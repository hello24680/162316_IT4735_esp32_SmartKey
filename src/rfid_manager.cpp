/*
 * =====================================================================
 * RFID Manager - Implementation
 * =====================================================================
 */

#include "rfid_manager.h"
#include "constants.h"
#include "types.h"
#include <MFRC522.h>
#include <SPI.h>

// RFID instance
static MFRC522 rfid(RFID_SDA_PIN, RFID_RST_PIN);

// External card cache (from storage_manager)
extern CardCache cardCache;

void initRFID() {
    Serial.println("[RFID] Initializing...");
    SPI.begin();
    rfid.PCD_Init();
    
    // Check if reader is connected
    byte version = rfid.PCD_ReadRegister(rfid.VersionReg);
    if (version == 0x00 || version == 0xFF) {
        Serial.println("[RFID] ✗ WARNING: Communication failure!");
        Serial.println("[RFID] Check connections:");
        Serial.printf("[RFID]   SDA -> GPIO%d\n", RFID_SDA_PIN);
        Serial.printf("[RFID]   RST -> GPIO%d\n", RFID_RST_PIN);
        Serial.println("[RFID]   SCK -> GPIO18, MISO -> GPIO19, MOSI -> GPIO23");
    } else {
        Serial.printf("[RFID] ✓ Reader initialized (version 0x%02X)\n", version);
    }
}

bool isCardPresent() {
    // Check for new card
    if (!rfid.PICC_IsNewCardPresent()) {
        return false;
    }
    
    // Try to read card
    if (!rfid.PICC_ReadCardSerial()) {
        return false;
    }
    
    return true;
}

String readCardUID() {
    String uid = "";
    
    // Read UID bytes
    for (byte i = 0; i < rfid.uid.size; i++) {
        // Convert to hex string
        if (rfid.uid.uidByte[i] < 0x10) {
            uid += "0";  // Leading zero for single digit hex
        }
        uid += String(rfid.uid.uidByte[i], HEX);
    }
    
    // Convert to uppercase
    uid.toUpperCase();
    
    // Halt PICC
    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
    
    // Print UID for easy copy
    Serial.println("=====================================================================");
    Serial.printf("[RFID] ✓ Card UID detected: %s\n", uid.c_str());
    Serial.println("---------------------------------------------------------------------");
    Serial.println("Copy this UID to add card in web interface:");
    Serial.println(uid);
    Serial.println("=====================================================================");
    
    return uid;
}

bool validateCard(String uid) {
    // Check against cached cards
    for (int i = 0; i < cardCache.count; i++) {
        if (cardCache.cards[i] == uid) {
            Serial.printf("[RFID] ✓ Card validated: %s\n", uid.c_str());
            return true;
        }
    }
    
    Serial.printf("[RFID] ✗ Invalid card: %s\n", uid.c_str());
    return false;
}
