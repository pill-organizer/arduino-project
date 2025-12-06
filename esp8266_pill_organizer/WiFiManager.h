/**
 * WiFiManager.h - WiFi Connection Management
 * 
 * Handles WiFi connection, reconnection, and status monitoring
 * for the Smart Pill Organizer
 */

#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>
#include <ESP8266WiFi.h>

class WiFiManager {
public:
    /**
     * Constructor
     * @param ssid WiFi network name
     * @param password WiFi password
     */
    WiFiManager(const char* ssid, const char* password);
    
    /**
     * Initialize and connect to WiFi
     * @param timeoutSeconds Maximum time to wait for connection
     * @return true if connected successfully
     */
    bool connect(int timeoutSeconds = 30);
    
    /**
     * Check connection and reconnect if necessary
     * Should be called regularly in the main loop
     * @return true if connected (or reconnected successfully)
     */
    bool maintainConnection();
    
    /**
     * Check if WiFi is currently connected
     * @return true if connected
     */
    bool isConnected() const;
    
    /**
     * Get current IP address
     * @return IP address as string
     */
    String getIPAddress() const;
    
    /**
     * Get WiFi signal strength
     * @return RSSI value in dBm
     */
    int getSignalStrength() const;
    
    /**
     * Get connection status string
     * @return Human-readable status
     */
    String getStatusString() const;
    
    /**
     * Get number of reconnection attempts since last successful connection
     * @return Reconnection attempt count
     */
    unsigned int getReconnectAttempts() const;
    
    /**
     * Set the reconnection interval
     * @param intervalMs Milliseconds between reconnection attempts
     */
    void setReconnectInterval(unsigned long intervalMs);
    
    /**
     * Set maximum reconnection attempts before giving up temporarily
     * @param maxAttempts Maximum attempts (0 = unlimited)
     */
    void setMaxReconnectAttempts(unsigned int maxAttempts);

private:
    const char* _ssid;
    const char* _password;
    
    unsigned long _lastReconnectAttempt;
    unsigned long _reconnectInterval;
    unsigned int _reconnectAttempts;
    unsigned int _maxReconnectAttempts;
    bool _wasConnected;
    
    void printStatus() const;
    void printConnectionInfo() const;
};

#endif // WIFI_MANAGER_H
