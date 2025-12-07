// serial protocol - esp8266 <-> arduino communication

#ifndef SERIAL_PROTOCOL_H
#define SERIAL_PROTOCOL_H

// serial settings
#define SERIAL_BAUD_RATE 9600

// commands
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

// protocol constants
#define PROTOCOL_DELIMITER ':'
#define PROTOCOL_TERMINATOR '\n'
#define MAX_MESSAGE_LENGTH 80

#endif
