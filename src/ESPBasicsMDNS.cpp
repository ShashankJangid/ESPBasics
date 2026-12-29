#include "ESPBasicsMDNS.h"

#if ESP_BASICS_HAS_WIFI

#include "ESPBasicsLog.h"

#if ESP_BASICS_ESP32
  #include <ESPmDNS.h>
#else
  #include <ESP8266mDNS.h>
#endif

namespace {
bool g_running = false;
}

namespace ESPBasicsMDNS {

bool begin(const char* hostname) {
  if (!hostname || !*hostname) return false;
  if (g_running) end();

  g_running = MDNS.begin(hostname);
  if (g_running) {
    ESPBasicsLog::info("MDNS", "Started at http://%s.local", hostname);
  } else {
    ESPBasicsLog::error("MDNS", "Failed to start for '%s'", hostname);
  }
  return g_running;
}

void addService(const char* service, const char* proto, uint16_t port) {
  if (!g_running || !service || !proto) return;
  MDNS.addService(service, proto, port);
}

void addServiceTxt(const char* service, const char* proto, const char* key, const char* value) {
  if (!g_running || !service || !proto || !key || !value) return;
  MDNS.addServiceTxt(service, proto, key, value);
}

void loop() {
#if ESP_BASICS_ESP8266
  if (g_running) {
    MDNS.update();
  }
#endif
}

void end() {
  if (!g_running) return;
  MDNS.end();
  g_running = false;
}

bool isRunning() {
  return g_running;
}

}

#endif
