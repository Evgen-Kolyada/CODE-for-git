#pragma once

// === Wi-Fi настройки ===
#define WIFI_SSID "UV_Exposure_Unit"
#define WIFI_PASSWORD "12345678"
#define USE_WIFI_AP_MODE true  // true = точка доступа, false = клиент роутера

// === Пины для UART под драйвер TMC2209 ===
#define TMC2209_RX_PIN    16  // ESP32 RX → TMC2209 TX
#define TMC2209_TX_PIN    17  // ESP32 TX → TMC2209 RX


// === Пины мотора ===
#define MOTOR_STEP_PIN    18
#define MOTOR_DIR_PIN     19
#define MOTOR_EN_PIN      21

// === Настройки мотора (по умолчанию) ===
//#define STEPS_PER_REV     3200    // Микрошаги (обычно 16 или 32)
//#define MAX_SPEED_HZ      5000    // Макс скорость, шагов/сек
//#define ACCELERATION_HZ   1000    // Ускорение, шагов/сек²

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
