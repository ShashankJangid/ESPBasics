#include "ESPBasicsNTP.h"

#if ESP_BASICS_HAS_WIFI

#include "ESPBasicsLog.h"

namespace {
constexpr time_t MIN_VALID_EPOCH = 1600000000;

bool currentLocalTime(struct tm& out) {
  time_t now = time(nullptr);
  if (now < MIN_VALID_EPOCH) return false;
  return localtime_r(&now, &out) != nullptr;
}
}

namespace ESPBasicsNTP {

void begin(const char* tz, const char* server1, const char* server2, const char* server3) {
  const char* zone = (tz && *tz) ? tz : "UTC0";
  const char* s1 = (server1 && *server1) ? server1 : "pool.ntp.org";
#if ESP_BASICS_ESP32
  configTzTime(zone, s1, server2, server3);
#else
  configTime(zone, s1, server2, server3);
#endif
  ESPBasicsLog::info("NTP", "Configured TZ=%s", zone);
}

void beginOffset(int32_t gmtOffsetSec, int32_t daylightOffsetSec, const char* server1, const char* server2) {
  const char* s1 = (server1 && *server1) ? server1 : "pool.ntp.org";
  configTime(gmtOffsetSec, daylightOffsetSec, s1, server2);
  ESPBasicsLog::info("NTP", "Configured offset=%lds dst=%lds", static_cast<long>(gmtOffsetSec), static_cast<long>(daylightOffsetSec));
}

bool isSynced() {
  return time(nullptr) >= MIN_VALID_EPOCH;
}

time_t epoch() {
  return time(nullptr);
}

String formatted(const char* fmt) {
  struct tm t;
  if (!currentLocalTime(t)) return "";
  char buf[64];
  if (strftime(buf, sizeof(buf), (fmt && *fmt) ? fmt : "%Y-%m-%d %H:%M:%S", &t) == 0) {
    return "";
  }
  return String(buf);
}

String iso8601() {
  return formatted("%Y-%m-%dT%H:%M:%S%z");
}

int hour() {
  struct tm t;
  return currentLocalTime(t) ? t.tm_hour : -1;
}

int minute() {
  struct tm t;
  return currentLocalTime(t) ? t.tm_min : -1;
}

int second() {
  struct tm t;
  return currentLocalTime(t) ? t.tm_sec : -1;
}

}

#endif
