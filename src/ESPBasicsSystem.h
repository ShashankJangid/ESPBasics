#ifndef ESP_BASICS_SYSTEM_H
#define ESP_BASICS_SYSTEM_H

#include "ESPBasicsPlatform.h"

namespace ESPBasicsSystem {
String chipModel();
String chipId();
uint32_t flashSize();
uint32_t freeHeap();
int32_t rssi();
uint32_t uptimeSeconds();
String uptimeString();
String resetReason();
void restart();
void deepSleepSeconds(uint32_t seconds);
}

#endif
