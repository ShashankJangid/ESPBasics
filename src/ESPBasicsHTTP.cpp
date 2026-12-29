#include "ESPBasicsHTTP.h"

#if ESP_BASICS_HAS_WIFI

#include <WiFiClient.h>

#if ESP_BASICS_ESP32
  #include <HTTPClient.h>
  #include <WiFi.h>
#else
  #include <ESP8266HTTPClient.h>
  #include <ESP8266WiFi.h>
#endif

namespace {
ESPBasicsHttpResponse sendRequest(const String& url,
                                  const char* method,
                                  const char* contentType,
                                  const String& body,
                                  uint16_t timeoutMs,
                                  const char* bearerToken) {
  ESPBasicsHttpResponse res;
  if (WiFi.status() != WL_CONNECTED || !url.length()) {
    return res;
  }

  WiFiClient client;
  HTTPClient http;
  if (!http.begin(client, url)) {
    return res;
  }

  http.setTimeout(timeoutMs);
  if (contentType && *contentType) {
    http.addHeader("Content-Type", contentType);
  }
  if (bearerToken && *bearerToken) {
    http.addHeader("Authorization", String("Bearer ") + bearerToken);
  }

  if (strcmp(method, "POST") == 0) {
    res.status = http.POST(body);
  } else {
    res.status = http.GET();
  }

  if (res.status > 0) {
    res.body = http.getString();
  }
  http.end();
  return res;
}
}

namespace ESPBasicsHTTP {

ESPBasicsHttpResponse get(const String& url, uint16_t timeoutMs, const char* bearerToken) {
  return sendRequest(url, "GET", nullptr, "", timeoutMs, bearerToken);
}

ESPBasicsHttpResponse postJson(const String& url, const String& jsonBody, uint16_t timeoutMs, const char* bearerToken) {
  return sendRequest(url, "POST", "application/json", jsonBody, timeoutMs, bearerToken);
}

ESPBasicsHttpResponse postForm(const String& url, const String& formBody, uint16_t timeoutMs, const char* bearerToken) {
  return sendRequest(url, "POST", "application/x-www-form-urlencoded", formBody, timeoutMs, bearerToken);
}

}

#endif
