#pragma once

// === Wi-Fi настройки ===
#define WIFI_SSID "UV_Exposure_Unit"
#define WIFI_PASSWORD "12345678"
#define USE_WIFI_AP_MODE true  // true = точка доступа, false = клиент роутера

// === Пины для UART под драйвер TMC2209 ===
#define TMC2209_RX_PIN    16  // ESP32 RX → TMC2209 TX
#define TMC2209_TX_PIN    17  // ESP32 TX → TMC2209 RX


// === Пины мотора (ВЫБЕРИТЕ ОДНУ ОСЬ, к которой подключили мотор) ===
// Вариант А: Ось X (Рекомендуется)
#define MOTOR_STEP_PIN    12
#define MOTOR_DIR_PIN     14
#define MOTOR_EN_PIN      13

/* 
// Вариант Б: Ось Y (Раскомментируйте, если подключили сюда)
#define MOTOR_STEP_PIN    26
#define MOTOR_DIR_PIN     25
#define MOTOR_EN_PIN      27

// Вариант В: Ось Z (Раскомментируйте, если подключили сюда)
#define MOTOR_STEP_PIN    15
#define MOTOR_DIR_PIN     2
#define MOTOR_EN_PIN      19
*/


// === Настройки мотора 17HE15-1504S ===
#define STEPS_PER_REV     3200    // 200 шагов × 16 микрошагов = 3200
#define MAX_SPEED_HZ      3000    // Макс скорость (меньше из-за низкого момента)
#define ACCELERATION_HZ   1500    // Ускорение (больше, т.к. малая инерция)

// === Настройки по умолчанию ===
//#define DEFAULT_SPEED_HZ  800
//#define DEFAULT_STEPS     1000

// === Настройки по умолчанию (мотора 17HE15-1504S) ===
#define DEFAULT_SPEED_HZ  1000    // Рабочая скорость
#define DEFAULT_STEPS     1600    // Пол-оборота по умолчанию
