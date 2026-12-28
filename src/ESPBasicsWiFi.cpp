#include "ESPBasicsWiFi.h"

#if ESP_BASICS_HAS_WIFI

#include "ESPBasicsLog.h"
#include "ESPBasicsWeb.h"

#if ESP_BASICS_ESP32
  #include <WiFi.h>
#else
  #include <ESP8266WiFi.h>
#endif

namespace {
const char PORTAL_HTML[] PROGMEM = R"rawliteral(<!doctype html><html><head><meta name="viewport" content="width=device-width,initial-scale=1"><title>ESPBasics WiFi Setup</title><style>body{font-family:system-ui,sans-serif;background:#0f172a;color:#e2e8f0;margin:0;padding:1rem}.card{max-width:420px;margin:1rem auto;background:#1e293b;padding:1.25rem;border-radius:12px}h2{margin:0 0 .75rem;font-size:1.25rem}label{display:block;margin-top:.75rem;font-size:.85rem;color:#cbd5e1}input,select,button{width:100%;box-sizing:border-box;padding:.6rem;margin-top:.25rem;border-radius:8px;border:1px solid #334155;background:#0f172a;color:#f8fafc}button{margin-top:1rem;background:#2563eb;border:0;font-weight:600;cursor:pointer}.row{display:flex;gap:.5rem}.row button{margin-top:.25rem;width:auto;background:#334155}#msg{margin-top:.75rem;font-size:.9rem;min-height:1.2rem}.net{padding:.45rem;border-bottom:1px solid #334155;cursor:pointer;font-size:.9rem}</style></head><body><div class="card"><h2>WiFi Setup</h2><div class="row"><button type="button" onclick="scan()">Scan Networks</button></div><div id="nets"></div><form id="f"><label>SSID</label><input id="ssid" name="ssid" required><label>Password</label><input id="pass" name="pass" type="password"><div id="params"></div><button type="submit">Save &amp; Connect</button></form><div id="msg"></div></div><script>
function load(){fetch('/status').then(r=>r.json()).then(d=>{document.getElementById('ssid').value=d.ssid||'';const p=document.getElementById('params');p.innerHTML='';(d.params||[]).forEach(x=>{const l=document.createElement('label');l.textContent=x.label;const i=document.createElement('input');i.name='p_'+x.key;i.value=x.value||'';p.appendChild(l);p.appendChild(i);});}).catch(()=>{})}
function scan(){const el=document.getElementById('nets');el.textContent='Scanning...';fetch('/scan').then(r=>r.json()).then(list=>{el.innerHTML='';list.forEach(n=>{const d=document.createElement('div');d.className='net';d.textContent=n.ssid+' ('+n.rssi+' dBm)'+(n.enc?' *':'');d.onclick=()=>{document.getElementById('ssid').value=n.ssid;};el.appendChild(d);});if(!list.length)el.textContent='No networks found';}).catch(()=>{el.textContent='Scan failed'})}
document.getElementById('f').onsubmit=e=>{e.preventDefault();const m=document.getElementById('msg');m.textContent='Saving...';fetch('/save',{method:'POST',body:new URLSearchParams(new FormData(e.target))}).then(r=>r.json()).then(d=>{m.textContent=d.ok?'Saved. Connecting...':(d.error||'Error');}).catch(()=>{m.textContent='Request failed'})};
load();
</script></body></html>)rawliteral";
}

void ESPBasicsWiFi::setTimeout(uint32_t ms) { _connectTimeoutMs = ms; }
void ESPBasicsWiFi::setPortalTimeout(uint32_t ms) { _portalTimeoutMs = ms; }
void ESPBasicsWiFi::setRetryInterval(uint32_t ms) { _retryIntervalMs = ms; }
void ESPBasicsWiFi::setHostname(const char* name) { _hostname = name ? String(name) : String(""); }
void ESPBasicsWiFi::setFallbackCredentials(const char* ssid, const char* password) {
  _fallbackSsid = ssid ? String(ssid) : String("");
  _fallbackPassword = password ? String(password) : String("");
}
void ESPBasicsWiFi::onConnect(std::function<void()> cb) { _onConnect = std::move(cb); }
void ESPBasicsWiFi::onDisconnect(std::function<void()> cb) { _onDisconnect = std::move(cb); }

void ESPBasicsWiFi::addParam(const char* key, const char* label, const char* defaultVal) {
  if (!key || !*key) return;
  for (size_t i = 0; i < _params.size(); ++i) {
    if (_params[i].key == key) {
      _params[i].label = label ? String(label) : String(key);
      _params[i].defaultVal = defaultVal ? String(defaultVal) : String("");
      return;
    }
  }
  Param p;
  p.key = key;
  p.label = label ? String(label) : String(key);
  p.defaultVal = defaultVal ? String(defaultVal) : String("");
  p.value = p.defaultVal;
  _params.push_back(p);
}

String ESPBasicsWiFi::getParam(const char* key) {
  if (!key || !*key) return "";
  for (size_t i = 0; i < _params.size(); ++i) {
    if (_params[i].key == key) return _params[i].value;
  }
  return "";
}

