#include "config.h"
#include <TMCStepper.h>

#define R_SENSE 0.11f

// Если используете UART
#ifdef TMC2209_RX_PIN
TMC2209Stepper driver(&Serial2, R_SENSE, 0x00);

void tmcDriverInit() {
    Serial2.begin(115200, SERIAL_8N1, TMC2209_RX_PIN, TMC2209_TX_PIN);
    delay(100);
    
    driver.begin();
    
    // Настройка тока для 17HE15-1504S
    driver.rms_current(1200);  // 1.2А (с запасом от 1.5А макс)
    driver.microsteps(16);     // 16 микрошагов
    driver.en_spreadCycle(false);  // StealthChop (тихий)
    driver.pwm_autoscale(true);
    driver.pwm_grad(1);
    driver.pwm_lim(12);
    
    driver.toff(255);
    
    Serial.println("TMC2209 configured via UART");
    Serial.printf("Current: 1.2A RMS, Microsteps: 16\n");
}

void tmcSetCurrent(uint16_t current_mA) {
    if (current_mA > 1500) current_mA = 1500;  // Защита
    driver.rms_current(current_mA);
    Serial.printf("TMC2209 current set to %d mA\n", current_mA);
}
#endif