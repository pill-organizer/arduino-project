/**
 * LCDManager.cpp - I2C LCD 1602A Display Management Implementation
 */

#include "LCDManager.h"

// Custom character definitions (5x8 pixels)
// WiFi connected icon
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

// WiFi disconnected icon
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

// Sync OK icon (checkmark)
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

// Pill icon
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

// Temperature icon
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

// Humidity icon (droplet)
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

// Bell icon (alarm)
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

// Custom char indices
#define CHAR_IDX_WIFI      0
#define CHAR_IDX_NO_WIFI   1
#define CHAR_IDX_SYNC_OK   2
#define CHAR_IDX_PILL      3
#define CHAR_IDX_TEMP      4
#define CHAR_IDX_HUMIDITY  5
#define CHAR_IDX_BELL      6

// ============================================
// Constructor
// ============================================
LCDManager::LCDManager(uint8_t i2cAddress, uint8_t cols, uint8_t rows)
    : _lcd(i2cAddress, cols, rows)
    , _cols(cols)
    , _rows(rows)
    , _currentMode(DisplayMode::TIME_AND_STATUS)
    , _autoCycleEnabled(false)
    , _cycleIntervalMs(5000)
    , _lastCycleTimeMs(0)
    , _lastUpdateMs(0)
    , _colonVisible(true)
{
}

// ============================================
// Initialize
// ============================================
bool LCDManager::begin() {
    _lcd.init();
    _lcd.backlight();
    
    createCustomChars();
    
    clear();
    
    Serial.println("[LCD] Initialized");
    return true;
}

