// lcd manager implementation

#include "LCDManager.h"

// custom characters (5x8 pixels)
const uint8_t CHAR_WIFI[] PROGMEM = {
    0b00000,
    0b01110,
    0b10001,
    0b00100,
    0b01010,
    0b00000,
    0b00100,
    0b00000
};

const uint8_t CHAR_NO_WIFI[] PROGMEM = {
    0b00000,
    0b01110,
    0b10001,
    0b00100,
    0b01010,
    0b10001,
    0b00100,
    0b00000
};

const uint8_t CHAR_SYNC_OK[] PROGMEM = {
    0b00000,
    0b00001,
    0b00010,
    0b10100,
    0b01000,
    0b00000,
    0b00000,
    0b00000
};

const uint8_t CHAR_PILL[] PROGMEM = {
    0b00000,
    0b01110,
    0b11111,
    0b11111,
    0b11111,
    0b01110,
    0b00000,
    0b00000
};

const uint8_t CHAR_TEMP[] PROGMEM = {
    0b00100,
    0b01010,
    0b01010,
    0b01010,
    0b01010,
    0b10001,
    0b10001,
    0b01110
};

const uint8_t CHAR_HUMIDITY[] PROGMEM = {
    0b00100,
    0b00100,
    0b01010,
    0b01010,
    0b10001,
    0b10001,
    0b10001,
    0b01110
};

const uint8_t CHAR_BELL[] PROGMEM = {
    0b00100,
    0b01110,
    0b01110,
    0b01110,
    0b11111,
    0b00000,
    0b00100,
    0b00000
};

#define CHAR_IDX_WIFI      0
#define CHAR_IDX_NO_WIFI   1
#define CHAR_IDX_SYNC_OK   2
#define CHAR_IDX_PILL      3
#define CHAR_IDX_TEMP      4
#define CHAR_IDX_HUMIDITY  5
#define CHAR_IDX_BELL      6

LCDManager::LCDManager(uint8_t i2cAddress, uint8_t cols, uint8_t rows)
    : _lcd(i2cAddress, cols, rows)
    , _cols(cols)
    , _rows(rows)
    , _currentMode(DisplayMode::TIME_AND_STATUS)
{
}

bool LCDManager::begin() {
    _lcd.init();
    _lcd.backlight();
    
    createCustomChars();
    
    clear();
    return true;
}

void LCDManager::createCustomChars() {
    uint8_t charBuffer[8];
    
    memcpy_P(charBuffer, CHAR_WIFI, 8);
    _lcd.createChar(CHAR_IDX_WIFI, charBuffer);
    
    memcpy_P(charBuffer, CHAR_NO_WIFI, 8);
    _lcd.createChar(CHAR_IDX_NO_WIFI, charBuffer);
    
    memcpy_P(charBuffer, CHAR_SYNC_OK, 8);
    _lcd.createChar(CHAR_IDX_SYNC_OK, charBuffer);
    
    memcpy_P(charBuffer, CHAR_PILL, 8);
    _lcd.createChar(CHAR_IDX_PILL, charBuffer);
    
    memcpy_P(charBuffer, CHAR_TEMP, 8);
    _lcd.createChar(CHAR_IDX_TEMP, charBuffer);
    
    memcpy_P(charBuffer, CHAR_HUMIDITY, 8);
    _lcd.createChar(CHAR_IDX_HUMIDITY, charBuffer);
    
    memcpy_P(charBuffer, CHAR_BELL, 8);
    _lcd.createChar(CHAR_IDX_BELL, charBuffer);
}

void LCDManager::update() {
}

void LCDManager::showTimeAndStatus(uint8_t hour, uint8_t minute, uint8_t second,
                                    bool wifiConnected, bool syncOk, bool colonVisible) {
    _currentMode = DisplayMode::TIME_AND_STATUS;
    
    char timeStr[17];
    char colon = colonVisible ? ':' : ' ';
    snprintf(timeStr, sizeof(timeStr), "    %02d%c%02d%c%02d    ", 
             hour, colon, minute, colon, second);
    
    _lcd.setCursor(0, 0);
    _lcd.print(timeStr);
    
    _lcd.setCursor(0, 1);
    
    _lcd.write(wifiConnected ? CHAR_IDX_WIFI : CHAR_IDX_NO_WIFI);
    _lcd.print(wifiConnected ? "WiFi " : "---- ");
    
    if (syncOk) {
        _lcd.write(CHAR_IDX_SYNC_OK);
        _lcd.print("Synced    ");
    } else {
        _lcd.print(" Not Synced");
    }
}

