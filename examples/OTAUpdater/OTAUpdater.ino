#include <ESPBasics.h>

ESPBasicsWiFi wifi;
ESPBasicsOTA ota;
ESPBasicsWebServer server(80);
bool serverStarted = false;

void startServer() {
  if (serverStarted) return;
  ESPBasicsWeb::addHealthRoute(server);
  ota.attachWebUpdate(server, "/update");
  ota.begin("espbasics-ota");
  server.begin();
  serverStarted = true;
}

void stopServer() {
  if (!serverStarted) return;
  server.stop();
  serverStarted = false;
}

void setup() {
  Serial.begin(115200);
  wifi.onConnect(startServer);
  wifi.onDisconnect(stopServer);
  wifi.begin("ESPBasics-OTA");
}

void loop() {
  wifi.loop();
  if (serverStarted && !wifi.isPortalActive()) {
    ota.loop();
    server.handleClient();
  }
}
