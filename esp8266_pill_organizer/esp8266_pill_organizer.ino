/**
 * Smart Pill Organizer - Main Firmware v2.0
 * 
 * Hardware:
 *   - NodeMCU ESP8266
 *   - DS3231 RTC Module (I2C: SDA=D2, SCL=D1)
 *   - I2C LCD 1602A Display (I2C: SDA=D2, SCL=D1)
 *   - DHT11 Temperature/Humidity Sensor (D4)
 *   - Buzzer (D5)
 *   - Push Button (D6)
 * 
 * Features:
 *   - Connects to Firebase Realtime Database via Service Account
 *   - Automatic WiFi reconnection handling
 *   - Syncs pill schedules from cloud
 *   - Triggers buzzer alarm at scheduled times
 *   - Sends hourly environmental data (temperature/humidity)
 *   - Creates notifications for push alerts (handled by Cloud Functions)
 *   - Button press dismisses active alarm
 *   - LCD display shows time, status, and next pill reminder
 * 
 * Firebase Structure:
 *   /device/config     - Device settings (buzzerEnabled, pushNotificationsEnabled)
 *   /schedules         - Pill reminder schedules
 *   /environmental     - Temperature/humidity readings
 *   /notifications     - Push notification queue (triggers Cloud Function)
 * 
 * Architecture:
 *   - WiFiManager      - Handles WiFi connection with auto-reconnect
 *   - RTCManager       - Manages DS3231 RTC and NTP sync
 *   - SensorManager    - Handles DHT11 sensor readings
 *   - BuzzerController - Controls buzzer alarm and button input
 *   - FirebaseManager  - Manages Firebase authentication and database ops
 *   - ScheduleManager  - Handles pill reminder schedules
 *   - LCDManager       - Handles I2C LCD display (on Arduino via serial)
 */

// ============================================
// Firebase Library Configuration
// Must be defined BEFORE including FirebaseClient.h
// ============================================
#define ENABLE_SERVICE_AUTH    // Enable Service Account authentication
#define ENABLE_DATABASE        // Enable Realtime Database support

// ============================================
// Library Includes
// ============================================
#include <Arduino.h>
#include <time.h>

// Include configuration
#include "config.h"

// Include custom managers
#include "WiFiManager.h"
#include "RTCManager.h"
#include "SensorManager.h"
#include "BuzzerController.h"
#include "FirebaseManager.h"
#include "ScheduleManager.h"
#include "SyncManager.h"
#include "SerialLCDSender.h"

// ============================================
// Manager Instances
// ============================================
WiFiManager wifiManager(WIFI_SSID, WIFI_PASSWORD);
RTCManager rtcManager(D2, D1);  // SDA, SCL
SensorManager sensorManager(DHT_PIN);
BuzzerController buzzerController(BUZZER_PIN, BUTTON_PIN);
FirebaseManager firebaseManager(DATABASE_URL, FIREBASE_PROJECT_ID, FIREBASE_CLIENT_EMAIL, PRIVATE_KEY);
ScheduleManager scheduleManager(MAX_SCHEDULES);
SerialLCDSender lcdSender(ARDUINO_RX_PIN, ARDUINO_TX_PIN);  // Sends LCD commands to Arduino
SyncManager syncManager(firebaseManager, scheduleManager, buzzerController, lcdSender);

// ============================================
// State Variables
// ============================================
unsigned long lastSensorReadMs = 0;             // Last sensor read timestamp (for LCD, 5 min)
unsigned long lastEnvUploadMs = 0;              // Last Firebase upload timestamp (1 hour)
unsigned long lastDisplayUpdateMs = 0;          // Last LCD display update timestamp (ms)
const unsigned long DISPLAY_UPDATE_INTERVAL_MS = 1000;  // Update display every second
unsigned long displayCycleTimeMs = 0;           // Time when display mode last changed
const unsigned long DISPLAY_CYCLE_INTERVAL_MS = 60000;  // Cycle display every 1 minute
uint8_t currentDisplayPage = 0;                 // Current display page (0=time, 1=next pill, 2=sensor)

// Cached sensor reading
int cachedTemperature = 0;
int cachedHumidity = 0;
bool cachedSensorValid = false;

