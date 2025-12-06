/**
 * ScheduleManager.h - Pill Schedule Management
 * 
 * Handles pill reminder schedules and alarm triggering
 * for the Smart Pill Organizer
 */

#ifndef SCHEDULE_MANAGER_H
#define SCHEDULE_MANAGER_H

#include <Arduino.h>

// Schedule data structure
struct Schedule {
    String id;          // Firebase key
    int hour;           // Hour (0-23)
    int minute;         // Minute (0-59)
    String medicine;    // Medicine/pill name
    String days;        // Days of week "1,2,3,4,5,6,7" (1=Mon, 7=Sun)
    bool enabled;       // Is this schedule active?
    bool triggered;     // Has this been triggered this minute?
};

// Callback type for alarm triggers
typedef void (*AlarmCallback)(const Schedule& schedule);

class ScheduleManager {
public:
    /**
     * Constructor
     * @param maxSchedules Maximum number of schedules to support
     */
    ScheduleManager(int maxSchedules = 10);
    
    /**
     * Destructor
     */
    ~ScheduleManager();
    
    /**
     * Set the alarm callback function
     * @param callback Function to call when an alarm triggers
     */
    void setAlarmCallback(AlarmCallback callback);
    
    /**
     * Load schedules from an array
     * @param newSchedules Array of schedules
     * @param count Number of schedules
     */
    void loadSchedules(const Schedule* newSchedules, int count);
    
    /**
     * Get the internal schedules array for loading from Firebase
     * @return Pointer to schedules array
     */
    Schedule* getSchedulesArray();
    
    /**
     * Set the number of loaded schedules
     * @param count Number of schedules
     */
    void setScheduleCount(int count);
    
    /**
     * Check schedules against current time and day
     * @param currentHour Current hour (0-23)
     * @param currentMinute Current minute (0-59)
     * @param currentDayOfWeek Day of week (1=Monday, 7=Sunday)
     */
    void checkSchedules(int currentHour, int currentMinute, int currentDayOfWeek);
    
    /**
     * Check if a schedule is active on a given day
     * @param schedule The schedule to check
     * @param dayOfWeek Day of week (1=Monday, 7=Sunday)
     * @return true if schedule is active on this day
     */
    bool isScheduleActiveOnDay(const Schedule& schedule, int dayOfWeek) const;
    
    /**
     * Get number of loaded schedules
     * @return Schedule count
     */
    int getScheduleCount() const;
    
    /**
     * Get maximum number of schedules
     * @return Maximum schedule count
     */
    int getMaxSchedules() const;
    
    /**
     * Get a specific schedule
     * @param index Schedule index
     * @return Pointer to schedule, or nullptr if invalid index
     */
    const Schedule* getSchedule(int index) const;
    
    /**
     * Get the next upcoming schedule (today only)
     * @param currentHour Current hour (0-23)
     * @param currentMinute Current minute (0-59)
     * @param currentDayOfWeek Day of week (1=Monday, 7=Sunday)
     * @return Pointer to next schedule, or nullptr if none today
     */
    const Schedule* getNextSchedule(int currentHour, int currentMinute, int currentDayOfWeek) const;
    
    /**
     * Clear all schedules
     */
    void clearSchedules();
    
    /**
     * Reset all triggered flags (call at start of new day)
     */
    void resetTriggeredFlags();
    
    /**
     * Print all schedules to Serial
     */
    void printSchedules() const;

private:
    Schedule* _schedules;
    int _maxSchedules;
    int _scheduleCount;
    AlarmCallback _alarmCallback;
};

#endif // SCHEDULE_MANAGER_H