bool ESPBasicsWiFi::hasCredentials() const {
  return _ssid.length() > 0 || _fallbackSsid.length() > 0;
}

void ESPBasicsWiFi::loadStorage() {
  _storageReady = _storage.begin("esp_wifi", false);
  if (!_storageReady) {
    ESPBasicsLog::warn("WiFi", "Storage unavailable; using memory/portal only");
    return;
  }
  _ssid = _storage.getString("ssid", "");
  _password = _storage.getString("pass", "");
  for (size_t i = 0; i < _params.size(); ++i) {
    String k = "p_" + _params[i].key;
    _params[i].value = _storage.getString(k.c_str(), _params[i].defaultVal);
  }
}

void ESPBasicsWiFi::connectSTA() {
  const String& targetSsid = _ssid.length() ? _ssid : _fallbackSsid;
  const String& targetPass = _ssid.length() ? _password : _fallbackPassword;

  if (!targetSsid.length()) {
    startPortal();
    return;
  }

  WiFi.mode(WIFI_STA);
  if (_hostname.length()) {
#if ESP_BASICS_ESP32
    WiFi.setHostname(_hostname.c_str());
#else
    WiFi.hostname(_hostname.c_str());
#endif
  }

  WiFi.begin(targetSsid.c_str(), targetPass.c_str());
  _state = State::STA_CONNECTING;
  _stateStartMs = millis();
  _lastRetryMs = _stateStartMs;
  ESPBasicsLog::info("WiFi", "Connecting to %s", targetSsid.c_str());
}

bool ESPBasicsWiFi::begin(const char* apName, const char* apPassword) {
  if (apName && *apName) _apName = apName;
  _apPassword = apPassword ? String(apPassword) : String("");
  if (_apPassword.length() > 0 && _apPassword.length() < 8) {
    ESPBasicsLog::warn("WiFi", "AP password < 8 chars; starting open AP");
    _apPassword = "";
  }

  loadStorage();
  if (hasCredentials()) {
    connectSTA();
  } else {
    startPortal();
  }
  return _state != State::IDLE;
}

bool ESPBasicsWiFi::isConnected() const {
  return WiFi.status() == WL_CONNECTED;
}

bool ESPBasicsWiFi::isPortalActive() const {
  return _state == State::PORTAL;
}

void ESPBasicsWiFi::resetCredentials() {
  _ssid = "";
  _password = "";
  _fallbackSsid = "";
  _fallbackPassword = "";
  if (_storageReady) {
    _storage.remove("ssid");
    _storage.remove("pass");
  }
  _state = State::IDLE;
  _lastRetryMs = millis();
  WiFi.disconnect(true);
}

void ESPBasicsWiFi::setupPortalRoutes() {
  _server->on("/", HTTP_GET, [this]() {
    _server->send_P(200, "text/html", PORTAL_HTML);
  });

  _server->on("/scan", HTTP_GET, [this]() {
    int n = WiFi.scanNetworks(false, false);
    String json = "[";
    for (int i = 0; i < n; ++i) {
      if (i > 0) json += ",";
      json += "{\"ssid\":\"";
      json += ESPBasicsWeb::escapeJson(WiFi.SSID(i));
      json += "\",\"rssi\":";
      json += String(WiFi.RSSI(i));
      json += ",\"enc\":";
#if ESP_BASICS_ESP32
      json += (WiFi.encryptionType(i) == WIFI_AUTH_OPEN) ? "false" : "true";
#else
      json += (WiFi.encryptionType(i) == ENC_TYPE_NONE) ? "false" : "true";
#endif
      json += "}";
    }
    json += "]";
    WiFi.scanDelete();
    ESPBasicsWeb::sendJson(*_server, 200, json);
  });

  _server->on("/status", HTTP_GET, [this]() {
    String json = "{\"connected\":";
    json += isConnected() ? "true" : "false";
    json += ",\"ssid\":\"";
    const String& activeSsid = _ssid.length() ? _ssid : _fallbackSsid;
    json += ESPBasicsWeb::escapeJson(activeSsid);
    json += "\",\"ip\":\"";
    json += isConnected() ? WiFi.localIP().toString() : WiFi.softAPIP().toString();
    json += "\",\"ap\":\"";
    json += ESPBasicsWeb::escapeJson(_apName);
    json += "\",\"params\":[";
    for (size_t i = 0; i < _params.size(); ++i) {
      if (i > 0) json += ",";
      json += "{\"key\":\"";
      json += ESPBasicsWeb::escapeJson(_params[i].key);
      json += "\",\"label\":\"";
      json += ESPBasicsWeb::escapeJson(_params[i].label);
      json += "\",\"value\":\"";
      json += ESPBasicsWeb::escapeJson(_params[i].value);
      json += "\"}";
    }
    json += "]}";
    ESPBasicsWeb::sendJson(*_server, 200, json);
  });

  _server->on("/save", HTTP_POST, [this]() {
    String newSsid = ESPBasicsWeb::getArg(*_server, "ssid", "");
    newSsid.trim();
    if (!newSsid.length()) {
      ESPBasicsWeb::sendJson(*_server, 400, "{\"ok\":false,\"error\":\"SSID required\"}");
      return;
    }

    _ssid = newSsid;
    _password = ESPBasicsWeb::getArg(*_server, "pass", "");
    if (_storageReady) {
      _storage.setString("ssid", _ssid);
      _storage.setString("pass", _password);
    }

    for (size_t i = 0; i < _params.size(); ++i) {
      String argName = "p_" + _params[i].key;
      if (_server->hasArg(argName)) {
        _params[i].value = _server->arg(argName);
        if (_storageReady) {
          _storage.setString(argName.c_str(), _params[i].value);
        }
      }
    }

    ESPBasicsWeb::sendJson(*_server, 200, "{\"ok\":true}");
    _pendingSwitch = true;
    _pendingSwitchStartMs = millis();
  });

  _server->on("/restart", HTTP_POST, [this]() {
    ESPBasicsWeb::sendJson(*_server, 200, "{\"ok\":true}");
    _pendingRestart = true;
    _pendingRestartStartMs = millis();
  });

  auto redirectHome = [this]() {
    _server->sendHeader("Location", String("http://") + WiFi.softAPIP().toString() + "/", true);
    _server->send(302, "text/plain", "");
  };

  _server->on("/generate_204", HTTP_GET, redirectHome);
  _server->on("/hotspot-detect.html", HTTP_GET, redirectHome);
  _server->on("/connecttest.txt", HTTP_GET, redirectHome);
  _server->on("/ncsi.txt", HTTP_GET, redirectHome);
  _server->on("/fwlink", HTTP_GET, redirectHome);
  _server->onNotFound(redirectHome);
}

