// firebase manager implementation
#define ENABLE_SERVICE_AUTH
#define ENABLE_DATABASE

#include <WiFiClientSecure.h>
#include <FirebaseClient.h>
#include <ArduinoJson.h>

#include "FirebaseManager.h"
#include "ScheduleManager.h"  // For Schedule struct

// helper macros for void pointer casting
#define SSL_CLIENT    ((WiFiClientSecure*)_sslClient)
#define ASYNC_CLIENT  ((AsyncClientClass*)_aClient)
#define SA_AUTH       ((ServiceAuth*)_saAuth)
#define FB_APP        ((FirebaseApp*)_app)
#define FB_DATABASE   ((RealtimeDatabase*)_database)

FirebaseManager::FirebaseManager(const char* databaseUrl, 
                                 const char* projectId, 
                                 const char* clientEmail, 
                                 const char* privateKey)
    : _databaseUrl(databaseUrl)
    , _projectId(projectId)
    , _clientEmail(clientEmail)
    , _privateKey(privateKey)
    , _sslClient(nullptr)
    , _aClient(nullptr)
    , _saAuth(nullptr)
    , _app(nullptr)
    , _database(nullptr)
    , _initialized(false)
    , _lastError("")
    , _lastErrorCode(0)
{
}

FirebaseManager::~FirebaseManager() {
    if (_database) delete FB_DATABASE;
    if (_app) delete FB_APP;
    if (_saAuth) delete SA_AUTH;
    if (_aClient) delete ASYNC_CLIENT;
    if (_sslClient) delete SSL_CLIENT;
}

bool FirebaseManager::begin(time_t currentTime) {
    configureSSL();
    
    _aClient = new AsyncClientClass(*SSL_CLIENT);
    
    _saAuth = new ServiceAuth(_clientEmail, _projectId, _privateKey, 3000);
    
    _app = new FirebaseApp();
    
    FB_APP->setTime(currentTime);
    
    initializeApp(*ASYNC_CLIENT, *FB_APP, getAuth(*SA_AUTH), 20000);
    
    if (FB_APP->ready()) {
        _database = new RealtimeDatabase();
        FB_APP->getApp<RealtimeDatabase>(*FB_DATABASE);
        FB_DATABASE->url(_databaseUrl);
        
        _initialized = true;
        Serial.println(F("FB OK"));
        return true;
    } else {
        _lastError = ASYNC_CLIENT->lastError().message();
        _lastErrorCode = ASYNC_CLIENT->lastError().code();
        _initialized = false;
        Serial.printf("FB err:%d\n", _lastErrorCode);
        return false;
    }
}

void FirebaseManager::loop() {
    if (_app) {
        FB_APP->loop();
    }
}

bool FirebaseManager::isReady() const {
    return _initialized && _app && FB_APP->ready();
}

String FirebaseManager::getLastError() const {
    if (_aClient) {
        return ASYNC_CLIENT->lastError().message();
    }
    return _lastError.length() > 0 ? _lastError : "No client";
}

int FirebaseManager::getLastErrorCode() const {
    if (_aClient) {
        return ASYNC_CLIENT->lastError().code();
    }
    return _lastErrorCode;
}

bool FirebaseManager::loadConfig(bool& buzzerEnabled, bool& pushEnabled,
                                  int& minTemp, int& maxTemp, 
                                  int& minHumidity, int& maxHumidity) {
    if (!isReady()) return false;
    
    String configJson = FB_DATABASE->get<String>(*ASYNC_CLIENT, "/device/config");
    
    if (ASYNC_CLIENT->lastError().code() != 0) {
        return false;
    }
    
    if (configJson.length() == 0 || configJson == "null") {
        return false;
    }
    
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, configJson);
    
    if (error) {
        return false;
    }
    
    buzzerEnabled = doc["buzzerEnabled"] | true;
    pushEnabled = doc["pushNotificationsEnabled"] | true;
    
    // environment thresholds
    minTemp = doc["tempMin"] | 15;
    maxTemp = doc["tempMax"] | 30;
    minHumidity = doc["humidityMin"] | 30;
    maxHumidity = doc["humidityMax"] | 70;
    
    return true;
}

bool FirebaseManager::loadPinHash(String& pinHash) {
    if (!isReady()) return false;
    
    String hash = FB_DATABASE->get<String>(*ASYNC_CLIENT, "/device/config/pinHash");
    
    if (ASYNC_CLIENT->lastError().code() != 0) {
        return false;
    }
    
    if (hash.length() == 0 || hash == "null") {
        return false;
    }
    
    // remove quotes if present
    if (hash.startsWith("\"")) hash = hash.substring(1);
    if (hash.endsWith("\"")) hash = hash.substring(0, hash.length() - 1);
    
    // validate hash length
    if (hash.length() != 64) {
        return false;
    }
    
    pinHash = hash;
    return true;
}

