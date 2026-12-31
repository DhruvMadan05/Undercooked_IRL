#include "Buzzer.h"

namespace station {
namespace {

using oc::DisplayMode;

constexpr Note kCalibrated[] = {{2000, 80}, {0, 80}, {2000, 80}};
constexpr Note kSuccess[] = {{1568, 90}, {2093, 90}, {2637, 180}};
constexpr Note kReject[] = {{600, 150}, {0, 80}, {600, 150}};
constexpr Note kStep[] = {{2400, 40}};
constexpr Note kHurry[] = {{2048, 90}, {0, 210}};
constexpr Note kBurnt[] = {{1400, 180}, {1000, 180}, {650, 450}};
constexpr Note kGameOver[] = {{2048, 900}};

constexpr uint8_t kHurryLevel = 4; // PatternCue levels from here up: time is running out

bool hurrying(DisplayMode mode, uint8_t level) {
  return mode == DisplayMode::PatternCue && level >= kHurryLevel;
}

} // namespace

void Buzzer::begin() {
  // On the board this pin leads through a resistor to a transistor's base, which
  // holds the weak pull-up down at about 0.7 V. With nothing wired it reads high.
  pinMode(pin_, INPUT_PULLUP);
  delayMicroseconds(200);
  fitted_ = digitalRead(pin_) == LOW;
  if (!fitted_) return;
  digitalWrite(pin_, LOW);
  pinMode(pin_, OUTPUT);
}

void Buzzer::setMode(DisplayMode mode, uint8_t level) {
  if (mode == DisplayMode::Calibrated || mode == DisplayMode::Success || mode == DisplayMode::Reject) {
    flash(mode);
    return;
  }
  // The server repeats the mode every second, so only a change makes a sound.
  if (mode == mode_ && level == level_) return;
  bool wasCue = mode_ == DisplayMode::PatternCue;
  bool newGesture = level % kHurryLevel != level_ % kHurryLevel;
  mode_ = mode;
  level_ = level;

  uint32_t now = millis();
  if (mode == DisplayMode::Burnt) {
    tune_.play(kBurnt, now);
  } else if (mode == DisplayMode::GameOver) {
    tune_.play(kGameOver, now);
  } else if (mode == DisplayMode::PatternCue && wasCue && newGesture) {
    tune_.play(kStep, now);
  }
}

void Buzzer::flash(DisplayMode mode) {
  uint32_t now = millis();
  if (mode == DisplayMode::Calibrated) tune_.play(kCalibrated, now);
  if (mode == DisplayMode::Success) tune_.play(kSuccess, now);
  if (mode == DisplayMode::Reject) tune_.play(kReject, now);
}

void Buzzer::update(uint32_t now) {
  if (!fitted_) return;
  uint16_t hz = tune_.update(now);
  // A lost server can't call the alarm off, so it stops by itself.
  if (!tune_.playing() && hurrying(mode_, level_) && !offline_) {
    tune_.play(kHurry, now);
    hz = tune_.update(now);
  }
  if (hz == sounding_) return;
  sounding_ = hz;
  if (hz) {
    tone(pin_, hz);
  } else {
    noTone(pin_);
  }
}

} // namespace station
