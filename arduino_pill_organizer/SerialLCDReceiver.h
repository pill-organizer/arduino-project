/**
 * SerialLCDReceiver.h
 * 
 * Receives LCD commands from ESP8266 via SoftwareSerial
 * and forwards them to the LCDManager
 */

#ifndef SERIAL_LCD_RECEIVER_H
#define SERIAL_LCD_RECEIVER_H

#include <Arduino.h>
#include <SoftwareSerial.h>
#include "SerialProtocol.h"

// Forward declaration
class LCDManager;
class PasswordManager;

class SerialLCDReceiver {
public:
    /**
     * Constructor
     * @param rxPin RX pin for SoftwareSerial (connect to ESP8266 TX)
     * @param txPin TX pin for SoftwareSerial (connect to ESP8266 RX)
     * @param lcd Reference to LCDManager
     * @param passwordMgr Reference to PasswordManager
     */
    SerialLCDReceiver(uint8_t rxPin, uint8_t txPin, LCDManager& lcd, PasswordManager& passwordMgr);
    
    /**
     * Initialize the serial connection
     */
    void begin();
    
    /**
     * Check for incoming commands and process them
     * Must be called regularly in the main loop
     */
    void update();
    
    /**
     * Check if data is available
     * @return true if there is pending data
     */
    bool available();

private:
    SoftwareSerial* _serial;
    LCDManager& _lcd;
    PasswordManager& _passwordMgr;
    uint8_t _rxPin;
    uint8_t _txPin;
    
    char _buffer[MAX_MESSAGE_LENGTH];
    uint8_t _bufferIndex;
    
    /**
     * Process a complete command line
     */
    void processCommand(const char* cmd);
    
    /**
     * Parse and extract next token from command string
     * @param str Pointer to string pointer (will be modified)
     * @param delimiter Delimiter character
     * @return Pointer to token or NULL
     */
    char* getToken(char** str, char delimiter);
};

#endif
