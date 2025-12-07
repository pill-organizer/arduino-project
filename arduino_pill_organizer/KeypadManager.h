// keypad manager - 4x4 matrix input

#ifndef KEYPADMANAGER_H
#define KEYPADMANAGER_H

#include <Arduino.h>
#include <Keypad.h>

class KeypadManager {
private:
    Keypad* keypad;
    const byte rowCount;
    const byte colCount;
    
public:
    KeypadManager(char keys[][4], byte* rowPins, byte* colPins, byte rows, byte cols);
    char getKey();
    bool isKeyPressed();
};

#endif
