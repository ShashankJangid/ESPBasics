#ifndef ESP_BASICS_PLATFORM_H
#define ESP_BASICS_PLATFORM_H

#include <Arduino.h>

#if defined(ESP32)
  #define ESP_BASICS_ESP32 1
  #define ESP_BASICS_ESP8266 0
  #if __has_include(<soc/soc_caps.h>)
    #include <soc/soc_caps.h>
  #endif
  #if defined(CONFIG_IDF_TARGET_ESP32H2) || defined(CONFIG_IDF_TARGET_ESP32P4)
    #define ESP_BASICS_HAS_WIFI 0
  #elif defined(SOC_WIFI_SUPPORTED)
    #define ESP_BASICS_HAS_WIFI SOC_WIFI_SUPPORTED
  #elif defined(CONFIG_SOC_WIFI_SUPPORTED)
    #define ESP_BASICS_HAS_WIFI CONFIG_SOC_WIFI_SUPPORTED
  #else
    #define ESP_BASICS_HAS_WIFI 1
  #endif
  #if ESP_BASICS_HAS_WIFI
    #include <WebServer.h>
    using ESPBasicsWebServer = WebServer;
  #endif
#elif defined(ESP8266)
  #define ESP_BASICS_ESP32 0
  #define ESP_BASICS_ESP8266 1
  #define ESP_BASICS_HAS_WIFI 1
  #include <ESP8266WebServer.h>
  using ESPBasicsWebServer = ESP8266WebServer;
#else
  #error "ESPBasics only supports ESP32 and ESP8266 architectures."
#endif

#endif
