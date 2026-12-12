#include "wifi_manager.h"
#include "config.h"
#include <WiFi.h>

String ipAddress = "";

void wifiInit() {
    Serial.println("Initializing Wi-Fi...");
    
    if (USE_WIFI_AP_MODE) {
        // Режим точки доступа
        WiFi.mode(WIFI_AP);
        WiFi.softAP(WIFI_SSID, WIFI_PASSWORD);
        ipAddress = WiFi.softAPIP().toString();
        Serial.printf("Access Point started: %s\n", WIFI_SSID);
        Serial.printf("IP Address: %s\n", ipAddress.c_str());
    } else {
        // Режим клиента
        WiFi.mode(WIFI_STA);
        WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
        
        Serial.printf("Connecting to %s", WIFI_SSID);
        int attempts = 0;
        while (WiFi.status() != WL_CONNECTED && attempts < 30) {
            delay(500);
            Serial.print(".");
            attempts++;
        }
        
        if (WiFi.status() == WL_CONNECTED) {
            ipAddress = WiFi.localIP().toString();
            Serial.printf("\nConnected! IP: %s\n", ipAddress.c_str());
        } else {
            Serial.println("\nFailed to connect!");
        }
    }
}

String wifiGetIPAddress() {
    return ipAddress;
}

bool wifiIsConnected() {
    if (USE_WIFI_AP_MODE) {
        return WiFi.softAPgetStationNum() > 0 || true;  // AP всегда "подключен"
    } else {
        return WiFi.status() == WL_CONNECTED;
    }
}