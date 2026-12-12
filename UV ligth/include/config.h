#pragma once

// === Wi-Fi настройки ===
#define WIFI_SSID "UV_Exposure_Unit"
#define WIFI_PASSWORD "12345678"
#define WIFI_MODE_AP true  // true = точка доступа, false = клиент роутера

// === Пины мотора ===
#define MOTOR_STEP_PIN    18
#define MOTOR_DIR_PIN     19
#define MOTOR_EN_PIN      21

// === Настройки мотора ===
#define STEPS_PER_REV     3200    // Микрошаги (обычно 16 или 32)
#define MAX_SPEED_HZ      5000    // Макс скорость, шагов/сек
#define ACCELERATION_HZ   1000    // Ускорение, шагов/сек²

// === Настройки по умолчанию ===
#define DEFAULT_SPEED_HZ  800
#define DEFAULT_STEPS     1000