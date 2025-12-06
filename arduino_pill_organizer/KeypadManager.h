/**
 * KeypadManager.h
 * 
 * Manages 4x4 matrix keypad input
 * Handles key detection and input buffering
 */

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
    /**
     * Constructor
     * @param keys 2D array of key characters
     * @param rowPins Array of row pins
     * @param colPins Array of column pins
     * @param rows Number of rows
     * @param cols Number of columns
     */
    KeypadManager(char keys[][4], byte* rowPins, byte* colPins, byte rows, byte cols);
    
    /**
     * Get the currently pressed key
     * @return The pressed key character, or NO_KEY if no key is pressed
     */
    char getKey();
    
    /**
     * Check if a key is currently pressed
     * @return true if any key is pressed, false otherwise
     */
    bool isKeyPressed();
};

#endif
