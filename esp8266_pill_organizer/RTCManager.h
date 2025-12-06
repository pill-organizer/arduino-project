/**
 * RTCManager.h - Real-Time Clock Management
 * 
 * Handles DS3231 RTC operations and NTP synchronization
 * for the Smart Pill Organizer
 */

#ifndef RTC_MANAGER_H
#define RTC_MANAGER_H

#include <Arduino.h>
#include <Wire.h>
#include <RTClib.h>
#include <time.h>

class RTCManager {
public:
    /**
     * Constructor
     * @param sdaPin I2C SDA pin
     * @param sclPin I2C SCL pin
     */
    RTCManager(uint8_t sdaPin = D2, uint8_t sclPin = D1);
    
    /**
     * Initialize the RTC module
     * @return true if RTC is found and initialized
     */
    bool begin();
    
    /**
     * Check if RTC lost power (time may be invalid)
     * @return true if RTC lost power
     */
    bool lostPower();
    
    /**
     * Sync RTC with NTP server
     * @param ntpServer NTP server address
     * @param gmtOffsetSec GMT offset in seconds
     * @param daylightOffsetSec Daylight saving offset in seconds
     * @return true if sync successful
     */
    bool syncWithNTP(const char* ntpServer, long gmtOffsetSec, int daylightOffsetSec);
    
    /**
     * Get current time from RTC
     * @return DateTime object with current time
     */
    DateTime now();
    
    /**
     * Get current hour (0-23)
     * @return Current hour
     */
    int getHour();
    
    /**
     * Get current minute (0-59)
     * @return Current minute
     */
    int getMinute();
    
    /**
     * Get current second (0-59)
     * @return Current second
     */
    int getSecond();
    
    /**
     * Get current day of week (1=Monday, 7=Sunday)
     * @return Day of week
     */
    int getDayOfWeek();
    
    /**
     * Get Unix timestamp
     * @return Unix timestamp (seconds)
     */
    uint32_t getUnixTime();
    
    /**
     * Get Unix timestamp in milliseconds
     * @return Unix timestamp (milliseconds)
     */
    uint64_t getUnixTimeMs();
    
    /**
     * Get Unix timestamp adjusted for timezone
     * @param gmtOffsetSec GMT offset in seconds
     * @param daylightOffsetSec Daylight saving offset in seconds
     * @return Adjusted Unix timestamp (seconds)
     */
    uint32_t getUTCUnixTime(long gmtOffsetSec, int daylightOffsetSec);
    
    /**
     * Get UTC Unix timestamp in milliseconds
     * @param gmtOffsetSec GMT offset in seconds
     * @param daylightOffsetSec Daylight saving offset in seconds
     * @return Adjusted Unix timestamp (milliseconds)
     */
    uint64_t getUTCUnixTimeMs(long gmtOffsetSec, int daylightOffsetSec);
    
    /**
     * Get RTC temperature (DS3231 has built-in temp sensor)
     * @return Temperature in Celsius
     */
    float getTemperature();
    
    /**
     * Get formatted time string
     * @return Time as "HH:MM:SS"
     */
    String getTimeString();
    
    /**
     * Get formatted date string
     * @return Date as "YYYY-MM-DD"
     */
    String getDateString();
    
    /**
     * Get formatted datetime string
     * @return DateTime as "YYYY-MM-DD HH:MM:SS"
     */
    String getDateTimeString();
    
    /**
     * Get ISO8601 formatted timestamp
     * @return Timestamp as "YYYY-MM-DDTHH:MM:SS"
     */
    String getISO8601Timestamp();
    
    /**
     * Set RTC time manually
     * @param dt DateTime object with new time
     */
    void setTime(const DateTime& dt);
    
    /**
     * Print current time to Serial
     */
    void printCurrentTime();
    
    /**
     * Check if RTC is initialized and working
     * @return true if RTC is ready
     */
    bool isReady() const;

private:
    RTC_DS3231 _rtc;
    uint8_t _sdaPin;
    uint8_t _sclPin;
    bool _initialized;
    
    void printRTCInfo();
};

#endif // RTC_MANAGER_H
