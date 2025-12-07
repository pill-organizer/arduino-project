// relay controller - door lock with auto-timeout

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
    RelayController(uint8_t pin);
    void begin();
    void setUnlockDuration(unsigned long durationMs);
    void unlock();
    void lock();
    void update();
    bool isCurrentlyUnlocked();
};

#endif
