// SPDX-License-Identifier: GPL-3.0-or-later
// Fake SteamiDistance for the motion sketches, with the fast sampling cadence.
#pragma once

#include <cassert>

#include "World.h"

class SteamiDistance {
 public:
  bool setFast() {
    ++World::fastSetups;
    _fast = World::sensor && answers();
    _taken = latest();
    return _fast;
  }

  int read() {
    assert(_fast);
    const uint32_t start = millis();
    while (answers()) {
      const uint64_t now = latest();
      if (now > _taken && !World::in(World::stops)) {
        _taken = now;
        ++World::measures;
        const size_t index = now / World::PERIOD_MS;
        return index < World::distances.size() ? World::distances[index] : -1;
      }
      if (millis() - start >= 2000) break;
      delay(1);
    }
    return -1;
  }

 private:
  static uint64_t latest() { return World::now() / World::PERIOD_MS * World::PERIOD_MS; }

  bool answers() {
    if (!World::in(World::silences)) return true;
    delay(World::silenceMs);
    _taken = World::now();
    return false;
  }

  bool _fast = false;
  uint64_t _taken = 0;
};
