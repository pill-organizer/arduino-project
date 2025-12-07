// serial lcd receiver implementation

#include "SerialLCDReceiver.h"
#include "LCDManager.h"
#include "PasswordManager.h"

SerialLCDReceiver::SerialLCDReceiver(uint8_t rxPin, uint8_t txPin, LCDManager& lcd, PasswordManager& passwordMgr)
    : _rxPin(rxPin)
    , _txPin(txPin)
    , _lcd(lcd)
    , _passwordMgr(passwordMgr)
    , _bufferIndex(0)
{
    _serial = new SoftwareSerial(rxPin, txPin);
    memset(_buffer, 0, sizeof(_buffer));
}

void SerialLCDReceiver::begin() {
    _serial->begin(SERIAL_BAUD_RATE);
}

void SerialLCDReceiver::update() {
    while (_serial->available()) {
        char c = _serial->read();
        
        if (c == PROTOCOL_TERMINATOR) {
            _buffer[_bufferIndex] = '\0';
            if (_bufferIndex > 0) {
                processCommand(_buffer);
            }
            _bufferIndex = 0;
            memset(_buffer, 0, sizeof(_buffer));
        } else if (_bufferIndex < MAX_MESSAGE_LENGTH - 1) {
            _buffer[_bufferIndex++] = c;
        }
    }
}

bool SerialLCDReceiver::available() {
    return _serial->available() > 0;
}

char* SerialLCDReceiver::getToken(char** str, char delimiter) {
    if (*str == NULL || **str == '\0') {
        return NULL;
    }
    
    char* start = *str;
    char* end = strchr(start, delimiter);
    
    if (end != NULL) {
        *end = '\0';
        *str = end + 1;
    } else {
        *str = start + strlen(start);
    }
    
    return start;
}

void SerialLCDReceiver::processCommand(const char* cmd) {
    char cmdCopy[MAX_MESSAGE_LENGTH];
    strncpy(cmdCopy, cmd, sizeof(cmdCopy) - 1);
    cmdCopy[sizeof(cmdCopy) - 1] = '\0';
    
    char* ptr = cmdCopy;
    char* command = getToken(&ptr, PROTOCOL_DELIMITER);
    
    if (command == NULL) {
        return;
    }
    
    // time command
    if (strcmp(command, CMD_TIME) == 0) {
        char* hourStr = getToken(&ptr, PROTOCOL_DELIMITER);
        char* minStr = getToken(&ptr, PROTOCOL_DELIMITER);
        char* secStr = getToken(&ptr, PROTOCOL_DELIMITER);
        char* wifiStr = getToken(&ptr, PROTOCOL_DELIMITER);
        char* syncStr = getToken(&ptr, PROTOCOL_DELIMITER);
        char* colonStr = getToken(&ptr, PROTOCOL_DELIMITER);
        
        if (hourStr && minStr && secStr && wifiStr && syncStr) {
            uint8_t hour = atoi(hourStr);
            uint8_t minute = atoi(minStr);
            uint8_t second = atoi(secStr);
            bool wifi = atoi(wifiStr) == 1;
            bool sync = atoi(syncStr) == 1;
            bool colonVisible = colonStr ? (atoi(colonStr) == 1) : true;
            
            _lcd.showTimeAndStatus(hour, minute, second, wifi, sync, colonVisible);
        }
    }
    // pill command
    else if (strcmp(command, CMD_PILL) == 0) {
        char* name = getToken(&ptr, PROTOCOL_DELIMITER);
        char* hourStr = getToken(&ptr, PROTOCOL_DELIMITER);
        char* minStr = getToken(&ptr, PROTOCOL_DELIMITER);
        
        if (name && hourStr && minStr) {
            uint8_t hour = atoi(hourStr);
            uint8_t minute = atoi(minStr);
            _lcd.showNextPill(name, hour, minute);
        }
    }
    // no pill command
    else if (strcmp(command, CMD_NOPILL) == 0) {
        _lcd.showNoPills();
    }
    // sensor command
    else if (strcmp(command, CMD_SENSOR) == 0) {
        char* tempStr = getToken(&ptr, PROTOCOL_DELIMITER);
        char* humStr = getToken(&ptr, PROTOCOL_DELIMITER);
        
        if (tempStr && humStr) {
            float temp = atof(tempStr);
            float humid = atof(humStr);
            _lcd.showSensorData(temp, humid);
        }
    }
    // alarm command
    else if (strcmp(command, CMD_ALARM) == 0) {
        char* name = getToken(&ptr, PROTOCOL_DELIMITER);
        if (name) {
            _lcd.showAlarmActive(name);
        }
    }
    // message command
    else if (strcmp(command, CMD_MESSAGE) == 0) {
        char* line1 = getToken(&ptr, PROTOCOL_DELIMITER);
        char* line2 = getToken(&ptr, PROTOCOL_DELIMITER);
        
        _lcd.showMessage(line1 ? line1 : "", line2 ? line2 : "");
    }
    // startup command
    else if (strcmp(command, CMD_STARTUP) == 0) {
        _lcd.showStartup();
    }
    // wifi connecting command
    else if (strcmp(command, CMD_WIFICONN) == 0) {
        char* ssid = getToken(&ptr, PROTOCOL_DELIMITER);
        if (ssid) {
            _lcd.showWiFiConnecting(ssid);
        }
    }
    // syncing command
    else if (strcmp(command, CMD_SYNCING) == 0) {
        _lcd.showSyncing();
    }
    // backlight command
    else if (strcmp(command, CMD_BACKLIGHT) == 0) {
        char* stateStr = getToken(&ptr, PROTOCOL_DELIMITER);
        if (stateStr) {
            _lcd.setBacklight(atoi(stateStr) == 1);
        }
    }
    // clear command
    else if (strcmp(command, CMD_CLEAR) == 0) {
        _lcd.clear();
    }
    // pin hash command
    else if (strcmp(command, CMD_PINHASH) == 0) {
        char* hash = getToken(&ptr, PROTOCOL_DELIMITER);
        if (hash) {
            _passwordMgr.setPinHash(hash);
        }
    }
}
