/**
 * PasswordManager.cpp
 * 
 * Implementation of PasswordManager class with SHA256 hash validation
 */

#include "PasswordManager.h"
#include "config.h"

// SHA256 constants
static const uint32_t K[] PROGMEM = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5,
    0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
    0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
    0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7,
    0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
    0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3,
    0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5,
    0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
    0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

#define ROTR(x, n) (((x) >> (n)) | ((x) << (32 - (n))))
#define CH(x, y, z) (((x) & (y)) ^ (~(x) & (z)))
#define MAJ(x, y, z) (((x) & (y)) ^ ((x) & (z)) ^ ((y) & (z)))
#define EP0(x) (ROTR(x, 2) ^ ROTR(x, 13) ^ ROTR(x, 22))
#define EP1(x) (ROTR(x, 6) ^ ROTR(x, 11) ^ ROTR(x, 25))
#define SIG0(x) (ROTR(x, 7) ^ ROTR(x, 18) ^ ((x) >> 3))
#define SIG1(x) (ROTR(x, 17) ^ ROTR(x, 19) ^ ((x) >> 10))

PasswordManager::PasswordManager()
    : _hashSet(false), currentInput("") {
    memset(_pinHash, 0, sizeof(_pinHash));
}

void PasswordManager::setPinHash(const char* hash) {
    if (hash && strlen(hash) == HASH_LENGTH) {
        strncpy(_pinHash, hash, HASH_LENGTH);
        _pinHash[HASH_LENGTH] = '\0';
        _hashSet = true;
    }
}

bool PasswordManager::hasHash() const {
    return _hashSet;
}

void PasswordManager::appendInput(char c) {
    if (currentInput.length() < MAX_PASSWORD_LENGTH) {
        currentInput += c;
    }
}

String PasswordManager::getCurrentInput() {
    return currentInput;
}

void PasswordManager::sha256(const char* input, char* output) {
    uint32_t h[8] = {
        0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
        0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19
    };
    
    size_t len = strlen(input);
    size_t bitLen = len * 8;
    
    // Calculate padded length (multiple of 64 bytes)
    size_t paddedLen = ((len + 8) / 64 + 1) * 64;
    uint8_t* msg = (uint8_t*)malloc(paddedLen);
    if (!msg) {
        output[0] = '\0';
        return;
    }
    
    memset(msg, 0, paddedLen);
    memcpy(msg, input, len);
    msg[len] = 0x80;  // Append bit '1'
    
    // Append length in bits (big-endian)
    for (int i = 0; i < 8; i++) {
        msg[paddedLen - 1 - i] = (bitLen >> (i * 8)) & 0xff;
    }
    
    // Process each 64-byte chunk
    for (size_t chunk = 0; chunk < paddedLen; chunk += 64) {
        uint32_t w[64];
        
        // Break chunk into 16 32-bit big-endian words
        for (int i = 0; i < 16; i++) {
            w[i] = ((uint32_t)msg[chunk + i*4] << 24) |
                   ((uint32_t)msg[chunk + i*4 + 1] << 16) |
                   ((uint32_t)msg[chunk + i*4 + 2] << 8) |
                   ((uint32_t)msg[chunk + i*4 + 3]);
        }
        
        // Extend to 64 words
        for (int i = 16; i < 64; i++) {
            w[i] = SIG1(w[i-2]) + w[i-7] + SIG0(w[i-15]) + w[i-16];
        }
        
        // Initialize working variables
        uint32_t a = h[0], b = h[1], c = h[2], d = h[3];
        uint32_t e = h[4], f = h[5], g = h[6], hh = h[7];
        
        // Compression
        for (int i = 0; i < 64; i++) {
            uint32_t k = pgm_read_dword(&K[i]);
            uint32_t t1 = hh + EP1(e) + CH(e, f, g) + k + w[i];
            uint32_t t2 = EP0(a) + MAJ(a, b, c);
            hh = g; g = f; f = e; e = d + t1;
            d = c; c = b; b = a; a = t1 + t2;
        }
        
        h[0] += a; h[1] += b; h[2] += c; h[3] += d;
        h[4] += e; h[5] += f; h[6] += g; h[7] += hh;
    }
    
    free(msg);
    
    // Convert to hex string
    for (int i = 0; i < 8; i++) {
        sprintf(output + i*8, "%08lx", (unsigned long)h[i]);
    }
    output[64] = '\0';
}

bool PasswordManager::validateCurrentInput() {
    if (!_hashSet) {
        return false;
    }
    
    if (currentInput.length() == 0) {
        return false;
    }
    
    // Compute SHA256 of input
    char inputHash[65];
    sha256(currentInput.c_str(), inputHash);
    
    // Compare with stored hash (case-insensitive)
    bool match = (strcasecmp(inputHash, _pinHash) == 0);
    Serial.println(match ? F("PIN OK") : F("PIN err"));
    
    return match;
}

void PasswordManager::clearInput() {
    currentInput = "";
}

uint8_t PasswordManager::getInputLength() {
    return currentInput.length();
}
