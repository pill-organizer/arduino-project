/**
 * SensorManager.cpp - Environmental Sensor Management Implementation
 * 
 * Handles DHT11 temperature/humidity sensor operations
 * for the Smart Pill Organizer
 */

#include "SensorManager.h"

// ============================================
// Constructor
// ============================================
SensorManager::SensorManager(uint8_t dhtPin)
    : _dht(dhtPin)
    , _lastTemperature(0)
    , _lastHumidity(0)
    , _lastReadingValid(false)
{
}

SensorReading SensorManager::read() {
    SensorReading reading;
    reading.temperature = 0;
    reading.humidity = 0;
    reading.valid = false;
    reading.errorCode = 0;
    
    // Read from DHT11
    int result = _dht.readTemperatureHumidity(reading.temperature, reading.humidity);
    reading.errorCode = result;
    
    if (result == 0) {
        reading.valid = true;
        _lastTemperature = reading.temperature;
        _lastHumidity = reading.humidity;
        _lastReadingValid = true;
    } else {
        _lastReadingValid = false;
    }
    
    return reading;
}

// ============================================
// Getters
// ============================================
int SensorManager::getLastTemperature() const {
    return _lastTemperature;
}

int SensorManager::getLastHumidity() const {
    return _lastHumidity;
}

bool SensorManager::isLastReadingValid() const {
    return _lastReadingValid;
}

// ============================================
// Error Messages
// ============================================
String SensorManager::getErrorMessage(int errorCode) {
    switch (errorCode) {
        case 0:
            return "Success";
        case -1:
            return "Checksum error";
        case -2:
            return "Timeout error";
        default:
            return "Unknown error";
    }
}
