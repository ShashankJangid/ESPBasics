#ifndef ESP_BASICS_WEB_H
#define ESP_BASICS_WEB_H

#include "ESPBasicsPlatform.h"

#if ESP_BASICS_HAS_WIFI

namespace ESPBasicsWeb {
String escapeJson(const String& input);
String escapeHtml(const String& input);
void enableCORS(ESPBasicsWebServer& server, const char* origin = "*");
void sendJson(ESPBasicsWebServer& server, int code, const String& json);
String getArg(ESPBasicsWebServer& server, const char* name, const String& defaultVal = "");
void addHealthRoute(ESPBasicsWebServer& server, const char* path = "/health");
}

#endif

#endif
