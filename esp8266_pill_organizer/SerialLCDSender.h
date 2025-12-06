/**
 * SerialLCDSender.h
 * 
 * Sends LCD commands to Arduino via SoftwareSerial
 * Replaces direct LCDManager on ESP8266
 */

#ifndef SERIAL_LCD_SENDER_H
#define SERIAL_LCD_SENDER_H

#include <Arduino.h>
#include <SoftwareSerial.h>
#include "SerialProtocol.h"

class SerialLCDSender {
public:
    /**
     * Constructor
     * @param rxPin RX pin for SoftwareSerial (connect to Arduino TX)
     * @param txPin TX pin for SoftwareSerial (connect to Arduino RX)
     */
    SerialLCDSender(uint8_t rxPin, uint8_t txPin);
    
    /**
     * Initialize the serial connection
     */
    void begin();
    
    /**
     * Update (for colon blinking state tracking)
     */
    void update();
    
    // ----------------------------------------
    // Display Commands (mirror LCDManager API)
    // ----------------------------------------
    
    /**
     * Show time and status
     */
    void showTimeAndStatus(uint8_t hour, uint8_t minute, uint8_t second,
                           bool wifiConnected, bool syncOk);
    
    /**
     * Show next pill reminder
     */
    void showNextPill(const char* medicineName, uint8_t hour, uint8_t minute);
    
    /**
     * Show no pills scheduled message
     */
    void showNoPills();
    
    /**
     * Show sensor data
     */
    void showSensorData(float temperature, float humidity);
    
    /**
     * Show alarm active message
     */
    void showAlarmActive(const char* medicineName);
    
    /**
     * Show custom message
     */
    void showMessage(const char* line1, const char* line2 = "");
    
    /**
     * Show startup message
     */
    void showStartup();
    
    /**
     * Show WiFi connecting message
     */
    void showWiFiConnecting(const char* ssid);
    
    /**
     * Show sync in progress
     */
    void showSyncing();
    
    /**
     * Turn backlight on/off
     */
    void setBacklight(bool on);
    
    /**
     * Clear the display
     */
    void clear();
    
    /**
     * Send PIN hash to Arduino for authentication
     */
    void sendPinHash(const char* pinHash);

private:
    SoftwareSerial* _serial;
    uint8_t _rxPin;
    uint8_t _txPin;
    
    unsigned long _lastUpdateMs;
    bool _colonVisible;
    
    /**
     * Send a command string to Arduino
     */
    void sendCommand(const char* cmd);
};

#endif