// ============================================
// Create Custom Characters
// ============================================
void LCDManager::createCustomChars() {
    uint8_t charBuffer[8];
    
    // Load from PROGMEM and create each character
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

// ============================================
// Update (call in loop)
// ============================================
void LCDManager::update() {
    unsigned long nowMs = millis();
    
    // Blink colon every 500ms for time display
    if (nowMs - _lastUpdateMs >= 500) {
        _lastUpdateMs = nowMs;
        _colonVisible = !_colonVisible;
    }
}

// ============================================
// Show Time and Status
// ============================================
void LCDManager::showTimeAndStatus(uint8_t hour, uint8_t minute, uint8_t second,
                                    bool wifiConnected, bool syncOk) {
    _currentMode = DisplayMode::TIME_AND_STATUS;
    
    // Line 1: Time centered
    char timeStr[17];
    char colon = _colonVisible ? ':' : ' ';
    snprintf(timeStr, sizeof(timeStr), "    %02d%c%02d%c%02d    ", 
             hour, colon, minute, colon, second);
    
    _lcd.setCursor(0, 0);
    _lcd.print(timeStr);
    
    // Line 2: Status icons and text
    _lcd.setCursor(0, 1);
    
    // WiFi status
    _lcd.write(wifiConnected ? CHAR_IDX_WIFI : CHAR_IDX_NO_WIFI);
    _lcd.print(wifiConnected ? "WiFi " : "---- ");
    
    // Sync status
    if (syncOk) {
        _lcd.write(CHAR_IDX_SYNC_OK);
        _lcd.print("Synced    ");
    } else {
        _lcd.print(" Not Synced");
    }
}

// ============================================
// Show Next Pill
// ============================================
void LCDManager::showNextPill(const char* medicineName, uint8_t hour, uint8_t minute) {
    _currentMode = DisplayMode::NEXT_PILL;
    
    // Line 1: "Next pill:" with icon
    _lcd.setCursor(0, 0);
    _lcd.write(CHAR_IDX_PILL);
    _lcd.print(" Next: ");
    
    // Time
    char timeStr[6];
    snprintf(timeStr, sizeof(timeStr), "%02d:%02d", hour, minute);
    _lcd.print(timeStr);
    _lcd.print("  ");
    
    // Line 2: Medicine name (truncated if needed)
    _lcd.setCursor(0, 1);
    printPadded(1, 0, medicineName, _cols);
}

// ============================================
// Show No Pills
// ============================================
void LCDManager::showNoPills() {
    _currentMode = DisplayMode::NEXT_PILL;
    
    _lcd.setCursor(0, 0);
    _lcd.write(CHAR_IDX_PILL);
    _lcd.print(" No pills      ");
    
    _lcd.setCursor(0, 1);
    _lcd.print("   scheduled    ");
}

// ============================================
// Show Sensor Data
// ============================================
void LCDManager::showSensorData(float temperature, float humidity) {
    _currentMode = DisplayMode::SENSOR_DATA;
    
    // Line 1: Temperature
    _lcd.setCursor(0, 0);
    _lcd.write(CHAR_IDX_TEMP);
    _lcd.print(" Temp: ");
    
    char tempStr[8];
    dtostrf(temperature, 4, 1, tempStr);
    _lcd.print(tempStr);
    _lcd.print("\xDF" "C  ");  // Degree symbol + C
    
    // Line 2: Humidity
    _lcd.setCursor(0, 1);
    _lcd.write(CHAR_IDX_HUMIDITY);
    _lcd.print(" Humid: ");
    
    char humStr[8];
    dtostrf(humidity, 4, 1, humStr);
    _lcd.print(humStr);
    _lcd.print("%  ");
}

// ============================================
// Show Alarm Active
// ============================================
void LCDManager::showAlarmActive(const char* medicineName) {
    _currentMode = DisplayMode::ALARM_ACTIVE;
    
    // Line 1: Alarm icon and message
    _lcd.setCursor(0, 0);
    _lcd.write(CHAR_IDX_BELL);
    _lcd.print(" PILL TIME! ");
    _lcd.write(CHAR_IDX_BELL);
    _lcd.print("  ");
    
    // Line 2: Medicine name
    _lcd.setCursor(0, 1);
    printPadded(1, 0, medicineName, _cols);
}

// ============================================
// Show Custom Message
// ============================================
void LCDManager::showMessage(const char* line1, const char* line2) {
    _currentMode = DisplayMode::CUSTOM_MESSAGE;
    
    _lcd.setCursor(0, 0);
    printPadded(0, 0, line1, _cols);
    
    _lcd.setCursor(0, 1);
    printPadded(1, 0, line2, _cols);
}

// ============================================
// Show Startup
// ============================================
void LCDManager::showStartup() {
    clear();
    printCentered(0, "Smart Pill");
    printCentered(1, "Organizer v2.0");
}

// ============================================
// Show WiFi Connecting
// ============================================
void LCDManager::showWiFiConnecting(const char* ssid) {
    _lcd.setCursor(0, 0);
    _lcd.print("Connecting WiFi ");
    
    _lcd.setCursor(0, 1);
    printPadded(1, 0, ssid, _cols);
}

// ============================================
// Show Syncing
// ============================================
void LCDManager::showSyncing() {
    printCentered(0, "Syncing...");
    printCentered(1, "Please wait");
}

// ============================================
// Backlight Control
// ============================================
void LCDManager::setBacklight(bool on) {
    if (on) {
        _lcd.backlight();
    } else {
        _lcd.noBacklight();
    }
}

// ============================================
// Clear Display
// ============================================
void LCDManager::clear() {
    _lcd.clear();
}

// ============================================
// Get Current Mode
// ============================================
DisplayMode LCDManager::getMode() const {
    return _currentMode;
}

// ============================================
// Set Auto Cycle
// ============================================
void LCDManager::setAutoCycle(bool enabled, unsigned long intervalMs) {
    _autoCycleEnabled = enabled;
    _cycleIntervalMs = intervalMs;
    _lastCycleTimeMs = millis();
}

// ============================================
// Helper: Print Centered
// ============================================
void LCDManager::printCentered(uint8_t row, const char* text) {
    uint8_t len = strlen(text);
    uint8_t startCol = 0;
    
    if (len < _cols) {
        startCol = (_cols - len) / 2;
    }
    
    _lcd.setCursor(0, row);
    
    // Print leading spaces
    for (uint8_t i = 0; i < startCol; i++) {
        _lcd.print(' ');
    }
    
    // Print text (truncated if too long)
    for (uint8_t i = 0; i < _cols - startCol && text[i] != '\0'; i++) {
        _lcd.print(text[i]);
    }
    
    // Print trailing spaces
    uint8_t endCol = startCol + len;
    for (uint8_t i = endCol; i < _cols; i++) {
        _lcd.print(' ');
    }
}

// ============================================
// Helper: Print Padded
// ============================================
void LCDManager::printPadded(uint8_t row, uint8_t col, const char* text, uint8_t maxLen) {
    _lcd.setCursor(col, row);
    
    uint8_t i = 0;
    while (i < maxLen && text[i] != '\0') {
        _lcd.print(text[i]);
        i++;
    }
    
    // Pad with spaces
    while (i < maxLen) {
        _lcd.print(' ');
        i++;
    }
}
