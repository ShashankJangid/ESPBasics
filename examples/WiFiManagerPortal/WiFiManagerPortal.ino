#include <ESPBasics.h>

ESPBasicsWiFi wifi;

void setup() {
  Serial.begin(115200);
  ESPBasicsLog::setLevel(ESPBasicsLogLevel::INFO);

  wifi.setHostname("espbasics-node");
  wifi.addParam("device_name", "Device Name", "Living Room Sensor");
  wifi.onConnect([]() {
    ESPBasicsLog::info("APP", "Device name: %s", wifi.getParam("device_name").c_str());
  });

  wifi.begin("ESPBasics-Setup");
}

void loop() {
  wifi.loop();
}
