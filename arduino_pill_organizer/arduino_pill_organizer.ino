/**
 * Arduino Keypad Door Lock + LCD Display - Modular Architecture v2.0
 * 
 * Hardware:
 *   - Arduino Uno/Nano
 *   - 4x4 Matrix Keypad
 *   - Relay Module (controls door lock)
 *   - I2C LCD 1602A Display
 *   - SoftwareSerial connection to ESP8266
 * 
 * Features:
 *   - Multiple password support
 *   - Automatic door lock after timeout
 *   - Receives LCD commands from ESP8266 via SoftwareSerial
 *   - Modular class-based architecture
 * 
 * Architecture:
 *   - KeypadManager       - Handles keypad input detection
 *   - PasswordManager     - Manages password storage and validation
 *   - RelayController     - Controls door lock relay with auto-timeout
 *   - LCDManager          - Handles I2C LCD display
 *   - SerialLCDReceiver   - Receives LCD commands from ESP8266
 * 
 * Wiring (Arduino <-> ESP8266):
 *   - Arduino Pin 10 (RX) <-> ESP8266 D7 (TX) via voltage divider (3.3V)
 *   - Arduino Pin 11 (TX) <-> ESP8266 D8 (RX)
 *   - Common GND
 * 
 * I2C LCD Wiring:
 *   - LCD SDA <-> Arduino A4
 *   - LCD SCL <-> Arduino A5
 *   - LCD VCC <-> 5V
 *   - LCD GND <-> GND
 */

// ============================================
// Library Includes
// ============================================
#include <Arduino.h>
#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>

// Include configuration
#include "config.h"

// Include custom managers
#include "KeypadManager.h"
#include "PasswordManager.h"
#include "RelayController.h"
#include "LCDManager.h"
#include "SerialLCDReceiver.h"

// ============================================
// Keypad Configuration
// ============================================
char keys[ROW_NUM][COLUMN_NUM] = {
  {'1','2','3', 'A'},
  {'4','5','6', 'B'},
  {'7','8','9', 'C'},
  {'*','0','#', 'D'}
};

byte pin_rows[ROW_NUM] = {9, 8, 7, 6};      // Connect to row pinouts of keypad
byte pin_column[COLUMN_NUM] = {5, 4, 3, 2}; // Connect to column pinouts of keypad

// ============================================
// Manager Instances
// ============================================
KeypadManager keypadManager(keys, pin_rows, pin_column, ROW_NUM, COLUMN_NUM);
PasswordManager passwordManager;
RelayController relayController(RELAY_PIN);
LCDManager lcdManager(LCD_I2C_ADDRESS, 16, 2);  // 16 columns, 2 rows
SerialLCDReceiver serialReceiver(SOFT_RX_PIN, SOFT_TX_PIN, lcdManager, passwordManager);

// ============================================
// SETUP
// ============================================
void setup() {
    Serial.begin(9600);
    delay(100);
    
    // Scan I2C bus to find LCD address
    Wire.begin();
    for (uint8_t addr = 0x20; addr < 0x40; addr++) {
        Wire.beginTransmission(addr);
        Wire.endTransmission();
    }
    
    // Initialize LCD
    if (lcdManager.begin()) {
        Serial.println(F("LCD OK"));
        lcdManager.showStartup();
    } else {
        Serial.println(F("LCD err"));
    }
    delay(1500);
    
    // Initialize serial receiver for ESP8266 communication
    serialReceiver.begin();
    
    // PIN hash will be received from ESP8266 via serial (PINHASH command)
    // No hardcoded passwords needed
    
    // Initialize relay controller
    relayController.begin();
    relayController.setUnlockDuration(UNLOCK_DURATION);
    
    Serial.println(F("Ready"));
}

// ============================================
// MAIN LOOP
// ============================================
void loop() {
    serialReceiver.update();
    lcdManager.update();
    relayController.update();
    
    char key = keypadManager.getKey();
    
    if (key) {
        if (key == '*') {
            passwordManager.clearInput();
        } else if (key == '#') {
            if (passwordManager.validateCurrentInput()) {
                relayController.unlock();
            }
            passwordManager.clearInput();
        } else {
            passwordManager.appendInput(key);
        }
    }
    
    delay(10);
}