// ============================================
// Function Declarations
// ============================================
void onAlarmTriggered(const Schedule& schedule);
void readSensorData();      // Read sensor for LCD display (every 5 min)
void uploadEnvData();       // Upload to Firebase (every 1 hour or out-of-range)
void updateDisplay();

// ============================================
// SETUP
// ============================================
void setup() {
    Serial.begin(9600);
    delay(500);
    
    Serial.println(F("Starting..."));
    
    // Initialize Serial LCD sender (sends commands to Arduino)
    lcdSender.begin();
    lcdSender.showStartup();
    delay(1500);
    
    // Initialize buzzer controller (handles GPIO setup)
    buzzerController.begin();
    buzzerController.setDefaultDuration(BUZZER_DURATION);
    
    // Initialize RTC
    rtcManager.begin();
    
    // ----------------------------------------
    // Connect to WiFi
    // ----------------------------------------
    lcdSender.showWiFiConnecting(WIFI_SSID);
    wifiManager.setReconnectInterval(30000);  // Try reconnect every 30 seconds
    wifiManager.setMaxReconnectAttempts(0);   // Unlimited reconnect attempts
    wifiManager.connect(30);
    
    // ----------------------------------------
    // Sync RTC with NTP (requires WiFi)
    // ----------------------------------------
    if (wifiManager.isConnected()) {
        rtcManager.syncWithNTP(NTP_SERVER, GMT_OFFSET_SEC, DAYLIGHT_OFFSET_SEC);
        
        // Get current time for Firebase JWT
        time_t now;
        time(&now);
        
        // Initialize Firebase
        firebaseManager.begin(now);
    }
    
    // ----------------------------------------
    // Setup schedule manager callback
    // ----------------------------------------
    scheduleManager.setAlarmCallback(onAlarmTriggered);
    
    // ----------------------------------------
    // Setup sync manager intervals
    // ----------------------------------------
    syncManager.setSyncRequestCheckIntervalMs(SYNC_CHECK_INTERVAL);  // Check every 5 minutes
    syncManager.setPeriodicSyncIntervalMs(SYNC_INTERVAL);
    
    // Setup complete
    Serial.println(F("Ready"));
}

// ============================================
// MAIN LOOP
// ============================================
void loop() {
    // ----------------------------------------
    // WiFi Connection Maintenance (CRITICAL)
    // Handles automatic reconnection
    // ----------------------------------------
    wifiManager.maintainConnection();
    
    // ----------------------------------------
    // Firebase maintenance (CRITICAL)
    // Must be called regularly to maintain authentication
    // ----------------------------------------
    firebaseManager.loop();
    
    // ----------------------------------------
    // Initial sync after Firebase is ready
    // ----------------------------------------
    if (firebaseManager.isReady() && !syncManager.isInitialSyncDone()) {
        lcdSender.showSyncing();
        uint64_t timestampMs = rtcManager.getUTCUnixTimeMs(GMT_OFFSET_SEC, DAYLIGHT_OFFSET_SEC);
        syncManager.performInitialSync(timestampMs);
        
        // Read initial sensor data and upload
        readSensorData();
        uploadEnvData();
        lastSensorReadMs = millis();
        lastEnvUploadMs = millis();
    }
    
    // ----------------------------------------
    // Skip cloud operations if WiFi is disconnected
    // ----------------------------------------
    if (wifiManager.isConnected() && syncManager.isInitialSyncDone()) {
        // ----------------------------------------
        // Sync management (periodic + on-demand)
        // ----------------------------------------
        uint64_t timestampMs = rtcManager.getUTCUnixTimeMs(GMT_OFFSET_SEC, DAYLIGHT_OFFSET_SEC);
        syncManager.update(timestampMs);
        
        // ----------------------------------------
        // Sensor read every 5 minutes (for LCD)
        // ----------------------------------------
        if (millis() - lastSensorReadMs >= SENSOR_READ_INTERVAL) {
            readSensorData();
            lastSensorReadMs = millis();
            
            // Check if out of range - upload immediately
            if (cachedSensorValid && !syncManager.isEnvironmentInRange(cachedTemperature, cachedHumidity)) {
                uploadEnvData();
                lastEnvUploadMs = millis();
            }
        }
        
        // ----------------------------------------
        // Hourly environmental data upload
        // ----------------------------------------
        if (millis() - lastEnvUploadMs >= ENV_UPLOAD_INTERVAL) {
            if (cachedSensorValid) {
                uploadEnvData();
            }
            lastEnvUploadMs = millis();
        }
    }
    
    // ----------------------------------------
    // Check pill schedules (works offline too)
    // Uses RTC for accurate time even without WiFi
    // ----------------------------------------
    scheduleManager.checkSchedules(
        rtcManager.getHour(), 
        rtcManager.getMinute(),
        rtcManager.getDayOfWeek()
    );
    
    // ----------------------------------------
    // Buzzer management (handles timeout & button)
    // ----------------------------------------
    buzzerController.update();
    
    // ----------------------------------------
    // LCD Display Update
    // ----------------------------------------
    updateDisplay();
    
    // Small delay to prevent tight loop
    delay(100);
}

