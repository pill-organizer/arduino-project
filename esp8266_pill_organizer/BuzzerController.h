// buzzer controller - alarm and button handling

#ifndef BUZZER_CONTROLLER_H
#define BUZZER_CONTROLLER_H

#include <Arduino.h>

class BuzzerController {
public:
    BuzzerController(uint8_t buzzerPin, uint8_t buttonPin);
    void begin();
    void startAlarm(unsigned long durationMs = 0);
    void stopAlarm();
    bool update();
    bool isActive() const;
    bool isButtonPressed() const;
    void setEnabled(bool enabled);
    bool isEnabled() const;
    void setDefaultDuration(unsigned long durationMs);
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

#endif
