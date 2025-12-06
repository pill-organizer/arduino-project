/**
 * RTCManager.cpp - Real-Time Clock Management Implementation
 * 
 * Handles DS3231 RTC operations and NTP synchronization
 * for the Smart Pill Organizer
 */

#include "RTCManager.h"

// ============================================
// Constructor
// ============================================
RTCManager::RTCManager(uint8_t sdaPin, uint8_t sclPin)
    : _sdaPin(sdaPin)
    , _sclPin(sclPin)
    , _initialized(false)
{
}

// ============================================
// Initialization
// ============================================
bool RTCManager::begin() {
    Wire.begin(_sdaPin, _sclPin);
    
    if (!_rtc.begin()) {
        Serial.println(F("RTC err"));
        _initialized = false;
        return false;
    }
    
    _initialized = true;
    Serial.println(F("RTC OK"));
    return true;
}

// ============================================
// Power Status
// ============================================
bool RTCManager::lostPower() {
    if (!_initialized) return true;
    return _rtc.lostPower();
}

// ============================================
// NTP Synchronization
// ============================================
bool RTCManager::syncWithNTP(const char* ntpServer, long gmtOffsetSec, int daylightOffsetSec) {
    configTime(gmtOffsetSec, daylightOffsetSec, ntpServer, "time.nist.gov");
    
    time_t ntpTime = 0;
    int retry = 0;
    
    while (ntpTime < 1000000000 && retry < 30) {
        delay(500);
        time(&ntpTime);
        retry++;
    }
    
    if (ntpTime < 1000000000) {
        Serial.println(F("NTP err"));
        return false;
    }
    
    struct tm timeinfo;
    localtime_r(&ntpTime, &timeinfo);
    Serial.println(F("NTP OK"));
    
    // Create DateTime from NTP
    DateTime ntpDateTime(
        timeinfo.tm_year + 1900,
        timeinfo.tm_mon + 1,
        timeinfo.tm_mday,
        timeinfo.tm_hour,
        timeinfo.tm_min,
        timeinfo.tm_sec
    );
    
    // Compare with RTC time
    if (_initialized) {
        DateTime rtcNow = _rtc.now();
        int32_t diff = ntpDateTime.unixtime() - rtcNow.unixtime();
        
        if (abs(diff) > 60) {
            _rtc.adjust(ntpDateTime);
        }
    }
    
    return true;
}

// ============================================
// Time Getters
// ============================================
DateTime RTCManager::now() {
    if (!_initialized) {
        return DateTime(2000, 1, 1, 0, 0, 0);
    }
    return _rtc.now();
}

int RTCManager::getHour() {
    return now().hour();
}

int RTCManager::getMinute() {
    return now().minute();
}

int RTCManager::getSecond() {
    return now().second();
}

int RTCManager::getDayOfWeek() {
    // RTClib returns 0=Sunday, 1=Monday, ..., 6=Saturday
    // We need 1=Monday, 2=Tuesday, ..., 7=Sunday
    int dow = now().dayOfTheWeek();
    if (dow == 0) {
        return 7;  // Sunday -> 7
    }
    return dow;  // 1-6 stays the same (Mon-Sat)
}

uint32_t RTCManager::getUnixTime() {
    return now().unixtime();
}

uint64_t RTCManager::getUnixTimeMs() {
    return (uint64_t)now().unixtime() * 1000ULL;
}

uint32_t RTCManager::getUTCUnixTime(long gmtOffsetSec, int daylightOffsetSec) {
    return getUnixTime() - (gmtOffsetSec + daylightOffsetSec);
}

uint64_t RTCManager::getUTCUnixTimeMs(long gmtOffsetSec, int daylightOffsetSec) {
    return ((uint64_t)getUnixTime() - (gmtOffsetSec + daylightOffsetSec)) * 1000ULL;
}

float RTCManager::getTemperature() {
    if (!_initialized) return 0.0f;
    return _rtc.getTemperature();
}

// ============================================
// Formatted Strings
// ============================================
String RTCManager::getTimeString() {
    DateTime dt = now();
    char buffer[12];
    snprintf(buffer, sizeof(buffer), "%02d:%02d:%02d", 
        dt.hour(), dt.minute(), dt.second());
    return String(buffer);
}

String RTCManager::getDateString() {
    DateTime dt = now();
    char buffer[12];
    snprintf(buffer, sizeof(buffer), "%04d-%02d-%02d", 
        dt.year(), dt.month(), dt.day());
    return String(buffer);
}

String RTCManager::getDateTimeString() {
    DateTime dt = now();
    char buffer[25];
    snprintf(buffer, sizeof(buffer), "%04d-%02d-%02d %02d:%02d:%02d",
        dt.year(), dt.month(), dt.day(),
        dt.hour(), dt.minute(), dt.second());
    return String(buffer);
}

String RTCManager::getISO8601Timestamp() {
    DateTime dt = now();
    char buffer[25];
    snprintf(buffer, sizeof(buffer), "%04d-%02d-%02dT%02d:%02d:%02d",
        dt.year(), dt.month(), dt.day(),
        dt.hour(), dt.minute(), dt.second());
    return String(buffer);
}

// ============================================
// Time Setter
// ============================================
void RTCManager::setTime(const DateTime& dt) {
    if (!_initialized) return;
    _rtc.adjust(dt);
}

// ============================================
// Status
// ============================================
void RTCManager::printCurrentTime() {
    // Removed verbose logging
}

bool RTCManager::isReady() const {
    return _initialized;
}

// ============================================
// Private Helpers
// ============================================
void RTCManager::printRTCInfo() {
    // Removed verbose logging
}
