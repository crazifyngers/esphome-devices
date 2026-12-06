// Voice Incubator timers for RealDeco's Guition knob UI.
//
// The base's refresh_timer_display lambda (an arc/countdown drawing) reads
// `id(va)`: get_timers(), as it did from ESPHome voice_assistant's timer list,
// and this type's count, scale, names, ids, totals and left_of(). The
// voice_assistant component is not in this firmware; the Voice Incubator's
// timers live in the app and arrive as timer_progress events. The overlay
// declares a global with the id `va` of this type, so the lambda compiles and
// draws the app's timers.
//
// Fields are filled from timer_progress (guition-incubator/incubator.yaml);
// the countdown runs here between events, as the Voice PE base does.
#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

#include "esphome/core/hal.h"

namespace vi_shim {

// Same field names and types as esphome::voice_assistant::Timer uses.
struct Timer {
  uint32_t total_seconds;
  uint32_t seconds_left;
  bool is_active;
};

struct TimerSource {
  int shown{0};          // timer_progress "shown": 0 = no timer
  bool paused{false};
  float remaining{0.0f}; // seconds left when the event arrived
  float total{0.0f};     // seconds the soonest timer runs for
  uint32_t received_ms{0};

  // Every running timer, soonest first (timer_progress count / scale /
  // left<i> / color<i>). color -1: the ring's own colour.
  static const int MAX = 6;
  int count{0};
  float scale{0.0f};     // the longest timer's length: the whole ring
  float lefts[MAX]{};
  int colors[MAX]{-1, -1, -1, -1, -1, -1};
  // From Home Assistant (script.voice_timers_in_area), same order: the
  // app's event has no names yet (voice-incubator PR #32 adds them).
  std::string ids[MAX];
  std::string names[MAX];
  int totals[MAX]{};

  int left_of(int k) const {
    if (k < 0 || k >= this->count) return 0;
    float left = this->lefts[k];
    if (!this->paused) left -= (esphome::millis() - this->received_ms) / 1000.0f;
    return std::max(0, (int) std::ceil(left));
  }

  int seconds_left() const {
    if (this->shown <= 0) return 0;
    float left = this->remaining;
    if (!this->paused) left -= (esphome::millis() - this->received_ms) / 1000.0f;
    return std::max(0, (int) std::ceil(left));
  }

  std::vector<Timer> get_timers() const {
    std::vector<Timer> timers;
    const int left = this->seconds_left();
    if (left > 0) {
      const int total = std::max(left, (int) std::lround(this->total));
      timers.push_back(Timer{(uint32_t) total, (uint32_t) left, true});
    }
    return timers;
  }
};

}  // namespace vi_shim
