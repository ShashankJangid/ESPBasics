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

void stopServices() {
  if (!servicesReady) return;
  server.stop();
  servicesReady = false;
}

void setup() {
  Serial.begin(115200);
  led.begin();
  if (store.begin("starter", false)) {
    int32_t boots = store.getInt("boots", 0) + 1;
    store.setInt("boots", boots);
    ESPBasicsLog::info("APP", "Boot #%ld", static_cast<long>(boots));
  }

  wifi.addParam("node", "Node Name", "sensor-1");
  wifi.onConnect(startServices);
  wifi.onDisconnect(stopServices);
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
  if (servicesReady && !wifi.isPortalActive()) {
    ota.loop();
    server.handleClient();
  }
}
