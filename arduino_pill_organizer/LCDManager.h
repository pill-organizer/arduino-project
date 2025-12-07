// lcd manager - i2c lcd 1602a display

#ifndef LCD_MANAGER_H
#define LCD_MANAGER_H

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

enum class DisplayMode {
    TIME_AND_STATUS,
    NEXT_PILL,
    SENSOR_DATA,
    ALARM_ACTIVE,
    CUSTOM_MESSAGE
};

class LCDManager {
public:
    LCDManager(uint8_t i2cAddress = 0x27, uint8_t cols = 16, uint8_t rows = 2);
    bool begin();
    void update();
    
    void showTimeAndStatus(uint8_t hour, uint8_t minute, uint8_t second,
                           bool wifiConnected, bool syncOk, bool colonVisible = true);
    void showNextPill(const char* medicineName, uint8_t hour, uint8_t minute);
    void showNoPills();
    void showSensorData(float temperature, float humidity);
    void showAlarmActive(const char* medicineName);
    void showMessage(const char* line1, const char* line2 = "");
    void showStartup();
    void showWiFiConnecting(const char* ssid);
    void showSyncing();
    
    void setBacklight(bool on);
    void clear();
    DisplayMode getMode() const;

private:
    LiquidCrystal_I2C _lcd;
    uint8_t _cols;
    uint8_t _rows;
    DisplayMode _currentMode;
    
    void createCustomChars();
    void printCentered(uint8_t row, const char* text);
    void printPadded(uint8_t row, uint8_t col, const char* text, uint8_t maxLen);
};

#endif
