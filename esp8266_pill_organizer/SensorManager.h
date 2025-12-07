// sensor manager - dht11 temp/humidity

#ifndef SENSOR_MANAGER_H
#define SENSOR_MANAGER_H

#include <Arduino.h>
#include <DHT11.h>

// sensor reading result structure
struct SensorReading {
    int temperature;    
    int humidity;       
    bool valid;         // if the reading is valid
    int errorCode;      // error code 
};

class SensorManager {
public:
    // Constructor
     
    SensorManager(uint8_t dhtPin);
    
    SensorReading read();
    int getLastTemperature() const;
    int getLastHumidity() const;
    bool isLastReadingValid() const;
    static String getErrorMessage(int errorCode);

private:
    DHT11 _dht;
    int _lastTemperature;
    int _lastHumidity;
    bool _lastReadingValid;
};

#endif
