#include <Arduino.h>
#include "config.h"
#include "motor_control.h"
#include "wifi_manager.h"
#include "web_server.h"
#include "display.h"
#include <LittleFS.h>

unsigned long lastDisplayUpdate = 0;

void setup() {
    Serial.begin(115200);
    delay(1000);
    
    Serial.println("\n\n=== UV Exposure Unit Starting ===\n");
    
    if (!LittleFS.begin(true)) {
        Serial.println("LittleFS mount failed!");
        return;
    }
    Serial.println("LittleFS mounted");
    
    // Инициализация дисплея
    displayInit();
    beeperBeep(100);
    
    motorInit();
    
    wifiInit();
    String ip = wifiGetIPAddress();
    Serial.printf("\n========================================\n");
    Serial.printf("Open browser: http://%s\n", ip.c_str());
    Serial.printf("========================================\n\n");
    
    webServerInit();
    
    beeperBeep(50);
    Serial.println("System ready!\n");
}

void loop() {
    webServerHandle();
    
    // Обновление дисплея каждые 200 мс
    if (millis() - lastDisplayUpdate > 200) {
        lastDisplayUpdate = millis();
        
        long pos = motorGetCurrentPosition();
        uint32_t spd = motorGetSpeed();
        bool running = motorIsRunning();
        
        displayUpdate(pos, spd, running);
        
        // Обработка энкодера (можно добавить логику управления мотором)
        int8_t encVal = encoderRead();
        if (encVal != 0) {
            Serial.printf("Encoder: %d\n", encVal);
            // Здесь можно добавить изменение скорости или шагов через энкодер
        }
        
        if (encoderButtonPressed()) {
            Serial.println("Button pressed!");
            beeperBeep(30);
            // Здесь можно добавить действие по нажатию кнопки
        }
    }
    
    delay(10);
}