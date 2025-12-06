/**
 * PasswordManager.h
 * 
 * Manages password storage and validation
 * Handles multiple valid passwords and input accumulation
 */

#ifndef PASSWORDMANAGER_H
#define PASSWORDMANAGER_H

#include <Arduino.h>

// SHA256 produces 64 hex characters
#define HASH_LENGTH 64

class PasswordManager {
private:
    char _pinHash[HASH_LENGTH + 1];  // SHA256 hash from Firebase
    bool _hashSet;                    // Whether hash has been received
    String currentInput;              // Current input buffer
    
    // Simple SHA256 implementation for Arduino
    void sha256(const char* input, char* output);
    
public:
    PasswordManager();
    
    /**
     * Set the PIN hash from Firebase (received via serial)
     * @param hash 64-character SHA256 hash
     */
    void setPinHash(const char* hash);
    
    /**
     * Check if hash has been set
     */
    bool hasHash() const;
    
    /**
     * Append a character to the current input
     */
    void appendInput(char c);
    
    /**
     * Get the current input string
     */
    String getCurrentInput();
    
    /**
     * Validate the current input against stored hash
     * Computes SHA256 of input and compares with stored hash
     * @return true if hash matches
     */
    bool validateCurrentInput();
    
    /**
     * Clear the current input buffer
     */
    void clearInput();
    
    /**
     * Get the number of characters in current input
     */
    uint8_t getInputLength();
};

#endif
