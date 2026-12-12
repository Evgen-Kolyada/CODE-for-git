#include "web_server.h"
#include "motor_control.h"
#include "config.h"
#include <LittleFS.h>
#include <ESPAsyncWebServer.h>
#include <ArduinoJson.h>

AsyncWebServer server(80);
AsyncWebSocket ws("/ws");

// Обработка WebSocket сообщений
void onWebSocketEvent(AsyncWebSocket *server, AsyncWebSocketClient *client,
                      AwsEventType type, void *arg, uint8_t *data, size_t len) {
    if (type == WS_EVT_DATA) {
        String msg = String((char*)data).substring(0, len);
        Serial.printf("WebSocket message: %s\n", msg.c_str());
        
        // Парсинг JSON
        JsonDocument doc;
        DeserializationError error = deserializeJson(doc, msg);
        
        if (error) {
            Serial.printf("JSON parse error: %s\n", error.c_str());
            return;
        }
        
        const char* cmd = doc["cmd"];
        uint32_t speed = doc["speed"] | DEFAULT_SPEED_HZ;
        long steps = doc["steps"] | DEFAULT_STEPS;
        
        Serial.printf("Command: %s, Speed: %lu, Steps: %ld\n", cmd, speed, steps);
        
        // Выполнение команд
        if (strcmp(cmd, "forward") == 0) {
            motorMoveSteps(steps, speed);
        } else if (strcmp(cmd, "backward") == 0) {
            motorMoveSteps(-steps, speed);
        } else if (strcmp(cmd, "stop") == 0) {
            motorStop();
        } else if (strcmp(cmd, "set_speed") == 0) {
            motorSetSpeed(speed);
        }
        
        // Отправка статуса обратно
        JsonDocument response;
        response["status"] = "ok";
        response["position"] = motorGetCurrentPosition();
        response["speed"] = motorGetSpeed();
        response["running"] = motorIsRunning();
        
        String responseStr;
        serializeJson(response, responseStr);
        client->text(responseStr);
    }
}

void webServerInit() {
    Serial.println("Initializing web server...");
    
    // WebSocket
    ws.onEvent(onWebSocketEvent);
    server.addHandler(&ws);
    
    // Главная страница
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send(LittleFS, "/www/index.html", "text/html");
    });
    
    // REST API для простых запросов
    server.on("/api/status", HTTP_GET, [](AsyncWebServerRequest *request){
        JsonDocument doc;
        doc["position"] = motorGetCurrentPosition();
        doc["speed"] = motorGetSpeed();
        doc["running"] = motorIsRunning();
        
        String response;
        serializeJson(doc, response);
        request->send(200, "application/json", response);
    });
    
    server.on("/api/stop", HTTP_POST, [](AsyncWebServerRequest *request){
        motorStop();
        request->send(200, "application/json", "{\"status\":\"stopped\"}");
    });
    
    // Запуск сервера
    server.begin();
    Serial.println("Web server started");
}

void webServerHandle() {
    ws.cleanupClients();
}