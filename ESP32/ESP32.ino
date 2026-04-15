#include <SPIFFS.h>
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

  Serial.println("OTA listo");
  Serial.println(WiFi.localIP());
  if (!SPIFFS.begin(true)) {
        Serial.println("Error montando SPIFFS");
        return;
    }

    Serial.println("SPIFFS montado correctamente");
    server.serveStatic("/", SPIFFS, "/index.html");
    server.serveStatic("/style.css", SPIFFS, "/style.css");
    server.serveStatic("/script.js", SPIFFS, "/script.js");

    server.begin();
}

void loop() {
  ArduinoOTA.handle();
  server.handleClient();
}
