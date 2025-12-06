#ifndef CONFIG_H
#define CONFIG_H

// Include sensitive credentials from separate file
#include "secrets.h"

// ============================================
// WiFi Configuration
// ============================================
#define WIFI_SSID "das haus_Guest"
#define WIFI_PASSWORD "isroilovsguest157"

// ============================================
// Firebase Configuration (Service Account)
// ============================================
// Database URL without https:// prefix
#define DATABASE_URL "smart-pill-organizer-default-rtdb.asia-southeast1.firebasedatabase.app"

// Project ID from Firebase Console
#define FIREBASE_PROJECT_ID "smart-pill-organizer"

// FIREBASE_CLIENT_EMAIL and PRIVATE_KEY are in secrets.h

// ============================================
// Hardware Pin Configuration
// ============================================
#define DHT_PIN D4        // DHT11 data pin
#define BUZZER_PIN D5     // Buzzer control pin
#define BUTTON_PIN D6     // Push button pin (to dismiss alarm)

// SoftwareSerial pins for Arduino communication
#define ARDUINO_RX_PIN D7  // ESP8266 RX (connect to Arduino TX pin 11)
#define ARDUINO_TX_PIN D0  // ESP8266 TX (connect to Arduino RX pin 10 via voltage divider)
                           // NOTE: D8 (GPIO15) causes boot issues, using D0 (GPIO16) instead

// I2C pins (DS3231 RTC only - LCD moved to Arduino)
// SDA = D2, SCL = D1

// ============================================
// Timing Configuration (in milliseconds)
// ============================================
#define SYNC_INTERVAL 21600000           // Sync with Firebase every 6 hours
#define SENSOR_READ_INTERVAL 300000      // Read DHT11 sensor every 5 minutes (for LCD)
#define ENV_UPLOAD_INTERVAL 3600000      // Upload to Firebase every 1 hour
#define SYNC_CHECK_INTERVAL 120000       // Check sync request every 2 minutes
#define BUZZER_DURATION 10000             // Buzzer sounds for 10 seconds

// ============================================
// NTP Time Configuration
// ============================================
#define NTP_SERVER "pool.ntp.org"
#define GMT_OFFSET_SEC 18000        // UTC+5 (Tashkent) = 5 * 3600 = 18000
#define DAYLIGHT_OFFSET_SEC 0       // No daylight saving

// ============================================
// System Limits
// ============================================
#define MAX_SCHEDULES 10            // Maximum number of pill schedules

#endif