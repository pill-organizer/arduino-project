/**
 * SerialLCDSender.cpp
 * 
 * Implementation of SerialLCDSender class
 */

#include "SerialLCDSender.h"

SerialLCDSender::SerialLCDSender(uint8_t rxPin, uint8_t txPin)
    : _rxPin(rxPin)
    , _txPin(txPin)
    , _lastUpdateMs(0)
    , _colonVisible(true)
{
    _serial = new SoftwareSerial(rxPin, txPin);
}

void SerialLCDSender::begin() {
    _serial->begin(SERIAL_BAUD_RATE);
}

void SerialLCDSender::update() {
    unsigned long nowMs = millis();
    
    // Track colon blink state every 500ms
    if (nowMs - _lastUpdateMs >= 500) {
        _lastUpdateMs = nowMs;
        _colonVisible = !_colonVisible;
    }
}

void SerialLCDSender::sendCommand(const char* cmd) {
    _serial->print(cmd);
    _serial->print(PROTOCOL_TERMINATOR);
}

void SerialLCDSender::showTimeAndStatus(uint8_t hour, uint8_t minute, uint8_t second,
                                         bool wifiConnected, bool syncOk) {
    char cmd[MAX_MESSAGE_LENGTH];
    snprintf(cmd, sizeof(cmd), "%s:%02d:%02d:%02d:%d:%d:%d", 
             CMD_TIME, hour, minute, second, 
             wifiConnected ? 1 : 0, 
             syncOk ? 1 : 0,
             _colonVisible ? 1 : 0);
    sendCommand(cmd);
}

void SerialLCDSender::showNextPill(const char* medicineName, uint8_t hour, uint8_t minute) {
    char cmd[MAX_MESSAGE_LENGTH];
    snprintf(cmd, sizeof(cmd), "%s:%s:%02d:%02d", CMD_PILL, medicineName, hour, minute);
    sendCommand(cmd);
}

void SerialLCDSender::showNoPills() {
    sendCommand(CMD_NOPILL);
}

void SerialLCDSender::showSensorData(float temperature, float humidity) {
    char cmd[MAX_MESSAGE_LENGTH];
    char tempStr[8], humStr[8];
    dtostrf(temperature, 4, 1, tempStr);
    dtostrf(humidity, 4, 1, humStr);
    snprintf(cmd, sizeof(cmd), "%s:%s:%s", CMD_SENSOR, tempStr, humStr);
    sendCommand(cmd);
}

void SerialLCDSender::showAlarmActive(const char* medicineName) {
    char cmd[MAX_MESSAGE_LENGTH];
    snprintf(cmd, sizeof(cmd), "%s:%s", CMD_ALARM, medicineName);
    sendCommand(cmd);
}

void SerialLCDSender::showMessage(const char* line1, const char* line2) {
    char cmd[MAX_MESSAGE_LENGTH];
    snprintf(cmd, sizeof(cmd), "%s:%s:%s", CMD_MESSAGE, line1, line2 ? line2 : "");
    sendCommand(cmd);
}

void SerialLCDSender::showStartup() {
    sendCommand(CMD_STARTUP);
}

void SerialLCDSender::showWiFiConnecting(const char* ssid) {
    char cmd[MAX_MESSAGE_LENGTH];
    snprintf(cmd, sizeof(cmd), "%s:%s", CMD_WIFICONN, ssid);
    sendCommand(cmd);
}

void SerialLCDSender::showSyncing() {
    sendCommand(CMD_SYNCING);
}

void SerialLCDSender::setBacklight(bool on) {
    char cmd[MAX_MESSAGE_LENGTH];
    snprintf(cmd, sizeof(cmd), "%s:%d", CMD_BACKLIGHT, on ? 1 : 0);
    sendCommand(cmd);
}

void SerialLCDSender::clear() {
    sendCommand(CMD_CLEAR);
}

void SerialLCDSender::sendPinHash(const char* pinHash) {
    char cmd[80];  // PINHASH: + 64 char hash + null
    snprintf(cmd, sizeof(cmd), "%s:%s", CMD_PINHASH, pinHash);
    sendCommand(cmd);
}
