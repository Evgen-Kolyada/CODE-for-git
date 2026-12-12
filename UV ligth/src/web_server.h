#pragma once

#include <Arduino.h>

// Инициализация веб-сервера
void webServerInit();

// Обработка WebSocket событий (вызывается в loop)
void webServerHandle();