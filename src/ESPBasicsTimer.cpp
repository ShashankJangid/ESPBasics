#include "ESPBasicsTimer.h"

int8_t ESPBasicsTimer::addSlot(uint32_t intervalMs, bool repeat, std::function<void()> cb) {
  if (!cb) return -1;
  uint32_t now = millis();
  for (int8_t i = 0; i < ESPBASICS_MAX_TIMERS; ++i) {
    if (!_slots[i].active) {
      _slots[i].active = true;
      _slots[i].paused = false;
      _slots[i].repeat = repeat;
      _slots[i].intervalMs = intervalMs;
      _slots[i].lastMs = now;
      _slots[i].callback = std::move(cb);
      return i;
    }
  }
  return -1;
}

int8_t ESPBasicsTimer::every(uint32_t intervalMs, std::function<void()> cb) {
  return addSlot(intervalMs, true, std::move(cb));
}

int8_t ESPBasicsTimer::once(uint32_t delayMs, std::function<void()> cb) {
  return addSlot(delayMs, false, std::move(cb));
}

bool ESPBasicsTimer::cancel(int8_t id) {
  if (id < 0 || id >= ESPBASICS_MAX_TIMERS || !_slots[id].active) return false;
  _slots[id].active = false;
  _slots[id].paused = false;
  _slots[id].callback = nullptr;
  return true;
}

bool ESPBasicsTimer::pause(int8_t id) {
  if (id < 0 || id >= ESPBASICS_MAX_TIMERS || !_slots[id].active) return false;
  _slots[id].paused = true;
  return true;
}

bool ESPBasicsTimer::resume(int8_t id) {
  if (id < 0 || id >= ESPBASICS_MAX_TIMERS || !_slots[id].active) return false;
  _slots[id].paused = false;
  _slots[id].lastMs = millis();
  return true;
}

void ESPBasicsTimer::clear() {
  for (int8_t i = 0; i < ESPBASICS_MAX_TIMERS; ++i) {
    _slots[i].active = false;
    _slots[i].paused = false;
    _slots[i].callback = nullptr;
  }
}

void ESPBasicsTimer::update() {
  uint32_t now = millis();
  for (int8_t i = 0; i < ESPBASICS_MAX_TIMERS; ++i) {
    Slot& s = _slots[i];
    if (!s.active || s.paused) continue;
    if (static_cast<uint32_t>(now - s.lastMs) < s.intervalMs) continue;

    std::function<void()> cb = s.callback;
    if (s.repeat) {
      s.lastMs = now;
    } else {
      s.active = false;
      s.callback = nullptr;
    }
    if (cb) cb();
  }
}
