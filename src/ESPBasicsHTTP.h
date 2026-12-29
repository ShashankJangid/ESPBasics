#ifndef ESP_BASICS_HTTP_H
#define ESP_BASICS_HTTP_H

#include "ESPBasicsPlatform.h"

#if ESP_BASICS_HAS_WIFI

struct ESPBasicsHttpResponse {
  int status = 0;
  String body;
  bool ok() const { return status >= 200 && status < 300; }
};

namespace ESPBasicsHTTP {
ESPBasicsHttpResponse get(const String& url,
                          uint16_t timeoutMs = 8000,
                          const char* bearerToken = nullptr);
ESPBasicsHttpResponse postJson(const String& url,
                               const String& jsonBody,
                               uint16_t timeoutMs = 8000,
                               const char* bearerToken = nullptr);
ESPBasicsHttpResponse postForm(const String& url,
                               const String& formBody,
                               uint16_t timeoutMs = 8000,
                               const char* bearerToken = nullptr);
}

#endif

#endif
