#pragma once
// Battery math with no hardware in it, so it can be tested on the laptop:
// what a voltage means, and how many pixels show it.

#include <stddef.h>
#include <stdint.h>

namespace battery {

// Below this no healthy pack is connected: its own protection circuit would have cut it off.
constexpr uint16_t kAbsentMv = 2800;

constexpr uint8_t kLowPercent = 15;
// The low warning clears only here, so a reading that wobbles around kLowPercent
// (WiFi and LED peaks pull the voltage down) does not switch it on and off.
constexpr uint8_t kLowClearPercent = 20;

inline bool fitted(uint16_t mv) {
  return mv >= kAbsentMv;
}

// Rough charge of a one-cell 3.7 V LiPo. The voltage barely moves in the middle of
// the discharge, so expect this to be out by 10 points or more there.
inline uint8_t percent(uint16_t mv) {
  struct Point {
    uint16_t mv;
    uint8_t percent;
  };
  constexpr Point curve[] = {{3300, 0},  {3610, 5},  {3690, 10}, {3730, 20}, {3770, 30}, {3800, 40},
                             {3840, 50}, {3870, 60}, {3950, 70}, {4020, 80}, {4110, 90}, {4180, 100}};
  constexpr size_t n = sizeof(curve) / sizeof(curve[0]);

  if (mv <= curve[0].mv) return 0;
  for (size_t i = 1; i < n; i++) {
    if (mv >= curve[i].mv) continue;
    const Point &a = curve[i - 1];
    const Point &b = curve[i];
    return a.percent + (uint32_t)(mv - a.mv) * (b.percent - a.percent) / (b.mv - a.mv);
  }
  return 100;
}

// Pixels to light out of count. An empty battery still lights one, in red.
inline uint8_t pixels(uint8_t percent, uint8_t count) {
  uint8_t lit = ((uint16_t)percent * count + 99) / 100;
  return lit ? lit : 1;
}

inline bool low(uint8_t percent, bool wasLow) {
  return percent <= (wasLow ? kLowClearPercent : kLowPercent);
}

} // namespace battery
