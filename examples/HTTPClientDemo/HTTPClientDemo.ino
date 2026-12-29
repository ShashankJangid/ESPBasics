#include <ESPBasics.h>

ESPBasicsWiFi wifi;
bool fetched = false;

void setup() {
  Serial.begin(115200);
  wifi.onConnect([]() {
    if (fetched) return;
    fetched = true;

    ESPBasicsHttpResponse res = ESPBasicsHTTP::get("http://example.com/");
    if (res.ok()) {
      ESPBasicsLog::info("HTTP", "Status %d (%u bytes)", res.status, static_cast<unsigned int>(res.body.length()));
    } else {
      ESPBasicsLog::warn("HTTP", "Request failed, status=%d", res.status);
    }
  });
  wifi.begin("ESPBasics-HTTP");
}

void loop() {
  wifi.loop();
}
