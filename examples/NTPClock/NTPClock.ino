#include <ESPBasics.h>

ESPBasicsWiFi wifi;
ESPBasicsTimer timer;
bool ntpStarted = false;

void setup() {
  Serial.begin(115200);
  wifi.onConnect([]() {
    if (!ntpStarted) {
      ESPBasicsNTP::begin("IST-5:30");
      ntpStarted = true;
    }
  });
  wifi.begin("ESPBasics-NTP");

  timer.every(5000, []() {
    if (ESPBasicsNTP::isSynced()) {
      ESPBasicsLog::info("NTP", "Time: %s", ESPBasicsNTP::formatted().c_str());
    } else {
      ESPBasicsLog::info("NTP", "Waiting for sync...");
    }
  });
}

void loop() {
  wifi.loop();
  timer.update();
}
