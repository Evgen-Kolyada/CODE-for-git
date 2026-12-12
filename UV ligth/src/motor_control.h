#pragma once

#include <Arduino.h>
#include "config.h"

// Инициализация мотора
void motorInit();

// Управление движением
void motorMoveSteps(long steps, uint32_t speedHz = DEFAULT_SPEED_HZ);
void motorMoveForward(uint32_t speedHz = DEFAULT_SPEED_HZ);
void motorMoveBackward(uint32_t speedHz = DEFAULT_SPEED_HZ);
void motorStop();

// Статус
bool motorIsRunning();
long motorGetCurrentPosition();
void motorSetCurrentPosition(long pos);

// Скорость
void motorSetSpeed(uint32_t speedHz);
uint32_t motorGetSpeed();