// SPDX-License-Identifier: GPL-3.0-or-later
// Fake SteamiDistance: the test supplies the readings and the result of setFast().
#pragma once

#include <Arduino.h>

class SteamiDistance {
 public:
  bool setFast() { return World::call(&Hooks::set_fast); }
  int read() { return World::call(&Hooks::distance); }
};
