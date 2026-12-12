#pragma once

#include <Arduino.h>

// Инициализация Wi-Fi
void wifiInit();

// Получение IP адреса
String wifiGetIPAddress();

// Проверка подключения
bool wifiIsConnected();