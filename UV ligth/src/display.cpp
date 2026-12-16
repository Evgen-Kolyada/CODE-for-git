#include "display.h"
#include "config.h"

// Объект дисплея (ST7920 128x64, SPI режим)
U8G2_ST7920_128X64_F_SW_SPI u8g2(U8G2_R0, DISPLAY_SCK_PIN, DISPLAY_MOSI_PIN, DISPLAY_CS_PIN);
// Переменные энкодера
volatile int8_t encoderValue = 0;
volatile bool buttonPressed = false;
unsigned long lastEncoderTime = 0;

void displayInit() {
    Serial.println("Initializing display...");
    
    u8g2.begin();
    u8g2.setFont(u8g2_font_6x10_tr);
    
    // Настройка пинов энкодера
    pinMode(ENCODER_PIN_A, INPUT_PULLUP);
    pinMode(ENCODER_PIN_B, INPUT_PULLUP);
    pinMode(ENCODER_PIN_BTN, INPUT_PULLUP);
    
    // Настройка зуммера
    pinMode(BEEPER_PIN, OUTPUT);
    digitalWrite(BEEPER_PIN, LOW);
    
    // Приветственное сообщение
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_7x13_tr);
    u8g2.drawStr(10, 20, "UV Exposure");
    u8g2.drawStr(30, 40, "Unit");
    u8g2.sendBuffer();
    
    delay(2000);
    
    Serial.println("Display initialized");
}

void displayUpdate(long position, uint32_t speed, bool isRunning) {
    u8g2.clearBuffer();
    
    // Заголовок
    u8g2.setFont(u8g2_font_5x7_tr);
    u8g2.drawStr(0, 8, "Position:");
    
    // Позиция
    u8g2.setFont(u8g2_font_6x10_tr);
    char posStr[16];
    snprintf(posStr, sizeof(posStr), "%ld", position);
    u8g2.drawStr(0, 20, posStr);
    
    // Скорость
    u8g2.setFont(u8g2_font_5x7_tr);
    u8g2.drawStr(0, 32, "Speed:");
    u8g2.setFont(u8g2_font_6x10_tr);
    char speedStr[16];
    snprintf(speedStr, sizeof(speedStr), "%lu Hz", speed);
    u8g2.drawStr(0, 44, speedStr);
    
    // Статус
    u8g2.setFont(u8g2_font_5x7_tr);
    if (isRunning) {
        u8g2.drawStr(0, 56, "Status: RUNNING");
    } else {
        u8g2.drawStr(0, 56, "Status: STOPPED");
    }
    
    u8g2.sendBuffer();
}

int8_t encoderRead() {
    static uint8_t lastState = 0;
    uint8_t currentState = (digitalRead(ENCODER_PIN_A) << 1) | digitalRead(ENCODER_PIN_B);
    
    if (currentState != lastState) {
        lastEncoderTime = millis();
        lastState = currentState;
        
        // Простая таблица состояний для определения направления
        static const int8_t enc_states[] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};
        static uint8_t tableIdx = 0;
        
        tableIdx = (tableIdx << 2) | currentState;
        int8_t val = enc_states[tableIdx & 0x0F];
        
        if (val != 0) {
            return val;
        }
    }
    
    return 0;
}

bool encoderButtonPressed() {
    static bool lastButtonState = HIGH;
    bool currentButtonState = digitalRead(ENCODER_PIN_BTN);
    
    if (lastButtonState == HIGH && currentButtonState == LOW) {
        delay(50); // Дебаунс
        if (digitalRead(ENCODER_PIN_BTN) == LOW) {
            lastButtonState = currentButtonState;
            return true;
        }
    }
    
    if (currentButtonState == HIGH) {
        lastButtonState = HIGH;
    }
    
    return false;
}

void beeperBeep(uint16_t durationMs) {
    digitalWrite(BEEPER_PIN, HIGH);
    delay(durationMs);
    digitalWrite(BEEPER_PIN, LOW);
}