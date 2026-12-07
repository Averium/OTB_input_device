#ifndef CONSTANT_H
#define CONSTANT_H


#include <Arduino.h>

// Timing constants
constexpr uint32_t SERIAL_BAUD           = 9600;
constexpr uint16_t SW_LONG_PRESS_TIME_MS = 500;
constexpr uint8_t  SW_DEBOUNCE_COUNTER   = 3;
constexpr uint16_t REFRESH_PERIOD_MS     = 10;
constexpr uint32_t REFRESH_PERIOD_US     = REFRESH_PERIOD_MS * 1000UL;

// Values
constexpr uint32_t ANALOG_MIN = 0u;
constexpr uint32_t ANALOG_MAX = 1023u;
constexpr uint32_t ANALOG_MID = 511u;
constexpr uint16_t ANALOG_NONZERO = 5u;

constexpr float    ENCODER_GAIN_MIN = 0.2f;
constexpr float    ENCODER_GAIN_MAX = 1.0f;
constexpr float    ENCODER_GAIN_RANGE = ENCODER_GAIN_MAX - ENCODER_GAIN_MIN;
constexpr uint16_t ENCODER_MAGNITUDE_HIGH = 2000u;
constexpr uint16_t ENCODER_MAGNITUDE_LOW  = 800u;

// pint config
constexpr uint8_t AS5600_SDA_PIN = 2;
constexpr uint8_t AS5600_SCL_PIN = 3;
constexpr uint8_t POT1_PIN = A1;
constexpr uint8_t POT2_PIN = A0;

constexpr uint8_t SWITCH_1_PIN = 4;
constexpr uint8_t SWITCH_2_PIN = 5;

constexpr uint8_t LED_1_PIN = 6;
constexpr uint8_t LED_2_PIN = 7;
constexpr uint8_t LED_3_PIN = 8;

// --- RESERVED (TimerOne / Timer1) ---
// constexpr uint8_t RESERVED_9  = 9; 
// constexpr uint8_t RESERVED_10 = 10;

#define BOOLS_TO_BYTE(b0, b1, b2, b3, b4) \
    ((uint8_t)(((b0) ? 1 : 0) << 0) |      \
              (((b1) ? 1 : 0) << 1) |      \
              (((b2) ? 1 : 0) << 2) |      \
              (((b3) ? 1 : 0) << 3) |      \
              (((b4) ? 1 : 0) << 4))

#endif
