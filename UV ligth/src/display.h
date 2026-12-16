#pragma once

#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>

// === Пины дисплея ===
#define DISPLAY_CS_PIN    4
#define DISPLAY_SCK_PIN   18
#define DISPLAY_MOSI_PIN  23

// === Пины энкодера ===
#define ENCODER_PIN_A     32
#define ENCODER_PIN_B     33
#define ENCODER_PIN_BTN   34

// === Пин зуммера ===
#define BEEPER_PIN        22

// Инициализация дисплея
void displayInit();

// Обновление экрана
void displayUpdate(long position, uint32_t speed, bool isRunning);

// Чтение энкодера
int8_t encoderRead();
bool encoderButtonPressed();

// Звуковой сигнал
void beeperBeep(uint16_t durationMs = 50);