void ESPBasicsWiFi::startPortal() {
  _pendingSwitch = false;
  WiFi.disconnect(false);
  WiFi.mode(WIFI_AP);
  const char* pw = _apPassword.length() >= 8 ? _apPassword.c_str() : nullptr;
  if (!WiFi.softAP(_apName.c_str(), pw)) {
    ESPBasicsLog::error("WiFi", "Failed to start SoftAP '%s'", _apName.c_str());
  }

  _dns.setErrorReplyCode(DNSReplyCode::NoError);
  if (!_dns.start(53, "*", WiFi.softAPIP())) {
    ESPBasicsLog::warn("WiFi", "DNS server failed to start");
  }

  _server.reset(new ESPBasicsWebServer(80));
  setupPortalRoutes();
  _server->begin();

  _state = State::PORTAL;
  _stateStartMs = millis();
  ESPBasicsLog::info("WiFi", "Portal AP '%s' at %s", _apName.c_str(), WiFi.softAPIP().toString().c_str());
}

void ESPBasicsWiFi::stopPortal() {
  _pendingSwitch = false;
  _dns.stop();
  if (_server) {
    _server->stop();
    _server.reset();
  }
  WiFi.softAPdisconnect(true);
  if (_state == State::PORTAL) {
    _state = State::IDLE;
    _lastRetryMs = millis();
  }
}

void ESPBasicsWiFi::loop() {
  uint32_t now = millis();

  if (_pendingRestart && static_cast<uint32_t>(now - _pendingRestartStartMs) >= 500) {
    _pendingRestart = false;
    ESP.restart();
    return;
  }

  if (_pendingSwitch && static_cast<uint32_t>(now - _pendingSwitchStartMs) >= 800) {
    _pendingSwitch = false;
    stopPortal();
    connectSTA();
    return;
  }

  if (_state == State::PORTAL) {
    _dns.processNextRequest();
    if (_server) _server->handleClient();
    if (_portalTimeoutMs > 0 && hasCredentials() &&
        static_cast<uint32_t>(now - _stateStartMs) >= _portalTimeoutMs) {
      ESPBasicsLog::info("WiFi", "Portal timeout; retrying STA");
      stopPortal();
      connectSTA();
    }
    return;
  }

  bool connected = (WiFi.status() == WL_CONNECTED);

  if (_state == State::STA_CONNECTING) {
    if (connected) {
      _state = State::CONNECTED;
      ESPBasicsLog::info("WiFi", "Connected, IP: %s", WiFi.localIP().toString().c_str());
      if (_onConnect) _onConnect();
    } else if (static_cast<uint32_t>(now - _stateStartMs) >= _connectTimeoutMs) {
      ESPBasicsLog::warn("WiFi", "STA connect timeout; starting portal");
      startPortal();
    }
    return;
  }

  if (_state == State::CONNECTED) {
    if (!connected) {
      ESPBasicsLog::warn("WiFi", "Disconnected");
      if (_onDisconnect) _onDisconnect();
      _state = State::STA_CONNECTING;
      _stateStartMs = now;
      _lastRetryMs = now;
      WiFi.reconnect();
    }
    return;
  }

  if (_state == State::IDLE && hasCredentials() &&
      static_cast<uint32_t>(now - _lastRetryMs) >= _retryIntervalMs) {
    connectSTA();
  }
}

#endif
