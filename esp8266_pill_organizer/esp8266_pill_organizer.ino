// smart pill organizer - esp8266 controller

#define ENABLE_SERVICE_AUTH
#define ENABLE_DATABASE

#include <Arduino.h>
#include <time.h>

#include "config.h"
#include "WiFiManager.h"
#include "RTCManager.h"
#include "SensorManager.h"
#include "BuzzerController.h"
#include "FirebaseManager.h"
#include "ScheduleManager.h"
#include "SyncManager.h"
#include "SerialLCDSender.h"

// managers
WiFiManager wifiManager(WIFI_SSID, WIFI_PASSWORD);
RTCManager rtcManager(I2C_SDA_PIN, I2C_SCL_PIN);
SensorManager sensorManager(DHT_PIN);
BuzzerController buzzerController(BUZZER_PIN, BUTTON_PIN);
FirebaseManager firebaseManager(DATABASE_URL, FIREBASE_PROJECT_ID, FIREBASE_CLIENT_EMAIL, PRIVATE_KEY);
ScheduleManager scheduleManager(MAX_SCHEDULES);
SerialLCDSender lcdSender(ARDUINO_RX_PIN, ARDUINO_TX_PIN);
SyncManager syncManager(firebaseManager, scheduleManager, buzzerController, lcdSender);

// state
unsigned long lastSensorReadMs = 0;
unsigned long lastEnvUploadMs = 0;
unsigned long lastDisplayUpdateMs = 0;
const unsigned long DISPLAY_UPDATE_INTERVAL_MS = 1000;
unsigned long displayCycleTimeMs = 0;
const unsigned long DISPLAY_CYCLE_INTERVAL_MS = 60000;
uint8_t currentDisplayPage = 0;

// cached sensor data
int cachedTemperature = 0;
int cachedHumidity = 0;
bool cachedSensorValid = false;

// function declarations
void onAlarmTriggered(const Schedule& schedule);
void readSensorData();
void uploadEnvData();
void updateDisplay();

void setup() {
    Serial.begin(9600);
    delay(500);
    
    Serial.println(F("Starting..."));
    
    lcdSender.begin();
    lcdSender.showStartup();
    delay(1500);
    
    buzzerController.begin();
    buzzerController.setDefaultDuration(BUZZER_DURATION);
    
    rtcManager.begin();
    
    // connect wifi
    lcdSender.showWiFiConnecting(WIFI_SSID);
    wifiManager.setReconnectInterval(30000);
    wifiManager.setMaxReconnectAttempts(0);
    wifiManager.connect(30);
    
    // sync rtc with ntp
    if (wifiManager.isConnected()) {
        rtcManager.syncWithNTP(NTP_SERVER, GMT_OFFSET_SEC, DAYLIGHT_OFFSET_SEC);
        
        time_t now;
        time(&now);
        
        firebaseManager.begin(now);
    }
    
    scheduleManager.setAlarmCallback(onAlarmTriggered);
    
    // setup sync intervals
    syncManager.setSyncRequestCheckIntervalMs(SYNC_CHECK_INTERVAL);
    syncManager.setPeriodicSyncIntervalMs(SYNC_INTERVAL);
    
    Serial.println(F("Ready"));
}

void loop() {
    wifiManager.maintainConnection();
    firebaseManager.loop();
    
    // initial sync after firebase ready
    if (firebaseManager.isReady() && !syncManager.isInitialSyncDone()) {
        lcdSender.showSyncing();
        uint64_t timestampMs = rtcManager.getUnixTimeMs();
        syncManager.performInitialSync(timestampMs);
        
        readSensorData();
        uploadEnvData();
        lastSensorReadMs = millis();
        lastEnvUploadMs = millis();
    }
    
    // cloud operations when wifi connected
    if (wifiManager.isConnected() && syncManager.isInitialSyncDone()) {
        uint64_t timestampMs = rtcManager.getUnixTimeMs();
        syncManager.update(timestampMs);
        
        // sensor read every 5 min
        if (millis() - lastSensorReadMs >= SENSOR_READ_INTERVAL) {
            readSensorData();
            lastSensorReadMs = millis();
            
            if (cachedSensorValid && !syncManager.isEnvironmentInRange(cachedTemperature, cachedHumidity)) {
                uploadEnvData();
                lastEnvUploadMs = millis();
            }
        }
        
        // hourly env upload
        if (millis() - lastEnvUploadMs >= ENV_UPLOAD_INTERVAL) {
            if (cachedSensorValid) {
                uploadEnvData();
            }
            lastEnvUploadMs = millis();
        }
    }
    
    // check schedules (works offline)
    scheduleManager.checkSchedules(
        rtcManager.getHour(), 
        rtcManager.getMinute(),
        rtcManager.getDayOfWeek()
    );
    
    buzzerController.update();
    updateDisplay();
    
    delay(100);
}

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

void readSensorData() {
    SensorReading reading = sensorManager.read();
    
    if (reading.valid) {
        cachedTemperature = reading.temperature;
        cachedHumidity = reading.humidity;
        cachedSensorValid = true;
        
        syncManager.resendPinHash();
    }
}

void uploadEnvData() {
    if (!cachedSensorValid || !wifiManager.isConnected()) {
        return;
    }
    
    uint64_t timestampMs = rtcManager.getUTCUnixTimeMs(GMT_OFFSET_SEC, DAYLIGHT_OFFSET_SEC);
    firebaseManager.sendEnvironmentalData(cachedTemperature, cachedHumidity, timestampMs);
}

void updateDisplay() {
    unsigned long nowMs = millis();
    
    if (buzzerController.isActive()) {
        return;
    }
    
    lcdSender.update();
    
    // cycle display pages
    if (nowMs - displayCycleTimeMs >= DISPLAY_CYCLE_INTERVAL_MS) {
        displayCycleTimeMs = nowMs;
        currentDisplayPage = (currentDisplayPage + 1) % 3;
    }
    
    if (nowMs - lastDisplayUpdateMs >= DISPLAY_UPDATE_INTERVAL_MS) {
        lastDisplayUpdateMs = nowMs;
        
        switch (currentDisplayPage) {
            case 0:
                lcdSender.showTimeAndStatus(
                    rtcManager.getHour(),
                    rtcManager.getMinute(),
                    rtcManager.getSecond(),
                    wifiManager.isConnected(),
                    syncManager.isInitialSyncDone()
                );
                break;
                
            case 1:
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
                
            case 2:
                if (cachedSensorValid) {
                    lcdSender.showSensorData(cachedTemperature, cachedHumidity);
                } else {
                    lcdSender.showMessage("Waiting...", "Sensor data");
                }
                break;
        }
    }
}
