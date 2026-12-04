//GPIO pins and timing constants

#pragma once

// ======================================
// RFID OUTSIDE
// ======================================

#define OUTSIDE_SS 10
#define OUTSIDE_RST 9

// ======================================
// RFID INSIDE
// ======================================

#define INSIDE_SS 14
#define INSIDE_RST 6

// ======================================
// SPI
// ======================================

#define SPI_SCK 12
#define SPI_MISO 13
#define SPI_MOSI 11

// ======================================
// OLED
// ======================================

#define OLED_SDA 8
#define OLED_SCL 7
#define OLED_ADDR 0x3C

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// ======================================
// ACTUATORS
// ======================================

#define GREEN_LED 39
#define RED_LED 40

#define SERVO_PIN 21
#define BUZZER_PIN 38

// ======================================
// TIMING
// ======================================

constexpr unsigned long DOOR_UNLOCK_MS = 3000;

constexpr unsigned long GRANTED_LED_MS = 3000;
constexpr unsigned long DENIED_LED_MS = 700;

constexpr unsigned long MESSAGE_HOLD_MS = 2500;
constexpr unsigned long STARTUP_MESSAGE_MS = 1500;

constexpr unsigned long RFID_COOLDOWN_MS = 1500;
