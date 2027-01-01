#pragma once
// Steps through a short tune without blocking. No hardware in it, so it can be
// tested on the laptop: Buzzer turns the frequencies into sound.

#include <stddef.h>
#include <stdint.h>

namespace station {

struct Note {
  uint16_t hz; // 0 = a rest
  uint16_t ms;
};

class BuzzerTune {
 public:
  template <size_t N> void play(const Note (&notes)[N], uint32_t now) {
    notes_ = notes;
    count_ = N;
    index_ = 0;
    noteStartedAt_ = now;
  }

  bool playing() const { return index_ < count_; }

  // The frequency to sound right now, 0 for silence.
  uint16_t update(uint32_t now) {
    while (playing() && now - noteStartedAt_ >= notes_[index_].ms) {
      noteStartedAt_ += notes_[index_].ms;
      index_++;
    }
    return playing() ? notes_[index_].hz : 0;
  }

 private:
  const Note *notes_ = nullptr;
  size_t count_ = 0;
  size_t index_ = 0;
  uint32_t noteStartedAt_ = 0;
};

} // namespace station
