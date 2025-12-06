#ifndef CONFIG_H
#define CONFIG_H

// ============================================
// Hardware Pin Configuration
// ============================================
#define RELAY_PIN A0      // Relay control pin (connects to IN pin of relay)

// Keypad Pin Configuration
#define ROW_NUM 4         // Four rows
#define COLUMN_NUM 4      // Four columns

// SoftwareSerial Pin Configuration (for ESP8266 communication)
#define SOFT_RX_PIN 10    // Arduino RX (connect to ESP8266 TX via voltage divider)
#define SOFT_TX_PIN 11    // Arduino TX (connect to ESP8266 RX directly)

// I2C LCD Configuration (A4=SDA, A5=SCL)
#define LCD_I2C_ADDRESS 0x27    // Common addresses: 0x27 or 0x3F
#define LCD_SDA_PIN A4
#define LCD_SCL_PIN A5

// ============================================
// Timing Configuration (in milliseconds)
// ============================================
#define UNLOCK_DURATION 20000    // Door unlocks for 20 seconds

// ============================================
// Security Configuration
// ============================================
#define MAX_PASSWORDS 3          // Maximum number of valid passwords
#define MAX_PASSWORD_LENGTH 32   // Maximum input password length

#endif