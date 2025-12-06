/**
 * BuzzerController.h - Buzzer Alarm Management
 * 
 * Handles buzzer control and alarm timing
 * for the Smart Pill Organizer
 */

#ifndef BUZZER_CONTROLLER_H
#define BUZZER_CONTROLLER_H

#include <Arduino.h>

class BuzzerController {
public:
    /**
     * Constructor
     * @param buzzerPin GPIO pin connected to buzzer
     * @param buttonPin GPIO pin connected to dismiss button
     */
    BuzzerController(uint8_t buzzerPin, uint8_t buttonPin);
    
    /**
     * Initialize buzzer and button pins
     */
    void begin();
    
    /**
     * Start the buzzer alarm
     * @param durationMs How long the buzzer should sound (default from config)
     */
    void startAlarm(unsigned long durationMs = 0);
    
    /**
     * Stop the buzzer alarm
     */
    void stopAlarm();
    
    /**
     * Update buzzer state - call this in loop()
     * Handles auto-timeout and button press detection
     * @return true if alarm was stopped (either by timeout or button)
     */
    bool update();
    
    /**
     * Check if buzzer is currently active
     * @return true if alarm is sounding
     */
    bool isActive() const;
    
    /**
     * Check if dismiss button is pressed
     * @return true if button is pressed (LOW)
     */
    bool isButtonPressed() const;
    
    /**
     * Enable or disable buzzer functionality
     * @param enabled true to enable, false to disable
     */
    void setEnabled(bool enabled);
    
    /**
     * Check if buzzer is enabled
     * @return true if buzzer functionality is enabled
     */
    bool isEnabled() const;
    
    /**
     * Set default alarm duration
     * @param durationMs Duration in milliseconds
     */
    void setDefaultDuration(unsigned long durationMs);
    
    /**
     * Get remaining alarm time
     * @return Remaining time in milliseconds, 0 if not active
     */
    unsigned long getRemainingTime() const;

private:
    uint8_t _buzzerPin;
    uint8_t _buttonPin;
    bool _enabled;
    bool _active;
    unsigned long _startTime;
    unsigned long _duration;
    unsigned long _defaultDuration;
    
    static const unsigned long DEFAULT_DEBOUNCE_MS = 200;
    unsigned long _lastButtonPress;
};

#endif // BUZZER_CONTROLLER_H
