#include "ESPBasicsOTA.h"

#if ESP_BASICS_HAS_WIFI

#include "ESPBasicsLog.h"
#include <ArduinoOTA.h>

#if ESP_BASICS_ESP32
  #include <Update.h>
#else
  #include <Updater.h>
#endif

namespace {
const char OTA_HTML[] PROGMEM = R"rawliteral(<!doctype html><html><head><meta name="viewport" content="width=device-width,initial-scale=1"><title>Firmware Update</title><style>body{font-family:system-ui,sans-serif;max-width:420px;margin:2rem auto;padding:0 1rem;background:#111;color:#eee}form{background:#1c1c1c;padding:1.25rem;border-radius:10px}input,button{width:100%;margin-top:.75rem;padding:.6rem;box-sizing:border-box;border-radius:6px;border:1px solid #333;background:#222;color:#eee}button{background:#2563eb;border:0;font-weight:600;cursor:pointer}</style></head><body><h2>Firmware Update</h2><form method="POST" action="" enctype="multipart/form-data"><input type="file" name="firmware" accept=".bin" required><button type="submit">Upload &amp; Flash</button></form></body></html>)rawliteral";
}

void ESPBasicsOTA::onProgress(std::function<void(uint8_t)> cb) {
  _onProgress = std::move(cb);
}

void ESPBasicsOTA::onError(std::function<void(const char*)> cb) {
  _onError = std::move(cb);
}

void ESPBasicsOTA::begin(const char* hostname, const char* password) {
  if (hostname && *hostname) {
    ArduinoOTA.setHostname(hostname);
  }
  if (password && *password) {
    ArduinoOTA.setPassword(password);
  }

  ArduinoOTA.onStart([]() {
    ESPBasicsLog::info("OTA", "Update started");
  });

  ArduinoOTA.onEnd([]() {
    ESPBasicsLog::info("OTA", "Update finished");
  });

  ArduinoOTA.onProgress([this](unsigned int progress, unsigned int total) {
    if (total == 0) return;
    uint8_t pct = static_cast<uint8_t>((static_cast<uint64_t>(progress) * 100ULL) / total);
    if (_onProgress) _onProgress(pct);
  });

  ArduinoOTA.onError([this](ota_error_t error) {
    const char* msg = "unknown";
    switch (error) {
      case OTA_AUTH_ERROR:    msg = "auth failed"; break;
      case OTA_BEGIN_ERROR:   msg = "begin failed"; break;
      case OTA_CONNECT_ERROR: msg = "connect failed"; break;
      case OTA_RECEIVE_ERROR: msg = "receive failed"; break;
      case OTA_END_ERROR:     msg = "end failed"; break;
      default: break;
    }
    ESPBasicsLog::error("OTA", "Error: %s", msg);
    if (_onError) _onError(msg);
  });

  ArduinoOTA.begin();
  _started = true;
  ESPBasicsLog::info("OTA", "Ready");
}

void ESPBasicsOTA::loop() {
  if (_started) {
    ArduinoOTA.handle();
  }
}

void ESPBasicsOTA::attachWebUpdate(ESPBasicsWebServer& server, const char* path, const char* user, const char* pass) {
  const char* route = (path && *path) ? path : "/update";
  _webUser = user ? String(user) : String("");
  _webPass = pass ? String(pass) : String("");

  server.on(route, HTTP_GET, [this, &server]() {
    if ((_webUser.length() || _webPass.length()) &&
        !server.authenticate(_webUser.c_str(), _webPass.c_str())) {
      return server.requestAuthentication();
    }
    server.send_P(200, "text/html", OTA_HTML);
  });

  server.on(
    route,
    HTTP_POST,
    [this, &server]() {
      if ((_webUser.length() || _webPass.length()) &&
          !server.authenticate(_webUser.c_str(), _webPass.c_str())) {
        return server.requestAuthentication();
      }
      server.sendHeader("Connection", "close");
      server.send(_uploadOk ? 200 : 500, "text/plain", _uploadOk ? "Update OK. Rebooting..." : "Update failed");
      if (_uploadOk) {
        delay(300);
        ESP.restart();
      }
    },
    [this, &server]() {
      if ((_webUser.length() || _webPass.length()) &&
          !server.authenticate(_webUser.c_str(), _webPass.c_str())) {
        return;
      }

      HTTPUpload& upload = server.upload();
      if (upload.status == UPLOAD_FILE_START) {
        _uploadOk = false;
        _updateStarted = false;
        ESPBasicsLog::info("OTA", "Web upload: %s", upload.filename.c_str());
#if ESP_BASICS_ESP32
        _updateStarted = Update.begin(UPDATE_SIZE_UNKNOWN);
        if (!_updateStarted && _onError) _onError("begin failed");
#else
        uint32_t freeSpace = ESP.getFreeSketchSpace();
        if (freeSpace <= 0x1000) {
          if (_onError) _onError("insufficient space");
          return;
        }
        uint32_t maxSketchSpace = (freeSpace - 0x1000) & 0xFFFFF000;
        _updateStarted = Update.begin(maxSketchSpace);
        if (!_updateStarted && _onError) _onError("begin failed");
#endif
      } else if (upload.status == UPLOAD_FILE_WRITE) {
        if (!_updateStarted) return;
        if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) {
          _updateStarted = false;
#if ESP_BASICS_ESP32
          Update.abort();
#else
          Update.end(false);
#endif
          if (_onError) _onError("write failed");
        }
      } else if (upload.status == UPLOAD_FILE_END) {
        if (!_updateStarted) return;
        _updateStarted = false;
        if (Update.end(true)) {
          _uploadOk = true;
          ESPBasicsLog::info("OTA", "Web upload complete (%u bytes)", static_cast<unsigned int>(upload.totalSize));
        } else {
          if (_onError) _onError("end failed");
        }
      } else if (upload.status == UPLOAD_FILE_ABORTED) {
        if (_updateStarted) {
          _updateStarted = false;
#if ESP_BASICS_ESP32
          Update.abort();
#else
          Update.end(false);
#endif
        }
        _uploadOk = false;
        if (_onError) _onError("aborted");
      }
    }
  );
}

#endif
