// password manager - sha256 hash validation

#ifndef PASSWORDMANAGER_H
#define PASSWORDMANAGER_H

#include <Arduino.h>

#define HASH_LENGTH 64

class PasswordManager {
private:
    char _pinHash[HASH_LENGTH + 1];
    bool _hashSet;
    String currentInput;
    
    void sha256(const char* input, char* output);
    
public:
    PasswordManager();
    void setPinHash(const char* hash);
    bool hasHash() const;
    void appendInput(char c);
    String getCurrentInput();
    bool validateCurrentInput();
    void clearInput();
    uint8_t getInputLength();
};

#endif
