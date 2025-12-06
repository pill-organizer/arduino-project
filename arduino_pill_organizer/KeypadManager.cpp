/**
 * KeypadManager.cpp
 * 
 * Implementation of KeypadManager class
 */

#include "KeypadManager.h"

KeypadManager::KeypadManager(char keys[][4], byte* rowPins, byte* colPins, byte rows, byte cols)
    : rowCount(rows), colCount(cols) {
    keypad = new Keypad(makeKeymap(keys), rowPins, colPins, rows, cols);
}

char KeypadManager::getKey() {
    return keypad->getKey();
}

bool KeypadManager::isKeyPressed() {
    return keypad->getKey() != NO_KEY;
}