int FirebaseManager::loadSchedules(Schedule* schedules, int maxSchedules) {
    if (!isReady()) {
        return 0;
    }
    
    String schedulesJson = FB_DATABASE->get<String>(*ASYNC_CLIENT, "/schedules");
    
    if (ASYNC_CLIENT->lastError().code() != 0) {
        return 0;
    }
    
    if (schedulesJson.length() == 0 || schedulesJson == "null") {
        return 0;
    }
    
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, schedulesJson);
    
    if (error) {
        return 0;
    }
    
    if (!doc.is<JsonObject>()) {
        return 0;
    }
    
    int count = 0;
    JsonObject root = doc.as<JsonObject>();
    
    for (JsonPair kv : root) {
        if (count >= maxSchedules) {
            break;
        }
        
        JsonObject sched = kv.value().as<JsonObject>();
        
        schedules[count].id = kv.key().c_str();
        
        // parse time string
        String timeStr = sched["time"].as<String>();
        int colonIdx = timeStr.indexOf(':');
        if (colonIdx > 0) {
            schedules[count].hour = timeStr.substring(0, colonIdx).toInt();
            schedules[count].minute = timeStr.substring(colonIdx + 1).toInt();
        } else {
            schedules[count].hour = 0;
            schedules[count].minute = 0;
        }
        
        schedules[count].medicine = sched["pillName"].as<String>();
        schedules[count].enabled = sched["enabled"] | true;
        
        // parse days
        schedules[count].days = sched["days"].as<String>();
        
        schedules[count].triggered = false;
        
        count++;
    }
    
    return count;
}

bool FirebaseManager::sendEnvironmentalData(int temperature, int humidity, uint64_t timestampMs) {
    if (!isReady()) {
        return false;
    }
    
    char pathBuffer[50];
    snprintf(pathBuffer, sizeof(pathBuffer), "/environmental/hourly/%llu", timestampMs);
    String path = pathBuffer;
    
    JsonDocument doc;
    doc["temperature"] = temperature;
    doc["humidity"] = humidity;
    doc["timestamp"] = timestampMs;
    
    String jsonString;
    serializeJson(doc, jsonString);
    
    bool success = FB_DATABASE->set<object_t>(*ASYNC_CLIENT, path, object_t(jsonString));
    
    if (ASYNC_CLIENT->lastError().code() == 0 && success) {
        return true;
    } else {
        Serial.printf("Env err:%d\n", ASYNC_CLIENT->lastError().code());
        return false;
    }
}

bool FirebaseManager::createNotification(const String& medicine, uint64_t timestampMs) {
    if (!isReady()) {
        return false;
    }
    
    JsonDocument doc;
    doc["type"] = "pill_reminder";
    doc["message"] = String("Time to take: ") + medicine;
    doc["timestamp"] = timestampMs;
    doc["delivered"] = false;
    
    String jsonString;
    serializeJson(doc, jsonString);
    
    String result = FB_DATABASE->push<object_t>(*ASYNC_CLIENT, "/notifications", object_t(jsonString));
    
    if (ASYNC_CLIENT->lastError().code() == 0) {
        return true;
    } else {
        Serial.printf("Notify err:%d\n", ASYNC_CLIENT->lastError().code());
        return false;
    }
}

bool FirebaseManager::checkSyncRequest() {
    if (!isReady()) {
        return false;
    }
    
    String result = FB_DATABASE->get<String>(*ASYNC_CLIENT, "/device/syncRequest");
    
    if (ASYNC_CLIENT->lastError().code() != 0) {
        return false;
    }
    
    return (result == "true");
}

bool FirebaseManager::clearSyncRequest() {
    if (!isReady()) return false;
    
    bool success = FB_DATABASE->set<bool>(*ASYNC_CLIENT, "/device/syncRequest", false);
    return (ASYNC_CLIENT->lastError().code() == 0 && success);
}

bool FirebaseManager::updateLastSync(uint64_t timestampMs) {
    if (!isReady()) return false;
    
    bool success = FB_DATABASE->set<number_t>(*ASYNC_CLIENT, "/device/config/lastSync", number_t(timestampMs));
    return (ASYNC_CLIENT->lastError().code() == 0 && success);
}

void FirebaseManager::configureSSL() {
    _sslClient = new WiFiClientSecure();
    SSL_CLIENT->setInsecure();
    SSL_CLIENT->setBufferSizes(4096, 1024);
}
