#include "ESPBasicsStorage.h"
#include "ESPBasicsLog.h"

#if ESP_BASICS_ESP8266
  #include <LittleFS.h>
  #include <stdlib.h>

namespace {
String sanitizeNs(const char* ns) {
  String out;
  if (!ns) return "default";
  for (const char* p = ns; *p; ++p) {
    char c = *p;
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
        (c >= '0' && c <= '9') || c == '_' || c == '-') {
      out += c;
    } else {
      out += '_';
    }
  }
  return out.length() ? out : String("default");
}

String escapeField(const String& s) {
  String out;
  out.reserve(s.length() + 4);
  for (size_t i = 0; i < s.length(); ++i) {
    char c = s[i];
    if (c == '\\') out += "\\\\";
    else if (c == '\n') out += "\\n";
    else if (c == '\r') out += "\\r";
    else if (c == '=') out += "\\e";
    else out += c;
  }
  return out;
}

String unescapeField(const String& s) {
  String out;
  out.reserve(s.length());
  for (size_t i = 0; i < s.length(); ++i) {
    char c = s[i];
    if (c == '\\' && i + 1 < s.length()) {
      char n = s[++i];
      if (n == 'n') out += '\n';
      else if (n == 'r') out += '\r';
      else if (n == 'e') out += '=';
      else out += n;
    } else {
      out += c;
    }
  }
  return out;
}
}
#endif

bool ESPBasicsStorage::begin(const char* ns, bool autoFormat) {
  if (_open) end();
  if (!ns || !*ns) return false;

#if ESP_BASICS_ESP32
  (void)autoFormat;
  if (strlen(ns) > 15) {
    ESPBasicsLog::warn("Storage", "NVS namespace > 15 chars: %s", ns);
  }
  _open = _prefs.begin(ns, false);
  if (!_open) {
    ESPBasicsLog::error("Storage", "Failed to open NVS namespace: %s", ns);
  }
  return _open;
#else
  if (!LittleFS.begin()) {
    if (autoFormat && LittleFS.format()) {
      if (!LittleFS.begin()) {
        ESPBasicsLog::error("Storage", "LittleFS mount failed after format");
        return false;
      }
    } else {
      ESPBasicsLog::error("Storage", "LittleFS mount failed");
      return false;
    }
  }
  String cleanNs = sanitizeNs(ns);
  if (cleanNs.length() > 12) {
    ESPBasicsLog::warn("Storage", "Namespace > 12 chars may fail on LittleFS: %s", cleanNs.c_str());
  }
  _path = "/espbasics_" + cleanNs + ".cfg";
  _entries.clear();
  if (!loadFile()) {
    return false;
  }
  _open = true;
  return true;
#endif
}

void ESPBasicsStorage::end() {
  if (!_open) return;
#if ESP_BASICS_ESP32
  _prefs.end();
#else
  _entries.clear();
  _path = "";
#endif
  _open = false;
}

bool ESPBasicsStorage::isOpen() const {
  return _open;
}

bool ESPBasicsStorage::exists(const char* key) {
  if (!_open || !key || !*key) return false;
#if ESP_BASICS_ESP32
  return _prefs.isKey(key);
#else
  return findIndex(key) >= 0;
#endif
}

String ESPBasicsStorage::getString(const char* key, const String& defaultVal) {
  if (!_open || !key || !*key) return defaultVal;
#if ESP_BASICS_ESP32
  return _prefs.isKey(key) ? _prefs.getString(key, defaultVal) : defaultVal;
#else
  int idx = findIndex(key);
  return idx >= 0 ? _entries[idx].second : defaultVal;
#endif
}

bool ESPBasicsStorage::setString(const char* key, const String& value) {
  if (!_open || !key || !*key) return false;
#if ESP_BASICS_ESP32
  size_t written = _prefs.putString(key, value);
  return value.isEmpty() ? _prefs.isKey(key) : written > 0;
#else
  String k(key);
  int idx = findIndex(k);
  bool hadPrev = idx >= 0;
  String prevVal;
  if (hadPrev) {
    prevVal = _entries[idx].second;
    _entries[idx].second = value;
  } else {
    _entries.push_back(std::make_pair(k, value));
  }
  if (!saveFile()) {
    if (hadPrev) _entries[idx].second = prevVal;
    else _entries.pop_back();
    return false;
  }
  return true;
#endif
}

int32_t ESPBasicsStorage::getInt(const char* key, int32_t defaultVal) {
  if (!_open || !key || !*key) return defaultVal;
#if ESP_BASICS_ESP32
  return _prefs.isKey(key) ? _prefs.getInt(key, defaultVal) : defaultVal;
#else
  int idx = findIndex(key);
  return idx >= 0 ? static_cast<int32_t>(strtol(_entries[idx].second.c_str(), nullptr, 10)) : defaultVal;
#endif
}

