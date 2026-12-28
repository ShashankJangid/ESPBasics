#ifndef ESP_BASICS_TIMER_H
#define ESP_BASICS_TIMER_H

#include "ESPBasicsPlatform.h"
#include <functional>

#ifndef ESPBASICS_MAX_TIMERS
  #define ESPBASICS_MAX_TIMERS 16
#endif
static_assert(ESPBASICS_MAX_TIMERS > 0 && ESPBASICS_MAX_TIMERS <= 127, "ESPBASICS_MAX_TIMERS must be 1..127");

class ESPBasicsTimer {
public:
  int8_t every(uint32_t intervalMs, std::function<void()> cb);
  int8_t once(uint32_t delayMs, std::function<void()> cb);
  bool cancel(int8_t id);
  bool pause(int8_t id);
  bool resume(int8_t id);
  void clear();
  void update();

private:
  struct Slot {
    bool active = false;
    bool paused = false;
    bool repeat = false;
    uint32_t intervalMs = 0;
    uint32_t lastMs = 0;
    std::function<void()> callback;
  };

  Slot _slots[ESPBASICS_MAX_TIMERS];
  int8_t addSlot(uint32_t intervalMs, bool repeat, std::function<void()> cb);
};

#endif
