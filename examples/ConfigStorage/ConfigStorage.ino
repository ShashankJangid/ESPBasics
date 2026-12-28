#include <ESPBasics.h>

ESPBasicsStorage store;

void setup() {
  Serial.begin(115200);
  ESPBasicsLog::setLevel(ESPBasicsLogLevel::INFO);

  if (!store.begin("app_cfg", false)) {
    ESPBasicsLog::error("APP", "Storage open failed");
    return;
  }

  int32_t boots = store.getInt("boots", 0) + 1;
  store.setInt("boots", boots);
  store.setString("label", "ESPBasics");

  ESPBasicsLog::info("APP", "Boot count: %ld", static_cast<long>(boots));
  ESPBasicsLog::info("APP", "Label: %s", store.getString("label").c_str());
}

void loop() {}
