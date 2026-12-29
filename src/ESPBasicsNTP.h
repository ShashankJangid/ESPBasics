#ifndef ESP_BASICS_NTP_H
#define ESP_BASICS_NTP_H

#include "ESPBasicsPlatform.h"

#if ESP_BASICS_HAS_WIFI

#include <time.h>

namespace ESPBasicsNTP {
void begin(const char* tz = "UTC0",
           const char* server1 = "pool.ntp.org",
           const char* server2 = "time.nist.gov",
           const char* server3 = nullptr);
void beginOffset(int32_t gmtOffsetSec,
                 int32_t daylightOffsetSec = 0,
                 const char* server1 = "pool.ntp.org",
                 const char* server2 = "time.nist.gov");
bool isSynced();
time_t epoch();
String formatted(const char* fmt = "%Y-%m-%d %H:%M:%S");
String iso8601();
int hour();
int minute();
int second();
}

#endif

#endif