void LCDManager::showNextPill(const char* medicineName, uint8_t hour, uint8_t minute) {
    _currentMode = DisplayMode::NEXT_PILL;
    
    _lcd.setCursor(0, 0);
    _lcd.write(CHAR_IDX_PILL);
    _lcd.print(" Next: ");
    
    char timeStr[6];
    snprintf(timeStr, sizeof(timeStr), "%02d:%02d", hour, minute);
    _lcd.print(timeStr);
    _lcd.print("  ");
    
    _lcd.setCursor(0, 1);
    printPadded(1, 0, medicineName, _cols);
}

void LCDManager::showNoPills() {
    _currentMode = DisplayMode::NEXT_PILL;
    
    _lcd.setCursor(0, 0);
    _lcd.write(CHAR_IDX_PILL);
    _lcd.print(" No pills      ");
    
    _lcd.setCursor(0, 1);
    _lcd.print("   scheduled    ");
}

void LCDManager::showSensorData(float temperature, float humidity) {
    _currentMode = DisplayMode::SENSOR_DATA;
    
    _lcd.setCursor(0, 0);
    _lcd.write(CHAR_IDX_TEMP);
    _lcd.print(" Temp: ");
    
    char tempStr[8];
    dtostrf(temperature, 4, 1, tempStr);
    _lcd.print(tempStr);
    _lcd.print("\xDF" "C  ");
    
    _lcd.setCursor(0, 1);
    _lcd.write(CHAR_IDX_HUMIDITY);
    _lcd.print(" Humid: ");
    
    char humStr[8];
    dtostrf(humidity, 4, 1, humStr);
    _lcd.print(humStr);
    _lcd.print("%  ");
}

void LCDManager::showAlarmActive(const char* medicineName) {
    _currentMode = DisplayMode::ALARM_ACTIVE;
    
    _lcd.setCursor(0, 0);
    _lcd.write(CHAR_IDX_BELL);
    _lcd.print(" PILL TIME! ");
    _lcd.write(CHAR_IDX_BELL);
    _lcd.print("  ");
    
    _lcd.setCursor(0, 1);
    printPadded(1, 0, medicineName, _cols);
}

void LCDManager::showMessage(const char* line1, const char* line2) {
    _currentMode = DisplayMode::CUSTOM_MESSAGE;
    
    _lcd.setCursor(0, 0);
    printPadded(0, 0, line1, _cols);
    
    _lcd.setCursor(0, 1);
    printPadded(1, 0, line2, _cols);
}

void LCDManager::showStartup() {
    clear();
    printCentered(0, "Smart Pill");
    printCentered(1, "Organizer");
}

void LCDManager::showWiFiConnecting(const char* ssid) {
    _lcd.setCursor(0, 0);
    _lcd.print("Connecting WiFi ");
    
    _lcd.setCursor(0, 1);
    printPadded(1, 0, ssid, _cols);
}

void LCDManager::showSyncing() {
    printCentered(0, "Syncing...");
    printCentered(1, "Please wait");
}

void LCDManager::setBacklight(bool on) {
    if (on) {
        _lcd.backlight();
    } else {
        _lcd.noBacklight();
    }
}

void LCDManager::clear() {
    _lcd.clear();
}

DisplayMode LCDManager::getMode() const {
    return _currentMode;
}

void LCDManager::printCentered(uint8_t row, const char* text) {
    uint8_t len = strlen(text);
    uint8_t startCol = 0;
    
    if (len < _cols) {
        startCol = (_cols - len) / 2;
    }
    
    _lcd.setCursor(0, row);
    
    for (uint8_t i = 0; i < startCol; i++) {
        _lcd.print(' ');
    }
    
    for (uint8_t i = 0; i < _cols - startCol && text[i] != '\0'; i++) {
        _lcd.print(text[i]);
    }
    
    uint8_t endCol = startCol + len;
    for (uint8_t i = endCol; i < _cols; i++) {
        _lcd.print(' ');
    }
}

void LCDManager::printPadded(uint8_t row, uint8_t col, const char* text, uint8_t maxLen) {
    _lcd.setCursor(col, row);
    
    uint8_t i = 0;
    while (i < maxLen && text[i] != '\0') {
        _lcd.print(text[i]);
        i++;
    }
    
    while (i < maxLen) {
        _lcd.print(' ');
        i++;
    }
}
