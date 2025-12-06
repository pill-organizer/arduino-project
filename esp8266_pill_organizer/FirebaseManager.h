/**
 * FirebaseManager.h - Firebase Database Management
 * 
 * Handles Firebase Realtime Database operations with Service Account auth
 * for the Smart Pill Organizer
 */

#ifndef FIREBASE_MANAGER_H
#define FIREBASE_MANAGER_H

#include <Arduino.h>

// Forward declaration for schedule structure
struct Schedule;

class FirebaseManager {
public:
    /**
     * Constructor
     * @param databaseUrl Firebase Realtime Database URL
     * @param projectId Firebase project ID
     * @param clientEmail Service account email
     * @param privateKey Service account private key
     */
    FirebaseManager(const char* databaseUrl, 
                    const char* projectId, 
                    const char* clientEmail, 
                    const char* privateKey);
    
    /**
     * Destructor
     */
    ~FirebaseManager();
    
    /**
     * Initialize Firebase with Service Account authentication
     * @param currentTime Current Unix timestamp (for JWT)
     * @return true if initialization successful
     */
    bool begin(time_t currentTime);
    
    /**
     * Maintain Firebase connection - call in loop()
     */
    void loop();
    
    /**
     * Check if Firebase is ready for operations
     * @return true if authenticated and ready
     */
    bool isReady() const;
    
    /**
     * Load device configuration from Firebase
     * @param buzzerEnabled Output: buzzer enabled setting
     * @param pushEnabled Output: push notifications enabled setting
     * @param minTemp Output: minimum allowed temperature
     * @param maxTemp Output: maximum allowed temperature
     * @param minHumidity Output: minimum allowed humidity
     * @param maxHumidity Output: maximum allowed humidity
     * @return true if config loaded successfully
     */
    bool loadConfig(bool& buzzerEnabled, bool& pushEnabled,
                    int& minTemp, int& maxTemp, int& minHumidity, int& maxHumidity);
    
    /**
     * Load PIN hash from Firebase
     * @param pinHash Output: SHA256 hash of PIN (64 chars)
     * @return true if loaded successfully
     */
    bool loadPinHash(String& pinHash);
    
    /**
     * Load pill schedules from Firebase
     * @param schedules Array to store schedules
     * @param maxSchedules Maximum number of schedules
     * @return Number of schedules loaded
     */
    int loadSchedules(Schedule* schedules, int maxSchedules);
    
    /**
     * Send environmental data to Firebase
     * @param temperature Temperature in Celsius
     * @param humidity Humidity percentage
     * @param timestampMs Unix timestamp in milliseconds
     * @return true if data sent successfully
     */
    bool sendEnvironmentalData(int temperature, int humidity, uint64_t timestampMs);
    
    /**
     * Create a notification in Firebase (triggers Cloud Function)
     * @param medicine Medicine name
     * @param timestampMs Unix timestamp in milliseconds
     * @return true if notification created successfully
     */
    bool createNotification(const String& medicine, uint64_t timestampMs);
    
    /**
     * Check if sync is requested from Firebase
     * Reads /device/syncRequest flag
     * @return true if sync is requested
     */
    bool checkSyncRequest();
    
    /**
     * Clear the sync request flag in Firebase
     * Sets /device/syncRequest to false
     * @return true if cleared successfully
     */
    bool clearSyncRequest();
    
    /**
     * Update lastSync timestamp in Firebase
     * @param timestampMs Unix timestamp in milliseconds
     * @return true if updated successfully
     */
    bool updateLastSync(uint64_t timestampMs);
    
    /**
     * Get last error message
     * @return Error message string
     */
    String getLastError() const;
    
    /**
     * Get last error code
     * @return Error code
     */
    int getLastErrorCode() const;

private:
    const char* _databaseUrl;
    const char* _projectId;
    const char* _clientEmail;
    const char* _privateKey;
    
    // Using void pointers to avoid including FirebaseClient.h in header
    // This prevents multiple definition errors from the library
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

#endif // FIREBASE_MANAGER_H
