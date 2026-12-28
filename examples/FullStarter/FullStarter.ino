#include <ESPBasics.h>

#ifdef LED_BUILTIN
const uint8_t STATUS_LED_PIN = LED_BUILTIN;
#else
const uint8_t STATUS_LED_PIN = 2;
#endif

ESPBasicsWiFi wifi;
ESPBasicsOTA ota;
ESPBasicsStorage store;
ESPBasicsTimer timer;
ESPBasicsLed led(STATUS_LED_PIN, true);
ESPBasicsWebServer server(80);
bool servicesReady = false;

void startServices() {
  if (servicesReady) return;
  ESPBasicsWeb::addHealthRoute(server);
  server.on("/info", HTTP_GET, []() {
    ESPBasicsWeb::enableCORS(server);
    String json = "{\"id\":\"";
    json += ESPBasicsWeb::escapeJson(ESPBasicsSystem::chipId());
    json += "\",\"uptime\":\"";
    json += ESPBasicsSystem::uptimeString();
    json += "\"}";
    ESPBasicsWeb::sendJson(server, 200, json);
  });
  ota.attachWebUpdate(server, "/update");
  ota.begin("espbasics-starter");
  server.begin();
  servicesReady = true;
  led.blink(100, 1900);
}

void setup() {
  Serial.begin(115200);
  led.begin();
  store.begin("starter", false);

  wifi.addParam("node", "Node Name", "sensor-1");
  wifi.onConnect(startServices);
  wifi.begin("ESPBasics-Setup");

  timer.every(10000, []() {
    ESPBasicsLog::info("APP", "Heap=%lu Uptime=%s",
                       static_cast<unsigned long>(ESPBasicsSystem::freeHeap()),
                       ESPBasicsSystem::uptimeString().c_str());
  });
}

void loop() {
  wifi.loop();
  timer.update();
  led.update();
  if (servicesReady) {
    ota.loop();
    server.handleClient();
  }
}
