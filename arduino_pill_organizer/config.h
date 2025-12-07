#ifndef CONFIG_H
#define CONFIG_H

// hardware pins
#define RELAY_PIN A0

// keypad
#define ROW_NUM 4
#define COLUMN_NUM 4

// software serial for esp8266
#define SOFT_RX_PIN 10
#define SOFT_TX_PIN 11

// i2c lcd (a4=sda, a5=scl)
#define LCD_I2C_ADDRESS 0x27
#define LCD_SDA_PIN A4
#define LCD_SCL_PIN A5

// timing (ms)
#define UNLOCK_DURATION 20000

// security
#define MAX_PASSWORDS 3
#define MAX_PASSWORD_LENGTH 32

#endif