bool ESPBasicsStorage::setInt(const char* key, int32_t value) {
  if (!_open || !key || !*key) return false;
#if ESP_BASICS_ESP32
  return _prefs.putInt(key, value) > 0;
#else
  return setString(key, String(value));
#endif
}

float ESPBasicsStorage::getFloat(const char* key, float defaultVal) {
  if (!_open || !key || !*key) return defaultVal;
#if ESP_BASICS_ESP32
  return _prefs.isKey(key) ? _prefs.getFloat(key, defaultVal) : defaultVal;
#else
  int idx = findIndex(key);
  return idx >= 0 ? strtof(_entries[idx].second.c_str(), nullptr) : defaultVal;
#endif
}

bool ESPBasicsStorage::setFloat(const char* key, float value) {
  if (!_open || !key || !*key) return false;
#if ESP_BASICS_ESP32
  return _prefs.putFloat(key, value) > 0;
#else
  return setString(key, String(value, 6));
#endif
}

bool ESPBasicsStorage::getBool(const char* key, bool defaultVal) {
  if (!_open || !key || !*key) return defaultVal;
#if ESP_BASICS_ESP32
  return _prefs.isKey(key) ? _prefs.getBool(key, defaultVal) : defaultVal;
#else
  int idx = findIndex(key);
  return idx >= 0 ? (_entries[idx].second == "1") : defaultVal;
#endif
}

bool ESPBasicsStorage::setBool(const char* key, bool value) {
  if (!_open || !key || !*key) return false;
#if ESP_BASICS_ESP32
  return _prefs.putBool(key, value) > 0;
#else
  return setString(key, value ? "1" : "0");
#endif
}

bool ESPBasicsStorage::remove(const char* key) {
  if (!_open || !key || !*key) return false;
#if ESP_BASICS_ESP32
  return _prefs.remove(key);
#else
  int idx = findIndex(key);
  if (idx < 0) return false;
  auto backup = _entries[idx];
  _entries.erase(_entries.begin() + idx);
  if (!saveFile()) {
    _entries.insert(_entries.begin() + idx, backup);
    return false;
  }
  return true;
#endif
}

bool ESPBasicsStorage::clear() {
  if (!_open) return false;
#if ESP_BASICS_ESP32
  return _prefs.clear();
#else
  _entries.clear();
  if (LittleFS.exists(_path)) {
    return LittleFS.remove(_path);
  }
  return true;
#endif
}

#if ESP_BASICS_ESP8266
int ESPBasicsStorage::findIndex(const String& key) const {
  for (size_t i = 0; i < _entries.size(); ++i) {
    if (_entries[i].first == key) return static_cast<int>(i);
  }
  return -1;
}

bool ESPBasicsStorage::loadFile() {
  _entries.clear();
  if (!LittleFS.exists(_path)) return true;

  File f = LittleFS.open(_path, "r");
  if (!f) {
    ESPBasicsLog::error("Storage", "Failed to read %s", _path.c_str());
    return false;
  }

  while (f.available()) {
    String line = f.readStringUntil('\n');
    if (line.endsWith("\r")) line.remove(line.length() - 1);
    int sep = line.indexOf('=');
    if (sep <= 0) continue;
    String k = unescapeField(line.substring(0, sep));
    String v = unescapeField(line.substring(sep + 1));
    int idx = findIndex(k);
    if (idx >= 0) _entries[idx].second = v;
    else _entries.push_back(std::make_pair(k, v));
  }
  f.close();
  return true;
}

bool ESPBasicsStorage::saveFile() const {
  String tmp = _path + ".tmp";
  File f = LittleFS.open(tmp, "w");
  if (!f) {
    ESPBasicsLog::error("Storage", "Failed to write %s", tmp.c_str());
    return false;
  }

  bool ok = true;
  for (size_t i = 0; i < _entries.size(); ++i) {
    String line = escapeField(_entries[i].first) + "=" + escapeField(_entries[i].second) + "\n";
    if (f.print(line) != line.length() || f.getWriteError()) {
      ok = false;
      break;
    }
  }
  f.close();

  if (!ok) {
    LittleFS.remove(tmp);
    ESPBasicsLog::error("Storage", "Write error on %s", tmp.c_str());
    return false;
  }

  if (!LittleFS.rename(tmp, _path)) {
    LittleFS.remove(tmp);
    ESPBasicsLog::error("Storage", "Rename failed for %s", _path.c_str());
    return false;
  }
  return true;
}
#endif
