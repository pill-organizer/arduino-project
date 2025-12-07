// schedule manager implementation

#include "ScheduleManager.h"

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

void ScheduleManager::setAlarmCallback(AlarmCallback callback) {
    _alarmCallback = callback;
}

void ScheduleManager::loadSchedules(const Schedule* newSchedules, int count) {
    _scheduleCount = min(count, _maxSchedules);
    
    for (int i = 0; i < _scheduleCount; i++) {
        _schedules[i] = newSchedules[i];
        _schedules[i].triggered = false;
    }
}

Schedule* ScheduleManager::getSchedulesArray() {
    return _schedules;
}

void ScheduleManager::setScheduleCount(int count) {
    _scheduleCount = min(count, _maxSchedules);
}

void ScheduleManager::checkSchedules(int currentHour, int currentMinute, int currentDayOfWeek) {
    for (int i = 0; i < _scheduleCount; i++) {
        if (!_schedules[i].enabled) {
            continue;
        }
        
        if (!isScheduleActiveOnDay(_schedules[i], currentDayOfWeek)) {
            continue;
        }
        
        if (_schedules[i].hour == currentHour && _schedules[i].minute == currentMinute) {
            if (!_schedules[i].triggered) {
                if (_alarmCallback) {
                    _alarmCallback(_schedules[i]);
                }
                
                _schedules[i].triggered = true;
            }
        } else {
            _schedules[i].triggered = false;
        }
    }
}

bool ScheduleManager::isScheduleActiveOnDay(const Schedule& schedule, int dayOfWeek) const {
    // days: 1=monday, 7=sunday; empty = every day
    if (schedule.days.length() == 0) {
        return true;
    }
    
    char dayChar = '0' + dayOfWeek;
    return schedule.days.indexOf(dayChar) >= 0;
}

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
    int minDiff = 24 * 60 + 1;
    
    for (int i = 0; i < _scheduleCount; i++) {
        if (!_schedules[i].enabled) continue;
        
        if (!isScheduleActiveOnDay(_schedules[i], currentDayOfWeek)) continue;
        
        int scheduleTimeMinutes = _schedules[i].hour * 60 + _schedules[i].minute;
        int diff;
        
        if (scheduleTimeMinutes > currentTimeMinutes) {
            diff = scheduleTimeMinutes - currentTimeMinutes;
        } else if (scheduleTimeMinutes == currentTimeMinutes) {
            if (!_schedules[i].triggered) {
                diff = 0;
            } else {
                continue;
            }
        } else {
            continue;
        }
        
        if (diff < minDiff) {
            minDiff = diff;
            nextSchedule = &_schedules[i];
        }
    }
    
    return nextSchedule;
}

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
