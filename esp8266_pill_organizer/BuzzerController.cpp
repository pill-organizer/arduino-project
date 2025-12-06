/**
 * BuzzerController.cpp - Buzzer Alarm Management Implementation
 * 
 * Handles buzzer control and alarm timing
 * for the Smart Pill Organizer
 */

#include "BuzzerController.h"

// ============================================
// Constructor
// ============================================
BuzzerController::BuzzerController(uint8_t buzzerPin, uint8_t buttonPin)
    : _buzzerPin(buzzerPin)
    , _buttonPin(buttonPin)
    , _enabled(true)
    , _active(false)
    , _startTime(0)
    , _duration(0)
    , _defaultDuration(5000)  // Default 5 seconds
    , _lastButtonPress(0)
{
}

// ============================================
// Initialization
// ============================================
void BuzzerController::begin() {
    pinMode(_buzzerPin, OUTPUT);
    digitalWrite(_buzzerPin, LOW);
    pinMode(_buttonPin, INPUT_PULLUP);
}

// ============================================
// Alarm Control
// ============================================
void BuzzerController::startAlarm(unsigned long durationMs) {
    if (!_enabled) return;
    
    _active = true;
    _startTime = millis();
    _duration = (durationMs > 0) ? durationMs : _defaultDuration;
    digitalWrite(_buzzerPin, HIGH);
}

void BuzzerController::stopAlarm() {
    digitalWrite(_buzzerPin, LOW);
    _active = false;
    _startTime = 0;
    _duration = 0;
}

// ============================================
// Update (call in loop)
// ============================================
bool BuzzerController::update() {
    if (!_active) {
        return false;
    }
    
    bool stopped = false;
    
    if (millis() - _startTime >= _duration) {
        stopAlarm();
        stopped = true;
    }
    else if (isButtonPressed()) {
        unsigned long now = millis();
        if (now - _lastButtonPress >= DEFAULT_DEBOUNCE_MS) {
            Serial.println(F("[BTN] Dismiss"));
            stopAlarm();
            _lastButtonPress = now;
            stopped = true;
        }
    }
    
    return stopped;
}

// ============================================
// Status
// ============================================
bool BuzzerController::isActive() const {
    return _active;
}

bool BuzzerController::isButtonPressed() const {
    return digitalRead(_buttonPin) == LOW;
}

bool BuzzerController::isEnabled() const {
    return _enabled;
}

// ============================================
// Configuration
// ============================================
void BuzzerController::setEnabled(bool enabled) {
    _enabled = enabled;
    if (!enabled && _active) stopAlarm();
}

void BuzzerController::setDefaultDuration(unsigned long durationMs) {
    _defaultDuration = durationMs;
}

unsigned long BuzzerController::getRemainingTime() const {
    if (!_active) {
        return 0;
    }
    
    unsigned long elapsed = millis() - _startTime;
    if (elapsed >= _duration) {
        return 0;
    }
    
    return _duration - elapsed;
}
