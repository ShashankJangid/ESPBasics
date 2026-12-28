#include <ESPBasics.h>

void setup() {
  Serial.begin(115200);
  delay(200);

  ESPBasicsLog::info("SYS", "Model: %s", ESPBasicsSystem::chipModel().c_str());
  ESPBasicsLog::info("SYS", "Chip ID: %s", ESPBasicsSystem::chipId().c_str());
  ESPBasicsLog::info("SYS", "Flash: %lu bytes", static_cast<unsigned long>(ESPBasicsSystem::flashSize()));
  ESPBasicsLog::info("SYS", "Free heap: %lu bytes", static_cast<unsigned long>(ESPBasicsSystem::freeHeap()));
  ESPBasicsLog::info("SYS", "Reset reason: %s", ESPBasicsSystem::resetReason().c_str());
}

void loop() {
  ESPBasicsLog::info("SYS", "Uptime: %s", ESPBasicsSystem::uptimeString().c_str());
  delay(5000);
}
