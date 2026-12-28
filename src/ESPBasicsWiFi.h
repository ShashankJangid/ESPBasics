#ifndef ESP_BASICS_WIFI_H
#define ESP_BASICS_WIFI_H

#include "ESPBasicsPlatform.h"

#if ESP_BASICS_HAS_WIFI

#include "ESPBasicsStorage.h"
#include <DNSServer.h>
#include <functional>
#include <memory>
#include <vector>

class ESPBasicsWiFi {
public:
  void setTimeout(uint32_t ms);
  void setPortalTimeout(uint32_t ms);
  void setRetryInterval(uint32_t ms);
  void setHostname(const char* name);
  void setFallbackCredentials(const char* ssid, const char* password);

  void addParam(const char* key, const char* label, const char* defaultVal = "");
  String getParam(const char* key);

  bool begin(const char* apName, const char* apPassword = nullptr);
  void loop();

  bool isConnected() const;
  bool isPortalActive() const;
  void startPortal();
  void stopPortal();
  void resetCredentials();

  void onConnect(std::function<void()> cb);
  void onDisconnect(std::function<void()> cb);

private:
  enum class State : uint8_t {
    IDLE,
    STA_CONNECTING,
    CONNECTED,
    PORTAL
  };

  struct Param {
    String key;
    String label;
    String defaultVal;
    String value;
  };

  State _state = State::IDLE;
  uint32_t _connectTimeoutMs = 15000;
  uint32_t _portalTimeoutMs = 180000;
  uint32_t _retryIntervalMs = 10000;
  uint32_t _stateStartMs = 0;
  uint32_t _lastRetryMs = 0;
  bool _pendingSwitch = false;
  uint32_t _pendingSwitchStartMs = 0;
  bool _pendingRestart = false;
  uint32_t _pendingRestartStartMs = 0;

  String _apName = "ESPBasics-Setup";
  String _apPassword;
  String _hostname;
  String _ssid;
  String _password;
  String _fallbackSsid;
  String _fallbackPassword;

  bool _storageReady = false;
  ESPBasicsStorage _storage;
  DNSServer _dns;
  std::unique_ptr<ESPBasicsWebServer> _server;
  std::vector<Param> _params;

  std::function<void()> _onConnect;
  std::function<void()> _onDisconnect;

  void loadStorage();
  void connectSTA();
  void setupPortalRoutes();
  bool hasCredentials() const;
};

#endif

#endif
