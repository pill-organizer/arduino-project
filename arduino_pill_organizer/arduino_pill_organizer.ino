// smart pill organizer - arduino controller

#include <Arduino.h>
#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>

#include "config.h"
#include "KeypadManager.h"
#include "PasswordManager.h"
#include "RelayController.h"
#include "LCDManager.h"
#include "SerialLCDReceiver.h"

// keypad layout
char keys[ROW_NUM][COLUMN_NUM] = {
  {'1','2','3', 'A'},
  {'4','5','6', 'B'},
  {'7','8','9', 'C'},
  {'*','0','#', 'D'}
};

byte pin_rows[ROW_NUM] = {9, 8, 7, 6};
byte pin_column[COLUMN_NUM] = {5, 4, 3, 2};

// managers
KeypadManager keypadManager(keys, pin_rows, pin_column, ROW_NUM, COLUMN_NUM);
PasswordManager passwordManager;
RelayController relayController(RELAY_PIN);
LCDManager lcdManager(LCD_I2C_ADDRESS, 16, 2);
SerialLCDReceiver serialReceiver(SOFT_RX_PIN, SOFT_TX_PIN, lcdManager, passwordManager);

void setup() {
    Serial.begin(9600);
    delay(100);
    
    // scan i2c bus for lcd
    Wire.begin();
    for (uint8_t addr = 0x20; addr < 0x40; addr++) {
        Wire.beginTransmission(addr);
        Wire.endTransmission();
    }
    
    if (lcdManager.begin()) {
        Serial.println(F("LCD OK"));
        lcdManager.showStartup();
    } else {
        Serial.println(F("LCD err"));
    }
    delay(1500);
    
    serialReceiver.begin();
    
    relayController.begin();
    relayController.setUnlockDuration(UNLOCK_DURATION);
    
    Serial.println(F("Ready"));
}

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
                lcdManager.showMessage("Door Open", "Access Granted");
                relayController.unlock();
                delay(5000);
            } else {
                lcdManager.showMessage("Access Denied", "Wrong PIN");
                delay(4000);
            }
            passwordManager.clearInput();
        } else {
            passwordManager.appendInput(key);
        }
    }
    
    delay(10);
}
