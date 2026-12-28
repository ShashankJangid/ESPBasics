#ifndef ESP_BASICS_LOG_H
#define ESP_BASICS_LOG_H

#include "ESPBasicsPlatform.h"

enum class ESPBasicsLogLevel : uint8_t {
  NONE = 0,
  ERROR = 1,
  WARN = 2,
  INFO = 3,
  DEBUG = 4
};

namespace ESPBasicsLog {
void begin(Print& out = Serial);
void setLevel(ESPBasicsLogLevel level);
ESPBasicsLogLevel getLevel();
void setShowTimestamp(bool enabled);

void error(const char* tag, const char* fmt, ...);
void warn(const char* tag, const char* fmt, ...);
void info(const char* tag, const char* fmt, ...);
void debug(const char* tag, const char* fmt, ...);
}

#endif
