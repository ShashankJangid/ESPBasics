#ifndef ESP_BASICS_STORAGE_H
#define ESP_BASICS_STORAGE_H

#include "ESPBasicsPlatform.h"

#if ESP_BASICS_ESP32
  #include <Preferences.h>
#else
  #include <utility>
  #include <vector>
#endif

class ESPBasicsStorage {
public:
  bool begin(const char* ns, bool autoFormat = false);
  void end();
  bool isOpen() const;

  bool exists(const char* key);
  String getString(const char* key, const String& defaultVal = "");
  bool setString(const char* key, const String& value);
  int32_t getInt(const char* key, int32_t defaultVal = 0);
  bool setInt(const char* key, int32_t value);
  float getFloat(const char* key, float defaultVal = 0.0f);
  bool setFloat(const char* key, float value);
  bool getBool(const char* key, bool defaultVal = false);
  bool setBool(const char* key, bool value);
  bool remove(const char* key);
  bool clear();

private:
  bool _open = false;

#if ESP_BASICS_ESP32
  Preferences _prefs;
#else
  String _path;
  std::vector<std::pair<String, String>> _entries;
  int findIndex(const String& key) const;
  bool loadFile();
  bool saveFile() const;
#endif
};

#endif
