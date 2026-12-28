#include "ESPBasicsGPIO.h"

ESPBasicsButton::ESPBasicsButton(uint8_t pin, bool activeLow, bool usePullup)
  : _pin(pin), _activeLow(activeLow), _usePullup(usePullup) {}

void ESPBasicsButton::begin() {
  pinMode(_pin, (_activeLow && _usePullup) ? INPUT_PULLUP : INPUT);
  bool raw = readRaw();
  _lastRaw = raw;
  _stableState = raw;
  _lastChangeMs = millis();
  _pressStartMs = _lastChangeMs;
  _longFired = raw;
}

bool ESPBasicsButton::readRaw() const {
  int val = digitalRead(_pin);
  return _activeLow ? (val == LOW) : (val == HIGH);
}

bool ESPBasicsButton::isPressed() const {
  return _stableState;
}

void ESPBasicsButton::setDebounceMs(uint16_t ms) { _debounceMs = ms; }
void ESPBasicsButton::setLongPressMs(uint16_t ms) { _longPressMs = ms; }
void ESPBasicsButton::setDoubleClickMs(uint16_t ms) { _doubleClickMs = ms; }
void ESPBasicsButton::onClick(std::function<void()> cb) { _onClick = std::move(cb); }
void ESPBasicsButton::onLongPress(std::function<void()> cb) { _onLongPress = std::move(cb); }
void ESPBasicsButton::onDoubleClick(std::function<void()> cb) { _onDoubleClick = std::move(cb); }

void ESPBasicsButton::update() {
  uint32_t now = millis();
  bool raw = readRaw();

  if (raw != _lastRaw) {
    _lastRaw = raw;
    _lastChangeMs = now;
  }

  if (static_cast<uint32_t>(now - _lastChangeMs) >= _debounceMs && raw != _stableState) {
    _stableState = raw;
    if (_stableState) {
      _pressStartMs = now;
      _longFired = false;
    } else if (!_longFired) {
      if (_onDoubleClick) {
        if (_clickPending && static_cast<uint32_t>(now - _lastReleaseMs) <= _doubleClickMs) {
          _clickPending = false;
          _onDoubleClick();
        } else {
          _clickPending = true;
          _lastReleaseMs = now;
        }
      } else if (_onClick) {
        _onClick();
      }
    }
  }

  if (_stableState && !_longFired && _onLongPress &&
      static_cast<uint32_t>(now - _pressStartMs) >= _longPressMs) {
    _longFired = true;
    _clickPending = false;
    _onLongPress();
  }

  if (_clickPending && static_cast<uint32_t>(now - _lastReleaseMs) > _doubleClickMs) {
    _clickPending = false;
    if (_onClick) _onClick();
  }
}

ESPBasicsLed::ESPBasicsLed(uint8_t pin, bool activeLow)
  : _pin(pin), _activeLow(activeLow) {}

void ESPBasicsLed::begin() {
  pinMode(_pin, OUTPUT);
  _state = false;
  apply();
}

void ESPBasicsLed::apply() {
  bool level = _activeLow ? !_state : _state;
  digitalWrite(_pin, level ? HIGH : LOW);
}

void ESPBasicsLed::on() {
  _blinking = false;
  _state = true;
  apply();
}

void ESPBasicsLed::off() {
  _blinking = false;
  _state = false;
  apply();
}

void ESPBasicsLed::toggle() {
  _blinking = false;
  _state = !_state;
  apply();
}

void ESPBasicsLed::set(bool state) {
  _blinking = false;
  _state = state;
  apply();
}

bool ESPBasicsLed::isOn() const {
  return _state;
}

void ESPBasicsLed::blink(uint32_t onMs, uint32_t offMs, uint16_t count) {
  _onMs = onMs;
  _offMs = offMs;
  _remaining = count;
  _blinking = true;
  _state = true;
  _lastToggleMs = millis();
  apply();
}

void ESPBasicsLed::update() {
  if (!_blinking) return;
  uint32_t now = millis();
  uint32_t wait = _state ? _onMs : _offMs;
  if (static_cast<uint32_t>(now - _lastToggleMs) < wait) return;

  _lastToggleMs = now;
  if (_state) {
    _state = false;
    apply();
    if (_remaining > 0) {
      --_remaining;
      if (_remaining == 0) _blinking = false;
    }
  } else {
    _state = true;
    apply();
  }
}
