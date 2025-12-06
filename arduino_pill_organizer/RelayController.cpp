/**
 * RelayController.cpp
 * 
 * Implementation of RelayController class
 */

#include "RelayController.h"

RelayController::RelayController(uint8_t pin)
    : relayPin(pin), unlockStartTime(0), unlockDuration(0), isUnlocked(false) {
}

void RelayController::begin() {
    pinMode(relayPin, OUTPUT);
    lock();  // Start in locked state
}

void RelayController::setUnlockDuration(unsigned long durationMs) {
    unlockDuration = durationMs;
}

void RelayController::unlock() {
    digitalWrite(relayPin, HIGH);
    isUnlocked = true;
    unlockStartTime = millis();
}

void RelayController::lock() {
    digitalWrite(relayPin, LOW);
    isUnlocked = false;
}

void RelayController::update() {
    // Auto-lock if unlock duration has elapsed
    if (isUnlocked && (millis() - unlockStartTime >= unlockDuration)) {
        lock();
    }
}

bool RelayController::isCurrentlyUnlocked() {
    return isUnlocked;
}
