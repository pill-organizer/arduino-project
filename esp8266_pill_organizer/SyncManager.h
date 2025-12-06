/**
 * SyncManager.h - Firebase Synchronization Management
 * 
 * Handles periodic and on-demand synchronization with Firebase
 * for the Smart Pill Organizer
 */

#ifndef SYNC_MANAGER_H
#define SYNC_MANAGER_H

#include <Arduino.h>

// Forward declarations
class FirebaseManager;
class ScheduleManager;
class BuzzerController;
class SerialLCDSender;

class SyncManager {
public:
    /**
     * Constructor
     * @param firebaseManager Reference to FirebaseManager
     * @param scheduleManager Reference to ScheduleManager
     * @param buzzerController Reference to BuzzerController
     */
    SyncManager(FirebaseManager& firebaseManager, 
                ScheduleManager& scheduleManager,
                BuzzerController& buzzerController,
                SerialLCDSender& lcdSender);
    
    /**
     * Perform initial sync after Firebase is ready
     * @param currentTimestampMs Current UTC Unix timestamp (milliseconds since epoch)
     */
    void performInitialSync(uint64_t currentTimestampMs);
    
    /**
     * Check for sync requests and handle periodic sync
     * Should be called in loop() when WiFi is connected
     * @param currentTimestampMs Current UTC Unix timestamp (milliseconds since epoch)
     */
    void update(uint64_t currentTimestampMs);
    
    /**
     * Check if initial sync has been completed
     * @return true if initial sync is done
     */
    bool isInitialSyncDone() const;
    
    /**
     * Force a sync now (resets periodic timer)
     * @param currentTimestampMs Current UTC Unix timestamp (milliseconds since epoch)
     */
    void forceSync(uint64_t currentTimestampMs);
    
    /**
     * Get push notifications enabled status
     * @return true if push notifications are enabled
     */
    bool isPushNotificationsEnabled() const;
    
    /**
     * Check if temperature/humidity is within allowed range
     * @param temperature Current temperature
     * @param humidity Current humidity
     * @return true if within allowed range
     */
    bool isEnvironmentInRange(int temperature, int humidity) const;
    
    /**
     * Get environment thresholds (for display)
     */
    int getMinTemp() const { return _minTemp; }
    int getMaxTemp() const { return _maxTemp; }
    int getMinHumidity() const { return _minHumidity; }
    int getMaxHumidity() const { return _maxHumidity; }
    
    /**
     * Set periodic sync interval
     * @param intervalMs Interval in milliseconds (default 6 hours = 21600000ms)
     */
    void setPeriodicSyncIntervalMs(unsigned long intervalMs);
    
    /**
     * Set sync request check interval
     * @param intervalMs Interval in milliseconds (default 30 seconds = 30000ms)
     */
    void setSyncRequestCheckIntervalMs(unsigned long intervalMs);
    
    /**
     * Get time until next periodic sync
     * @return Milliseconds until next sync
     */
    unsigned long getTimeUntilNextSyncMs() const;
    
    /**
     * Re-send cached PIN hash to Arduino
     */
    void resendPinHash();

private:
    FirebaseManager& _firebaseManager;
    ScheduleManager& _scheduleManager;
    BuzzerController& _buzzerController;
    SerialLCDSender& _lcdSender;
    
    bool _initialSyncDone;
    bool _pushNotificationsEnabled;
    
    // Environment thresholds (from Firebase config)
    int _minTemp;
    int _maxTemp;
    int _minHumidity;
    int _maxHumidity;
    
    unsigned long _lastSyncTimeMs;           // millis() when last sync occurred
    unsigned long _lastSyncCheckTimeMs;      // millis() when last sync request check occurred
    unsigned long _periodicSyncIntervalMs;   // Interval between periodic syncs (ms)
    unsigned long _syncCheckIntervalMs;      // Interval between sync request checks (ms)
    
    String _cachedPinHash;                   // Cached PIN hash for re-sending
    
    void performSync(uint64_t currentTimestampMs, const char* syncType);
    void loadConfiguration();
    void loadSchedules();
    void loadPinHash();
};

#endif // SYNC_MANAGER_H
