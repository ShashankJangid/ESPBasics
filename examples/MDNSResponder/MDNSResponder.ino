#include <ESPBasics.h>

ESPBasicsWiFi wifi;
ESPBasicsWebServer server(80);
bool started = false;

void startServices() {
  if (started) return;
  ESPBasicsWeb::addHealthRoute(server);
  if (ESPBasicsMDNS::begin("espbasics")) {
    ESPBasicsMDNS::addService("http", "tcp", 80);
    ESPBasicsMDNS::addServiceTxt("http", "tcp", "lib", "ESPBasics");
  }
  server.begin();
  started = true;
}

void stopServices() {
  if (!started) return;
  server.stop();
  ESPBasicsMDNS::end();
  started = false;
}

void setup() {
  Serial.begin(115200);
  wifi.onConnect(startServices);
  wifi.onDisconnect(stopServices);
  wifi.begin("ESPBasics-mDNS");
}

void loop() {
  wifi.loop();
  if (started && !wifi.isPortalActive()) {
    ESPBasicsMDNS::loop();
    server.handleClient();
  }
}
