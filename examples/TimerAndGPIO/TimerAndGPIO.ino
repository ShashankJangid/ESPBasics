#include <ESPBasics.h>

#ifdef LED_BUILTIN
const uint8_t STATUS_LED_PIN = LED_BUILTIN;
#else
const uint8_t STATUS_LED_PIN = 2;
#endif

#if defined(CONFIG_IDF_TARGET_ESP32C3) || defined(CONFIG_IDF_TARGET_ESP32H2)
const uint8_t BUTTON_PIN = 9;
#else
const uint8_t BUTTON_PIN = 0;
#endif

ESPBasicsTimer timer;
ESPBasicsLed led(STATUS_LED_PIN, true);
ESPBasicsButton btn(BUTTON_PIN);

void setup() {
  Serial.begin(115200);
  led.begin();
  btn.begin();

  led.blink(150, 850);

  btn.onClick([]() {
    ESPBasicsLog::info("BTN", "Click");
    led.blink(100, 100, 3);
  });

  btn.onDoubleClick([]() {
    ESPBasicsLog::info("BTN", "Double click");
    led.toggle();
  });

  btn.onLongPress([]() {
    ESPBasicsLog::info("BTN", "Long press");
    led.on();
  });

  timer.every(5000, []() {
    ESPBasicsLog::info("SYS", "Free heap: %lu bytes", static_cast<unsigned long>(ESPBasicsSystem::freeHeap()));
  });
}

void loop() {
  timer.update();
  led.update();
  btn.update();
}
