/**
 * WiFiManager.cpp - WiFi Connection Management Implementation
 * 
 * Handles WiFi connection, reconnection, and status monitoring
 * for the Smart Pill Organizer
 */

#include "WiFiManager.h"

// ============================================
// Constructor
// ============================================
WiFiManager::WiFiManager(const char* ssid, const char* password)
    : _ssid(ssid)
    , _password(password)
    , _lastReconnectAttempt(0)
    , _reconnectInterval(30000)      // Default: 30 seconds between attempts
    , _reconnectAttempts(0)
    , _maxReconnectAttempts(0)       // Default: unlimited
    , _wasConnected(false)
{
}

// ============================================
// Initial Connection
// ============================================
bool WiFiManager::connect(int timeoutSeconds) {
    Serial.print(F("WiFi: "));
    Serial.println(_ssid);
    
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);
    WiFi.persistent(true);
    WiFi.begin(_ssid, _password);
    
    // Wait for connection with timeout
    int attempts = 0;
    int maxAttempts = timeoutSeconds * 2;  // 500ms per attempt
    
    while (WiFi.status() != WL_CONNECTED && attempts < maxAttempts) {
        delay(500);
        attempts++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        _wasConnected = true;
        _reconnectAttempts = 0;
        Serial.print(F("WiFi OK: "));
        Serial.println(WiFi.localIP());
        return true;
    } else {
        Serial.println(F("WiFi FAIL"));
        return false;
    }
}

// ============================================
// Maintain Connection (Reconnection Logic)
// ============================================
bool WiFiManager::maintainConnection() {
    if (WiFi.status() == WL_CONNECTED) {
        if (!_wasConnected) {
            Serial.println(F("WiFi back"));
            _wasConnected = true;
            _reconnectAttempts = 0;
        }
        return true;
    }
    
    if (_wasConnected) {
        Serial.println(F("WiFi lost"));
        _wasConnected = false;
    }
    
    // Check if enough time has passed since last attempt
    unsigned long currentTime = millis();
    if (currentTime - _lastReconnectAttempt < _reconnectInterval) {
        return false;
    }
    
    // Check if max attempts reached
    if (_maxReconnectAttempts > 0 && _reconnectAttempts >= _maxReconnectAttempts) {
        if (currentTime - _lastReconnectAttempt >= _reconnectInterval) {
            _lastReconnectAttempt = currentTime;
        }
        return false;
    }
    
    // Attempt reconnection
    _lastReconnectAttempt = currentTime;
    _reconnectAttempts++;
    
    WiFi.disconnect();
    delay(100);
    WiFi.begin(_ssid, _password);
    
    // Wait briefly for connection
    int waitAttempts = 0;
    while (WiFi.status() != WL_CONNECTED && waitAttempts < 20) {
        delay(500);
        waitAttempts++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println(F("WiFi back"));
        _wasConnected = true;
        _reconnectAttempts = 0;
        return true;
    }
    return false;
}

// ============================================
// Connection Status
// ============================================
bool WiFiManager::isConnected() const {
    return WiFi.status() == WL_CONNECTED;
}

String WiFiManager::getIPAddress() const {
    if (isConnected()) {
        return WiFi.localIP().toString();
    }
    return "Not connected";
}

int WiFiManager::getSignalStrength() const {
    if (isConnected()) {
        return WiFi.RSSI();
    }
    return 0;
}

String WiFiManager::getStatusString() const {
    switch (WiFi.status()) {
        case WL_CONNECTED:
            return "Connected";
        case WL_NO_SSID_AVAIL:
            return "SSID not available";
        case WL_CONNECT_FAILED:
            return "Connection failed";
        case WL_IDLE_STATUS:
            return "Idle";
        case WL_DISCONNECTED:
            return "Disconnected";
        case WL_CONNECTION_LOST:
            return "Connection lost";
        default:
            return "Unknown";
    }
}

unsigned int WiFiManager::getReconnectAttempts() const {
    return _reconnectAttempts;
}

// ============================================
// Configuration
// ============================================
void WiFiManager::setReconnectInterval(unsigned long intervalMs) {
    _reconnectInterval = intervalMs;
}

void WiFiManager::setMaxReconnectAttempts(unsigned int maxAttempts) {
    _maxReconnectAttempts = maxAttempts;
}

// ============================================
// Private Helper Functions
// ============================================
void WiFiManager::printStatus() const {
    Serial.printf("[WIFI]   Status: %s\n", getStatusString().c_str());
}

void WiFiManager::printConnectionInfo() const {
    Serial.print(F("[WIFI] IP: "));
    Serial.println(WiFi.localIP());
}
