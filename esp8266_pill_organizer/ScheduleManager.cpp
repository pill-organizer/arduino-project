/**
 * ScheduleManager.cpp - Pill Schedule Management Implementation
 * 
 * Handles pill reminder schedules and alarm triggering
 * for the Smart Pill Organizer
 */

#include "ScheduleManager.h"

// ============================================
// Constructor / Destructor
// ============================================
ScheduleManager::ScheduleManager(int maxSchedules)
    : _maxSchedules(maxSchedules)
    , _scheduleCount(0)
    , _alarmCallback(nullptr)
{
    _schedules = new Schedule[maxSchedules];
}

ScheduleManager::~ScheduleManager() {
    delete[] _schedules;
}

// ============================================
// Callback Registration
// ============================================
void ScheduleManager::setAlarmCallback(AlarmCallback callback) {
    _alarmCallback = callback;
}

// ============================================
// Schedule Loading
// ============================================
void ScheduleManager::loadSchedules(const Schedule* newSchedules, int count) {
    _scheduleCount = min(count, _maxSchedules);
    
    for (int i = 0; i < _scheduleCount; i++) {
        _schedules[i] = newSchedules[i];
        _schedules[i].triggered = false;  // Reset trigger flags
    }
}

Schedule* ScheduleManager::getSchedulesArray() {
    return _schedules;
}

void ScheduleManager::setScheduleCount(int count) {
    _scheduleCount = min(count, _maxSchedules);
}

// ============================================
// Schedule Checking
// ============================================
void ScheduleManager::checkSchedules(int currentHour, int currentMinute, int currentDayOfWeek) {
    for (int i = 0; i < _scheduleCount; i++) {
        // Skip disabled schedules
        if (!_schedules[i].enabled) {
            continue;
        }
        
        // Skip if schedule is not active on this day
        if (!isScheduleActiveOnDay(_schedules[i], currentDayOfWeek)) {
            continue;
        }
        
        // Check if current time matches schedule
        if (_schedules[i].hour == currentHour && _schedules[i].minute == currentMinute) {
            // Trigger only once per minute
            if (!_schedules[i].triggered) {
                // Call the callback if set
                if (_alarmCallback) {
                    _alarmCallback(_schedules[i]);
                }
                
                // Mark as triggered to prevent repeat
                _schedules[i].triggered = true;
            }
        } else {
            // Reset trigger flag when minute changes
            _schedules[i].triggered = false;
        }
    }
}

bool ScheduleManager::isScheduleActiveOnDay(const Schedule& schedule, int dayOfWeek) const {
    // Days string format: "1,2,3,4,5,6,7" where 1=Monday, 7=Sunday
    // If days is empty, assume every day
    if (schedule.days.length() == 0) {
        return true;
    }
    
    // Convert day number to character and search in days string
    char dayChar = '0' + dayOfWeek;
    return schedule.days.indexOf(dayChar) >= 0;
}

// ============================================
// Getters
// ============================================
int ScheduleManager::getScheduleCount() const {
    return _scheduleCount;
}

int ScheduleManager::getMaxSchedules() const {
    return _maxSchedules;
}

const Schedule* ScheduleManager::getSchedule(int index) const {
    if (index >= 0 && index < _scheduleCount) {
        return &_schedules[index];
    }
    return nullptr;
}

const Schedule* ScheduleManager::getNextSchedule(int currentHour, int currentMinute, int currentDayOfWeek) const {
    const Schedule* nextSchedule = nullptr;
    int currentTimeMinutes = currentHour * 60 + currentMinute;
    int minDiff = 24 * 60 + 1;  // More than a full day
    
    for (int i = 0; i < _scheduleCount; i++) {
        if (!_schedules[i].enabled) continue;
        
        // Only show schedules active today
        if (!isScheduleActiveOnDay(_schedules[i], currentDayOfWeek)) continue;
        
        int scheduleTimeMinutes = _schedules[i].hour * 60 + _schedules[i].minute;
        int diff;
        
        // Calculate time difference (only future times today)
        if (scheduleTimeMinutes > currentTimeMinutes) {
            diff = scheduleTimeMinutes - currentTimeMinutes;
        } else if (scheduleTimeMinutes == currentTimeMinutes) {
            // Same time - if not triggered yet, it's next; otherwise skip
            if (!_schedules[i].triggered) {
                diff = 0;
            } else {
                continue;  // Already triggered, skip
            }
        } else {
            // Schedule is earlier today, skip (already passed)
            continue;
        }
        
        if (diff < minDiff) {
            minDiff = diff;
            nextSchedule = &_schedules[i];
        }
    }
    
    return nextSchedule;
}

// ============================================
// Utilities
// ============================================
void ScheduleManager::clearSchedules() {
    _scheduleCount = 0;
}

void ScheduleManager::resetTriggeredFlags() {
    for (int i = 0; i < _scheduleCount; i++) {
        _schedules[i].triggered = false;
    }
}

void ScheduleManager::printSchedules() const {
    Serial.printf("[SCHED] %d loaded\n", _scheduleCount);
}