// ============================================
// Alarm Callback Function
// Called by ScheduleManager when an alarm triggers
// ============================================
void onAlarmTriggered(const Schedule& schedule) {
    lcdSender.showAlarmActive(schedule.medicine.c_str());
    
    if (buzzerController.isEnabled()) {
        buzzerController.startAlarm();
    }
    
    if (syncManager.isPushNotificationsEnabled() && wifiManager.isConnected()) {
        uint64_t timestampMs = rtcManager.getUTCUnixTimeMs(GMT_OFFSET_SEC, DAYLIGHT_OFFSET_SEC);
        firebaseManager.createNotification(schedule.medicine, timestampMs);
    }
}

// ============================================
// Read Sensor Data (every 5 minutes for LCD)
// ============================================
void readSensorData() {
    SensorReading reading = sensorManager.read();
    
    if (reading.valid) {
        cachedTemperature = reading.temperature;
        cachedHumidity = reading.humidity;
        cachedSensorValid = true;
        
        // Re-send PIN hash to Arduino (in case it was missed)
        syncManager.resendPinHash();
    }
}

// ============================================
// Upload Environmental Data to Firebase (hourly or out-of-range)
// ============================================
void uploadEnvData() {
    if (!cachedSensorValid || !wifiManager.isConnected()) {
        return;
    }
    
    uint64_t timestampMs = rtcManager.getUTCUnixTimeMs(GMT_OFFSET_SEC, DAYLIGHT_OFFSET_SEC);
    firebaseManager.sendEnvironmentalData(cachedTemperature, cachedHumidity, timestampMs);
}

// ============================================
// Update LCD Display
// ============================================
void updateDisplay() {
    unsigned long nowMs = millis();
    
    // Skip if alarm is active (alarm display takes priority)
    if (buzzerController.isActive()) {
        return;  // Alarm display is set in onAlarmTriggered
    }
    
    // Update LCD internal state (for blinking colon)
    lcdSender.update();
    
    // Cycle through display pages every 5 seconds
    if (nowMs - displayCycleTimeMs >= DISPLAY_CYCLE_INTERVAL_MS) {
        displayCycleTimeMs = nowMs;
        currentDisplayPage = (currentDisplayPage + 1) % 3;  // 3 pages: time, next pill, sensor
    }
    
    // Update display content every second
    if (nowMs - lastDisplayUpdateMs >= DISPLAY_UPDATE_INTERVAL_MS) {
        lastDisplayUpdateMs = nowMs;
        
        switch (currentDisplayPage) {
            case 0:  // Time and status
                lcdSender.showTimeAndStatus(
                    rtcManager.getHour(),
                    rtcManager.getMinute(),
                    rtcManager.getSecond(),
                    wifiManager.isConnected(),
                    syncManager.isInitialSyncDone()
                );
                break;
                
            case 1:  // Next pill
                {
                    const Schedule* nextPill = scheduleManager.getNextSchedule(
                        rtcManager.getHour(), 
                        rtcManager.getMinute(),
                        rtcManager.getDayOfWeek()
                    );
                    if (nextPill != nullptr) {
                        lcdSender.showNextPill(nextPill->medicine.c_str(), nextPill->hour, nextPill->minute);
                    } else {
                        lcdSender.showNoPills();
                    }
                }
                break;
                
            case 2:  // Sensor data (cached, updated every 5 min)
                {
                    if (cachedSensorValid) {
                        lcdSender.showSensorData(cachedTemperature, cachedHumidity);
                    } else {
                        lcdSender.showMessage("Waiting...", "Sensor data");
                    }
                }
                break;
        }
    }
}