#include <LittleFS.h>
#include <IRremote.hpp>
#include <WebServer.h>
#include <WiFi.h>
#include <ArduinoOTA.h>

const char* ssid = "Famferber";
const char* password = "12943781k";
WebServer server(80);
void setup() {

  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.waitForConnectResult() != WL_CONNECTED) {
    delay(5000);
    ESP.restart();
  }
  ArduinoOTA.setHostname("ARCA-ESP32");
  ArduinoOTA.onStart([]() {
    Serial.println("Iniciando OTA...");
  });

  ArduinoOTA.onEnd([]() {
    Serial.println("\nOTA finalizado");
  });

  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
    Serial.printf("Progreso: %u%%\r", (progress * 100) / total);
  });

  ArduinoOTA.onError([](ota_error_t error) {
    Serial.printf("Error OTA [%u]\n", error);
  });
  ArduinoOTA.begin();

  Serial.println(WiFi.localIP());
  if (!LITTLEFS.begin(true)) {
        Serial.println("Error montando LittleFS");
        return;
    }
    Serial.println("LittleFS montado correctamente");
    server.serveStatic("/", LITTLEFS, "/index.html");
    server.serveStatic("/style.css", LITTLEFS, "/style.css");
    server.serveStatic("/script.js", LITTLEFS, "/script.js");
    server.begin();
}

void loop() {
  ArduinoOTA.handle();
  server.handleClient();
}
