// Dim the backlight when nobody is using the panel, or turn it off, and wake it on the next touch.
#pragma once
#include <stdint.h>
#include "platform/display.h"

void ui_backlight_begin(); // once, before the first ui_set_light
void ui_touched(); // someone is using the panel, or should come to it: stay bright
uint32_t ui_idle_ms(); // since the last touch
// A touch on a dimmed screen only brightens it. True when this press is that touch.
bool ui_touch_wakes();
// While it is off, a touch anywhere lights it and does nothing else, however long it lasts.
void ui_set_light(Light l);
void ui_sleep(); // off now
