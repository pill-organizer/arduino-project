// firebase manager - realtime database with service account auth

#ifndef FIREBASE_MANAGER_H
#define FIREBASE_MANAGER_H

#include <Arduino.h>

// forward declaration for schedule structure
struct Schedule;

class FirebaseManager {
public:
    // Constructor
    FirebaseManager(const char* databaseUrl, 
                    const char* projectId, 
                    const char* clientEmail, 
                    const char* privateKey);
    

    // Destructor

    ~FirebaseManager();
    
    
    bool begin(time_t currentTime);
    
    void loop();
    
    
    bool isReady() const;
    
    
    bool loadConfig(bool& buzzerEnabled, bool& pushEnabled,
                    int& minTemp, int& maxTemp, int& minHumidity, int& maxHumidity);
    
    bool loadPinHash(String& pinHash);
    
    int loadSchedules(Schedule* schedules, int maxSchedules);
    
    bool sendEnvironmentalData(int temperature, int humidity, uint64_t timestampMs);
    
    bool createNotification(const String& medicine, uint64_t timestampMs);
    
    bool checkSyncRequest();
   
    bool clearSyncRequest();
  
    bool updateLastSync(uint64_t timestampMs);
  
    String getLastError() const;
    
  
    int getLastErrorCode() const;

private:
    const char* _databaseUrl;
    const char* _projectId;
    const char* _clientEmail;
    const char* _privateKey;
    
    // this prevents multiple definition errors from the library
    void* _sslClient;
    void* _aClient;
    void* _saAuth;
    void* _app;
    void* _database;
    
    bool _initialized;
    String _lastError;
    int _lastErrorCode;
    
    void configureSSL();
};

#endif 
