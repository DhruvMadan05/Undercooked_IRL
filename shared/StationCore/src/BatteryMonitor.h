#pragma once
// Reads the station's battery and its charge button (StandardWiring.h) and tells
// the Display what to draw. A station with no battery, such as one on a breadboard,
// needs nothing changed: the button is never pressed and the reading is ignored.

#include <Arduino.h>

#include "BatteryLevel.h"
#include "Display.h"

namespace station {

class BatteryMonitor {
 public:
  BatteryMonitor(uint8_t sensePin, uint8_t chargingPin, uint8_t buttonPin)
      : sensePin_(sensePin), chargingPin_(chargingPin), buttonPin_(buttonPin) {}

  void begin();
  void update(uint32_t now, Display &display);

 private:
  static constexpr uint32_t kSampleIntervalMs = 250;
  static constexpr uint8_t kSamplesPerReading = 8;
  static constexpr uint32_t kDebounceMs = 30;
  static constexpr uint32_t kShowMs = 3000; // after the button is let go

  void sample();

  uint8_t sensePin_;
  uint8_t chargingPin_;
  uint8_t buttonPin_;

  uint32_t mv_ = 0; // smoothed, at the battery
  bool low_ = false;
  uint32_t nextSampleAt_ = 0;

  uint32_t pressedSince_ = 0;
  bool pressed_ = false;
  bool showing_ = false;
  uint32_t showUntil_ = 0;
};

} // namespace station
