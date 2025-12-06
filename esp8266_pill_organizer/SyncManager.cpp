/**
 * SyncManager.cpp - Firebase Synchronization Management Implementation
 * 
 * Handles periodic and on-demand synchronization with Firebase
 * for the Smart Pill Organizer
 */

#include "SyncManager.h"
#include "FirebaseManager.h"
#include "ScheduleManager.h"
#include "BuzzerController.h"
#include "SerialLCDSender.h"

// ============================================
// Constructor
// ============================================
SyncManager::SyncManager(FirebaseManager& firebaseManager,
                         ScheduleManager& scheduleManager,
                         BuzzerController& buzzerController,
                         SerialLCDSender& lcdSender)
    : _firebaseManager(firebaseManager)
    , _scheduleManager(scheduleManager)
    , _buzzerController(buzzerController)
    , _lcdSender(lcdSender)
    , _initialSyncDone(false)
    , _pushNotificationsEnabled(true)
    , _minTemp(15)
    , _maxTemp(30)
    , _minHumidity(30)
    , _maxHumidity(70)
    , _lastSyncTimeMs(0)
    , _lastSyncCheckTimeMs(0)
    , _periodicSyncIntervalMs(21600000)  // 6 hours default
    , _syncCheckIntervalMs(30000)         // 30 seconds default
{
}

// ============================================
// Initial Sync
// ============================================
void SyncManager::performInitialSync(uint64_t currentTimestampMs) {
    // Load configuration, schedules, and PIN hash
    loadConfiguration();
    loadSchedules();
    loadPinHash();
    
    // Clear any pending sync request
    _firebaseManager.clearSyncRequest();
    
    // Update lastSync timestamp
    _firebaseManager.updateLastSync(currentTimestampMs);
    
    // Mark sync as complete
    _initialSyncDone = true;
    _lastSyncTimeMs = millis();
    _lastSyncCheckTimeMs = millis();
}

// ============================================
// Update (call in loop)
// ============================================
void SyncManager::update(uint64_t currentTimestampMs) {
    if (!_initialSyncDone) {
        return;
    }
    
    unsigned long nowMs = millis();
    
    // Check for on-demand sync request
    if (nowMs - _lastSyncCheckTimeMs >= _syncCheckIntervalMs) {
        _lastSyncCheckTimeMs = nowMs;
        
        if (_firebaseManager.checkSyncRequest()) {
            performSync(currentTimestampMs, "ON-DEMAND");
            _firebaseManager.clearSyncRequest();
        }
    }
    
    // Check for periodic sync
    if (nowMs - _lastSyncTimeMs >= _periodicSyncIntervalMs) {
        performSync(currentTimestampMs, "PERIODIC SYNC (6 HOURS)");
    }
}

// ============================================
// Force Sync
// ============================================
void SyncManager::forceSync(uint64_t currentTimestampMs) {
    performSync(currentTimestampMs, "FORCED SYNC");
}

// ============================================
// Status Getters
// ============================================
bool SyncManager::isInitialSyncDone() const {
    return _initialSyncDone;
}

bool SyncManager::isPushNotificationsEnabled() const {
    return _pushNotificationsEnabled;
}

unsigned long SyncManager::getTimeUntilNextSyncMs() const {
    if (!_initialSyncDone) {
        return 0;
    }
    
    unsigned long elapsedMs = millis() - _lastSyncTimeMs;
    if (elapsedMs >= _periodicSyncIntervalMs) {
        return 0;
    }
    return _periodicSyncIntervalMs - elapsedMs;
}

// ============================================
// Environment Range Check
// ============================================
bool SyncManager::isEnvironmentInRange(int temperature, int humidity) const {
    return (temperature >= _minTemp && temperature <= _maxTemp &&
            humidity >= _minHumidity && humidity <= _maxHumidity);
}

// ============================================
// Configuration
// ============================================
void SyncManager::setPeriodicSyncIntervalMs(unsigned long intervalMs) {
    _periodicSyncIntervalMs = intervalMs;
}

void SyncManager::setSyncRequestCheckIntervalMs(unsigned long intervalMs) {
    _syncCheckIntervalMs = intervalMs;
}

// ============================================
// Private: Perform Sync
// ============================================
void SyncManager::performSync(uint64_t currentTimestampMs, const char* syncType) {
    // Reload configuration, schedules, and PIN hash
    loadConfiguration();
    loadSchedules();
    loadPinHash();
    
    // Update lastSync timestamp
    _firebaseManager.updateLastSync(currentTimestampMs);
    
    // Reset sync timer
    _lastSyncTimeMs = millis();
}

// ============================================
// Private: Load Configuration
// ============================================
void SyncManager::loadConfiguration() {
    bool buzzerEnabled = true;
    
    if (_firebaseManager.loadConfig(buzzerEnabled, _pushNotificationsEnabled,
                                     _minTemp, _maxTemp, _minHumidity, _maxHumidity)) {
        _buzzerController.setEnabled(buzzerEnabled);
    }
}

// ============================================
// Private: Load Schedules
// ============================================
void SyncManager::loadSchedules() {
    int maxSchedules = _scheduleManager.getMaxSchedules();
    int count = _firebaseManager.loadSchedules(_scheduleManager.getSchedulesArray(), maxSchedules);
    _scheduleManager.setScheduleCount(count);
}

// ============================================
// Private: Load PIN Hash
// ============================================
void SyncManager::loadPinHash() {
    String pinHash;
    if (_firebaseManager.loadPinHash(pinHash)) {
        _cachedPinHash = pinHash;
        _lcdSender.sendPinHash(pinHash.c_str());
    }
}

// ============================================
// Re-send cached PIN hash
// ============================================
void SyncManager::resendPinHash() {
    if (_cachedPinHash.length() == 64) {
        _lcdSender.sendPinHash(_cachedPinHash.c_str());
    }
}
