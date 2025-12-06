/**
 * SensorManager.h - Environmental Sensor Management
 * 
 * Handles DHT11 temperature/humidity sensor operations
 * for the Smart Pill Organizer
 */

#ifndef SENSOR_MANAGER_H
#define SENSOR_MANAGER_H

#include <Arduino.h>
#include <DHT11.h>

// Sensor reading result structure
struct SensorReading {
    int temperature;    // Temperature in Celsius
    int humidity;       // Humidity in percentage
    bool valid;         // Whether the reading is valid
    int errorCode;      // Error code if reading failed
};

class SensorManager {
public:
    /**
     * Constructor
     * @param dhtPin DHT11 data pin
     */
    SensorManager(uint8_t dhtPin);
    
    /**
     * Read temperature and humidity from DHT11
     * @return SensorReading struct with values and validity flag
     */
    SensorReading read();
    
    /**
     * Get last valid temperature reading
     * @return Temperature in Celsius
     */
    int getLastTemperature() const;
    
    /**
     * Get last valid humidity reading
     * @return Humidity percentage
     */
    int getLastHumidity() const;
    
    /**
     * Check if last reading was valid
     * @return true if last reading was successful
     */
    bool isLastReadingValid() const;
    
    /**
     * Get error message for a given error code
     * @param errorCode DHT11 error code
     * @return Human-readable error message
     */
    static String getErrorMessage(int errorCode);

private:
    DHT11 _dht;
    int _lastTemperature;
    int _lastHumidity;
    bool _lastReadingValid;
};

#endif // SENSOR_MANAGER_H
