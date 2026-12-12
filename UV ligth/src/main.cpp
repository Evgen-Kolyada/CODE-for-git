#include <Arduino.h>
#include "config.h"
#include "motor_control.h"
#include "wifi_manager.h"
#include "web_server.h"
#include <LittleFS.h>

#ifdef TMC2209_RX_PIN
//#include "tmc_driver.h"
#endif

void setup() {
    Serial.begin(115200);
    delay(1000);
    
    Serial.println("\n\n=== UV Exposure Unit Starting ===\n");
    
    // Инициализация файловой системы
    if (!LittleFS.begin(true)) {
        Serial.println("LittleFS mount failed!");
        return;
    }
    Serial.println("LittleFS mounted");
    
    // Инициализация мотора
    #ifdef TMC2209_RX_PIN
  //  tmcDriverInit();
    #endif
    motorInit();
    
    // Инициализация Wi-Fi
    wifiInit();
    String ip = wifiGetIPAddress();
    Serial.printf("\n========================================\n");
    Serial.printf("Open browser: http://%s\n", ip.c_str());
    Serial.printf("========================================\n\n");
    
    // Инициализация веб-сервера
    webServerInit();
    
    Serial.println("System ready!\n");
}

void loop() {
    // Обработка WebSocket соединений
    webServerHandle();
    
    // Можно добавить дополнительную логику здесь
    // Например, опрос концевых датчиков, управление УФ-лампой и т.д.
    
    delay(10);  // Небольшая задержка для стабильности
}