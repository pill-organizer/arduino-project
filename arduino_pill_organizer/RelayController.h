/**
 * RelayController.h
 * 
 * Manages relay module for door lock control
 * Handles locking/unlocking with automatic timeout
 */

#ifndef RELAYCONTROLLER_H
#define RELAYCONTROLLER_H

#include <Arduino.h>

class RelayController {
private:
    const uint8_t relayPin;
    unsigned long unlockStartTime;
    unsigned long unlockDuration;
    bool isUnlocked;
    
public:
    /**
     * Constructor
     * @param pin The Arduino pin connected to relay IN pin
     */
    RelayController(uint8_t pin);
    
    /**
     * Initialize the relay controller
     */
    void begin();
    
    /**
     * Set the unlock duration
     * @param durationMs Duration in milliseconds
     */
    void setUnlockDuration(unsigned long durationMs);
    
    /**
     * Unlock the door for the configured duration
     */
    void unlock();
    
    /**
     * Immediately lock the door
     */
    void lock();
    
    /**
     * Update the relay state (handles automatic timeout)
     * Must be called regularly in the main loop
     */
    void update();
    
    /**
     * Check if the door is currently unlocked
     * @return true if unlocked, false if locked
     */
    bool isCurrentlyUnlocked();
};

#endif
