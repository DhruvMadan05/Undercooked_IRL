#include "BatteryMonitor.h"

namespace station {

void BatteryMonitor::begin() {
  pinMode(buttonPin_, INPUT_PULLUP);
  // The charger pulls this low while it charges and lets go of it otherwise.
  pinMode(chargingPin_, INPUT_PULLUP);
  sample();
}

void BatteryMonitor::sample() {
  uint32_t sum = 0;
  for (uint8_t i = 0; i < kSamplesPerReading; i++) sum += analogReadMilliVolts(sensePin_);
  uint32_t mv = 2 * sum / kSamplesPerReading; // the board halves the battery's voltage

  // Smooth over a couple of seconds, but follow a battery being plugged in or out at once.
  bool jump = battery::fitted(mv) != battery::fitted(mv_);
  mv_ = jump ? mv : (mv_ * 7 + mv) / 8;
  low_ = battery::fitted(mv_) && battery::low(battery::percent(mv_), low_);
}

void BatteryMonitor::update(uint32_t now, Display &display) {
  if ((int32_t)(now - nextSampleAt_) >= 0) {
    nextSampleAt_ = now + kSampleIntervalMs;
    sample();
  }

  bool down = digitalRead(buttonPin_) == LOW;
  if (!down) {
    pressed_ = false;
  } else if (!pressed_) {
    pressed_ = true;
    pressedSince_ = now;
  }
  if (pressed_ && now - pressedSince_ >= kDebounceMs) {
    showing_ = true;
    showUntil_ = now + kShowMs;
  }
  if (showing_ && (int32_t)(now - showUntil_) >= 0) showing_ = false;

  display.setBatteryLow(low_ && !charging());
  if (showing_) {
    display.showBattery(battery::fitted(mv_), battery::percent(mv_), charging());
  } else {
    display.hideBattery();
  }
}

oc::BatteryMsg BatteryMonitor::message() const {
  if (!battery::fitted(mv_)) return {oc::BatteryState::None, 0};
  return {charging() ? oc::BatteryState::Charging : oc::BatteryState::InUse, battery::percent(mv_)};
}

} // namespace station
