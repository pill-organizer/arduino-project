#ifndef CONFIG_H
#define CONFIG_H

#include "secrets.h"

// wifi
#define WIFI_SSID "Pixel_9567"
#define WIFI_PASSWORD "5x9mbjtew3synvg"

// firebase
#define DATABASE_URL "smart-pill-organizer-default-rtdb.asia-southeast1.firebasedatabase.app"
#define FIREBASE_PROJECT_ID "smart-pill-organizer"

// hardware pins
#define DHT_PIN D4
#define BUZZER_PIN D5
#define BUTTON_PIN D6

// i2c pins (ds3231 rtc)
#define I2C_SDA_PIN D2
#define I2C_SCL_PIN D1

// software serial for arduino
#define ARDUINO_RX_PIN D7
#define ARDUINO_TX_PIN D0

// timing (ms)
#define SYNC_INTERVAL 21600000
#define SENSOR_READ_INTERVAL 120000
#define ENV_UPLOAD_INTERVAL 3600000
#define SYNC_CHECK_INTERVAL 120000
#define BUZZER_DURATION 10000

// ntp
#define NTP_SERVER "pool.ntp.org"
#define GMT_OFFSET_SEC 18000
#define DAYLIGHT_OFFSET_SEC 0

// limits
#define MAX_SCHEDULES 10

#endif
