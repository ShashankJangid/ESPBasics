#include "ESPBasicsLog.h"
#include <stdarg.h>
#include <stdio.h>

namespace {
Print* g_out = &Serial;
ESPBasicsLogLevel g_level = ESPBasicsLogLevel::INFO;
bool g_showTimestamp = true;

const char* levelLabel(ESPBasicsLogLevel level) {
  switch (level) {
    case ESPBasicsLogLevel::ERROR: return "ERR";
    case ESPBasicsLogLevel::WARN:  return "WRN";
    case ESPBasicsLogLevel::INFO:  return "INF";
    case ESPBasicsLogLevel::DEBUG: return "DBG";
    default: return "OFF";
  }
}

void writeLog(ESPBasicsLogLevel level, const char* tag, const char* fmt, va_list args) {
  if (!g_out || !fmt || static_cast<uint8_t>(level) > static_cast<uint8_t>(g_level)) {
    return;
  }

  char buf[256];
  vsnprintf(buf, sizeof(buf), fmt, args);

  if (g_showTimestamp) {
    g_out->printf("[%lu][%s][%s] %s\n", static_cast<unsigned long>(millis()), levelLabel(level), tag ? tag : "APP", buf);
  } else {
    g_out->printf("[%s][%s] %s\n", levelLabel(level), tag ? tag : "APP", buf);
  }
}
}

namespace ESPBasicsLog {

void begin(Print& out) {
  g_out = &out;
}

void setLevel(ESPBasicsLogLevel level) {
  g_level = level;
}

ESPBasicsLogLevel getLevel() {
  return g_level;
}

void setShowTimestamp(bool enabled) {
  g_showTimestamp = enabled;
}

void error(const char* tag, const char* fmt, ...) {
  va_list args;
  va_start(args, fmt);
  writeLog(ESPBasicsLogLevel::ERROR, tag, fmt, args);
  va_end(args);
}

void warn(const char* tag, const char* fmt, ...) {
  va_list args;
  va_start(args, fmt);
  writeLog(ESPBasicsLogLevel::WARN, tag, fmt, args);
  va_end(args);
}

void info(const char* tag, const char* fmt, ...) {
  va_list args;
  va_start(args, fmt);
  writeLog(ESPBasicsLogLevel::INFO, tag, fmt, args);
  va_end(args);
}

void debug(const char* tag, const char* fmt, ...) {
  va_list args;
  va_start(args, fmt);
  writeLog(ESPBasicsLogLevel::DEBUG, tag, fmt, args);
  va_end(args);
}

}
