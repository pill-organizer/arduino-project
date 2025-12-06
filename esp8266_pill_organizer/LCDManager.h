/**
 * LCDManager.h - I2C LCD 1602A Display Management
 * 
 * Handles displaying time, pill schedules, sensor data,
 * and status messages on the LCD
 */

#ifndef LCD_MANAGER_H
#define LCD_MANAGER_H

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

// Display modes
enum class DisplayMode {
    TIME_AND_STATUS,    // Default: shows time and WiFi/sync status
    NEXT_PILL,          // Shows next scheduled pill
    SENSOR_DATA,        // Shows temperature and humidity
    ALARM_ACTIVE,       // Shows alarm message
    CUSTOM_MESSAGE      // Shows custom message
};

class LCDManager {
public:
    /**
     * Constructor
     * @param i2cAddress I2C address of LCD (usually 0x27 or 0x3F)
     * @param cols Number of columns (16 for 1602)
     * @param rows Number of rows (2 for 1602)
     */
    LCDManager(uint8_t i2cAddress = 0x27, uint8_t cols = 16, uint8_t rows = 2);
    
    /**
     * Initialize the LCD
     * @return true if successful
     */
    bool begin();
    
    /**
     * Update display (call in loop for animations/scrolling)
     */
    void update();
    
    // ----------------------------------------
    // Display Modes
    // ----------------------------------------
    
    /**
     * Show time and status (default mode)
     * @param hour Current hour (0-23)
     * @param minute Current minute (0-59)
     * @param second Current second (0-59)
     * @param wifiConnected WiFi connection status
     * @param syncOk Sync status
     */
    void showTimeAndStatus(uint8_t hour, uint8_t minute, uint8_t second,
                           bool wifiConnected, bool syncOk);
    
    /**
     * Show next pill reminder
     * @param medicineName Name of the medicine
     * @param hour Scheduled hour
     * @param minute Scheduled minute
     */
    void showNextPill(const char* medicineName, uint8_t hour, uint8_t minute);
    
    /**
     * Show no pills scheduled message
     */
    void showNoPills();
    
    /**
     * Show sensor data
     * @param temperature Temperature in Celsius
     * @param humidity Humidity percentage
     */
    void showSensorData(float temperature, float humidity);
    
    /**
     * Show alarm active message
     * @param medicineName Name of the medicine for the alarm
     */
    void showAlarmActive(const char* medicineName);
    
    /**
     * Show custom message
     * @param line1 First line text (max 16 chars)
     * @param line2 Second line text (max 16 chars)
     */
    void showMessage(const char* line1, const char* line2 = "");
    
    /**
     * Show startup message
     */
    void showStartup();
    
    /**
     * Show WiFi connecting message
     * @param ssid WiFi SSID
     */
    void showWiFiConnecting(const char* ssid);
    
    /**
     * Show sync in progress
     */
    void showSyncing();
    
    // ----------------------------------------
    // Display Control
    // ----------------------------------------
    
    /**
     * Turn backlight on/off
     * @param on true to turn on
     */
    void setBacklight(bool on);
    
    /**
     * Clear the display
     */
    void clear();
    
    /**
     * Get current display mode
     */
    DisplayMode getMode() const;
    
    /**
     * Set auto-cycle through display modes
     * @param enabled Enable/disable cycling
     * @param intervalMs Cycle interval in milliseconds
     */
    void setAutoCycle(bool enabled, unsigned long intervalMs = 5000);

private:
    LiquidCrystal_I2C _lcd;
    uint8_t _cols;
    uint8_t _rows;
    DisplayMode _currentMode;
    
    bool _autoCycleEnabled;
    unsigned long _cycleIntervalMs;
    unsigned long _lastCycleTimeMs;
    
    unsigned long _lastUpdateMs;
    bool _colonVisible;  // For blinking colon in time display
    
    // Custom characters
    void createCustomChars();
    
    // Helper to center text
    void printCentered(uint8_t row, const char* text);
    
    // Helper to pad/truncate string to fit display
    void printPadded(uint8_t row, uint8_t col, const char* text, uint8_t maxLen);
};

#endif // LCD_MANAGER_H
