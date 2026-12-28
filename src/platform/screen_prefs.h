// What the panel does with its light when nobody touches it, as chosen on the Settings screen.
// No hardware in here, so the unit tests cover it; settings_esp32.cpp keeps it in flash.
#pragma once
#include <cstddef>
#include <cstdint>
#include "platform/display.h"

struct ScreenPrefs {
  bool dim = true, off = true;
  bool wake = true;        // light the screen when a printer needs someone
  uint16_t dimAfter = 60;  // seconds without a touch; one of the times on offer
  uint16_t offAfter = 300;
};

extern ScreenPrefs screenPrefs;

// Each works without the other: with dimming off, the screen goes from bright to off.
Light screen_light(const ScreenPrefs &p, uint32_t idleMs);

// The time on offer before or after this one; the same one at either end.
uint16_t dim_time(uint16_t now, int step);
uint16_t off_time(uint16_t now, int step);
void format_screen_time(char *out, size_t size, uint16_t seconds); // "30 sec", "5 min"
// A time that is not on offer, as a damaged or an older record can hold, becomes the usual one.
ScreenPrefs valid_screen_prefs(ScreenPrefs p);

void screen_prefs_load();
void screen_prefs_save();
