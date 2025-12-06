/**
 * SerialProtocol.h
 * 
 * Communication protocol definitions for ESP8266 <-> Arduino
 * serial communication for LCD display control
 * 
 * Protocol Format:
 *   <CMD>:<DATA>\n
 * 
 * Commands:
 *   TIME:HH:MM:SS:WIFI:SYNC    - Display time with status
 *   PILL:NAME:HH:MM            - Display next pill
 *   NOPILL                     - No pills scheduled
 *   SENSOR:TEMP:HUMID          - Display sensor data
 *   ALARM:NAME                 - Show alarm
 *   MSG:LINE1:LINE2            - Custom message
 *   STARTUP                    - Show startup screen
 *   WIFICONN:SSID              - WiFi connecting
 *   SYNCING                    - Show syncing
 *   BACKLIGHT:0/1              - Control backlight
 *   CLEAR                      - Clear display
 */

#ifndef SERIAL_PROTOCOL_H
#define SERIAL_PROTOCOL_H

// ============================================
// Serial Communication Settings
// ============================================
#define SERIAL_BAUD_RATE 9600

// ============================================
// Command Identifiers
// ============================================
#define CMD_TIME        "TIME"
#define CMD_PILL        "PILL"
#define CMD_NOPILL      "NOPILL"
#define CMD_SENSOR      "SENSOR"
#define CMD_ALARM       "ALARM"
#define CMD_MESSAGE     "MSG"
#define CMD_STARTUP     "STARTUP"
#define CMD_WIFICONN    "WIFICONN"
#define CMD_SYNCING     "SYNCING"
#define CMD_BACKLIGHT   "BACKLIGHT"
#define CMD_CLEAR       "CLEAR"
#define CMD_PINHASH     "PINHASH"

// ============================================
// Protocol Constants
// ============================================
#define PROTOCOL_DELIMITER ':'
#define PROTOCOL_TERMINATOR '\n'
#define MAX_MESSAGE_LENGTH 80  // PINHASH needs 8 + 64 + null

#endif
