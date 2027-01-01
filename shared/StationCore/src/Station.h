#pragma once
// Glue for one station: reader events -> messages to the server, server
// answers -> task + LEDs. A station's main.cpp only builds the hardware
// (reader, strip, task) and calls begin() / update().
//
// Per tag on the reader:
//   placed   -> TagPlaced sent, wait for the server
//   Accept   -> task starts (or resumes) with the server's goal and progress;
//               another Accept while it runs re-targets it (new param/goal)
//   Reject   -> red flash, task stays off
//   goal hit -> TaskDone sent, green flash
//   removed  -> TagRemoved sent with the task's progress, task stops
// The server owns all game state (which tag is what, how far along), so a tag
// can be picked up and put back, even on another station of the same kind.

#include <OvercookedComm.h>
#include <PresenceReader.h>

#include <initializer_list>
#include <vector>

#include "DisplaySink.h"
#include "Session.h"
#include "StationTask.h"

namespace station {

class Station {
 public:
  // task may be null for a station with no input task (plate, delivery).
  // Every display (the LEDs, the buzzer, the pan's OLED) gets the same calls,
  // off the same server messages. Null ones are skipped.
  Station(oc::StationKind kind, tagreader::PresenceReader &reader,
          std::initializer_list<DisplaySink *> displays, StationTask *task = nullptr)
      : reader_(reader), task_(task), session_(kind) {
    for (DisplaySink *display : displays) {
      if (display) displays_.push_back(display);
    }
  }

  // Call after oc::begin().
  void begin();
  void update(uint32_t now);

  // Reported to the server from now on.
  void setBattery(const oc::BatteryMsg &battery) { session_.setBattery(battery); }

 private:
  enum class State : uint8_t {
    Empty,     // no tag on the reader
    Awaiting,  // TagPlaced sent, no answer yet
    Active,    // task running
    Passive,   // accepted, nothing to measure here (server drives the display)
    Rejected,  // server said no, wait for the tag to leave
    Finished,  // task done, wait for the tag to leave
  };

  static constexpr uint32_t kProgressIntervalMs = 250;

  void onPlaced(const tagreader::Uid &uid);
  void onRemoved(const tagreader::Uid &uid);
  void announceTag();
  void reportProgress(uint32_t now);
  oc::TagId tagOf(const tagreader::Uid &uid) const;

  // Forwarded to every display, see DisplaySink.h.
  void setDisplayMode(oc::DisplayMode mode, uint8_t level);
  void flashDisplay(oc::DisplayMode mode);
  void setDisplayProgress(uint16_t value, uint16_t goal);
  void clearDisplayProgress();

  tagreader::PresenceReader &reader_;
  std::vector<DisplaySink *> displays_;
  StationTask *task_;
  Session session_;

  State state_ = State::Empty;
  oc::TagId tag_ = {};
  uint16_t goal_ = 1;
  uint16_t lastReported_ = 0;
  uint32_t nextProgressAt_ = 0;
};

} // namespace station
