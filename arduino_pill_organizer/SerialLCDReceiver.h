// serial lcd receiver - commands from esp8266

#ifndef SERIAL_LCD_RECEIVER_H
#define SERIAL_LCD_RECEIVER_H

#include <Arduino.h>
#include <SoftwareSerial.h>
#include "SerialProtocol.h"

class LCDManager;
class PasswordManager;

class SerialLCDReceiver {
public:
    SerialLCDReceiver(uint8_t rxPin, uint8_t txPin, LCDManager& lcd, PasswordManager& passwordMgr);
    void begin();
    void update();
    bool available();

private:
    SoftwareSerial* _serial;
    LCDManager& _lcd;
    PasswordManager& _passwordMgr;
    uint8_t _rxPin;
    uint8_t _txPin;
    
    char _buffer[MAX_MESSAGE_LENGTH];
    uint8_t _bufferIndex;
    
    void processCommand(const char* cmd);
    char* getToken(char** str, char delimiter);
};

#endif
