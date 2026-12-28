#ifndef ESP_BASICS_OTA_H
#define ESP_BASICS_OTA_H

#include "ESPBasicsPlatform.h"

#if ESP_BASICS_HAS_WIFI

#include <functional>

class ESPBasicsOTA {
public:
  void begin(const char* hostname, const char* password = nullptr);
  void loop();
  void onProgress(std::function<void(uint8_t)> cb);
  void onError(std::function<void(const char*)> cb);
  void attachWebUpdate(ESPBasicsWebServer& server,
                       const char* path = "/update",
                       const char* user = nullptr,
                       const char* pass = nullptr);

private:
  bool _started = false;
  bool _uploadOk = false;
  bool _updateStarted = false;
  String _webUser;
  String _webPass;
  std::function<void(uint8_t)> _onProgress;
  std::function<void(const char*)> _onError;
};

#endif

#endif
