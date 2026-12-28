#ifndef ESP_BASICS_GPIO_H
#define ESP_BASICS_GPIO_H

#include "ESPBasicsPlatform.h"
#include <functional>

class ESPBasicsButton {
public:
  ESPBasicsButton(uint8_t pin, bool activeLow = true, bool usePullup = true);
  void begin();
  void update();
  bool isPressed() const;

  void setDebounceMs(uint16_t ms);
  void setLongPressMs(uint16_t ms);
  void setDoubleClickMs(uint16_t ms);

  void onClick(std::function<void()> cb);
  void onLongPress(std::function<void()> cb);
  void onDoubleClick(std::function<void()> cb);

private:
  uint8_t _pin;
  bool _activeLow;
  bool _usePullup;
  uint16_t _debounceMs = 35;
  uint16_t _longPressMs = 800;
  uint16_t _doubleClickMs = 300;

  bool _lastRaw = false;
  bool _stableState = false;
  bool _longFired = false;
  bool _clickPending = false;
  uint32_t _lastChangeMs = 0;
  uint32_t _pressStartMs = 0;
  uint32_t _lastReleaseMs = 0;

  std::function<void()> _onClick;
  std::function<void()> _onLongPress;
  std::function<void()> _onDoubleClick;

  bool readRaw() const;
};

class ESPBasicsLed {
public:
  ESPBasicsLed(uint8_t pin, bool activeLow = false);
  void begin();
  void on();
  void off();
  void toggle();
  void set(bool state);
  bool isOn() const;
  void blink(uint32_t onMs, uint32_t offMs, uint16_t count = 0);
  void update();

private:
  uint8_t _pin;
  bool _activeLow;
  bool _state = false;
  bool _blinking = false;
  uint32_t _onMs = 0;
  uint32_t _offMs = 0;
  uint32_t _lastToggleMs = 0;
  uint16_t _remaining = 0;

  void apply();
};

#endif
