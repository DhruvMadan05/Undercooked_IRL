#pragma once
// The buzzer on the station board. It hears the same calls as the LEDs
// (DisplaySink.h), so the server needs to know nothing about it:
//   Calibrated / Success / Reject  - two blips / a rising tune / two low buzzes
//   PatternCue, a new gesture      - one blip: the last gesture counted
//   PatternCue, time running out   - beeps until the food is saved, lifted or burnt
//   Burnt                          - a falling tune
//   GameOver                       - one long tone
// The notes sit near 2 kHz where they can, as the buzzer is loudest there.

#include <Arduino.h>

#include "BuzzerTune.h"
#include "DisplaySink.h"

namespace station {

class Buzzer : public DisplaySink {
 public:
  explicit Buzzer(uint8_t pin) : pin_(pin) {}

  void begin() override;
  void update(uint32_t now) override;
  void setOffline(bool offline) override { offline_ = offline; }
  void setMode(oc::DisplayMode mode, uint8_t level) override;
  void flash(oc::DisplayMode mode) override;

  // Valid after begin(): false on a breadboard, where nothing is wired to the pin.
  bool fitted() const { return fitted_; }

 private:
  uint8_t pin_;
  bool fitted_ = false;
  bool offline_ = false;

  oc::DisplayMode mode_ = oc::DisplayMode::Idle;
  uint8_t level_ = 0;

  BuzzerTune tune_;
  uint16_t sounding_ = 0; // Hz
};

} // namespace station
