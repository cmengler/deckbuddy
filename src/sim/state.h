// What the simulated panel is showing and doing: the status on screen, the LED, the backlight,
// the clock and the finger.
#pragma once
#include "bambuddy/model.h"

extern Snapshot cur;
static const int screenW = 480, screenH = 272;
extern bool live;
extern bool ledR, ledG, ledB;

extern bool fingerDown; // a pretend finger, for screenshots of pressed buttons

// The demo runs on a clock of its own, so it takes the same frames every time and needn't
// wait for its minute to pass.
extern bool virtualClock;

extern uint32_t virtualMs;
extern int backlight;
extern int settingsAsked;
extern int prefsSaved; // how often the Settings screen has saved
