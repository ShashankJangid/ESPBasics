#include "ESPBasicsSystem.h"
#include <stdio.h>

#if ESP_BASICS_ESP32
  #include <esp_sleep.h>
  #include <esp_system.h>
  #if ESP_BASICS_HAS_WIFI
    #include <WiFi.h>
  #endif
#elif ESP_BASICS_ESP8266
  #include <ESP8266WiFi.h>
#endif

namespace ESPBasicsSystem {

String chipModel() {
#if ESP_BASICS_ESP32
  return String(ESP.getChipModel());
#else
  return String("ESP8266");
#endif
}

String chipId() {
  char buf[17];
#if ESP_BASICS_ESP32
  uint64_t mac = ESP.getEfuseMac();
  snprintf(buf, sizeof(buf), "%04X%08X", static_cast<unsigned int>(mac >> 32), static_cast<unsigned int>(mac & 0xFFFFFFFFU));
#else
  snprintf(buf, sizeof(buf), "%08X", static_cast<unsigned int>(ESP.getChipId()));
#endif
  return String(buf);
}

uint32_t flashSize() {
  return ESP.getFlashChipSize();
}

uint32_t freeHeap() {
  return ESP.getFreeHeap();
}

int32_t rssi() {
#if ESP_BASICS_HAS_WIFI
  return WiFi.status() == WL_CONNECTED ? WiFi.RSSI() : 0;
#else
  return 0;
#endif
}

uint32_t uptimeSeconds() {
  return millis() / 1000UL;
}

String uptimeString() {
  uint32_t s = uptimeSeconds();
  uint32_t d = s / 86400UL;
  s %= 86400UL;
  uint32_t h = s / 3600UL;
  s %= 3600UL;
  uint32_t m = s / 60UL;
  s %= 60UL;

  char buf[32];
  if (d > 0) {
    snprintf(buf, sizeof(buf), "%lud %02lu:%02lu:%02lu", static_cast<unsigned long>(d), static_cast<unsigned long>(h), static_cast<unsigned long>(m), static_cast<unsigned long>(s));
  } else {
    snprintf(buf, sizeof(buf), "%02lu:%02lu:%02lu", static_cast<unsigned long>(h), static_cast<unsigned long>(m), static_cast<unsigned long>(s));
  }
  return String(buf);
}

String resetReason() {
#if ESP_BASICS_ESP32
  switch (esp_reset_reason()) {
    case ESP_RST_POWERON:  return "POWERON";
    case ESP_RST_EXT:      return "EXT";
    case ESP_RST_SW:       return "SW";
    case ESP_RST_PANIC:    return "PANIC";
    case ESP_RST_INT_WDT:  return "INT_WDT";
    case ESP_RST_TASK_WDT: return "TASK_WDT";
    case ESP_RST_WDT:      return "WDT";
    case ESP_RST_DEEPSLEEP:return "DEEPSLEEP";
    case ESP_RST_BROWNOUT: return "BROWNOUT";
    case ESP_RST_SDIO:     return "SDIO";
    default:               return "UNKNOWN";
  }
#else
  return ESP.getResetReason();
#endif
}

void restart() {
  ESP.restart();
}

void deepSleepSeconds(uint32_t seconds) {
  uint64_t us = static_cast<uint64_t>(seconds) * 1000000ULL;
#if ESP_BASICS_ESP32
  esp_deep_sleep(us);
#else
  ESP.deepSleep(us);
#endif
}

}
