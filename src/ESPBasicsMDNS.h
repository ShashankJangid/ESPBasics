#ifndef ESP_BASICS_MDNS_H
#define ESP_BASICS_MDNS_H

#include "ESPBasicsPlatform.h"

#if ESP_BASICS_HAS_WIFI

namespace ESPBasicsMDNS {
bool begin(const char* hostname);
void addService(const char* service, const char* proto, uint16_t port);
void addServiceTxt(const char* service, const char* proto, const char* key, const char* value);
void loop();
void end();
bool isRunning();
}

#endif

#endif
