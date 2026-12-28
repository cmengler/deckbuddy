#include "platform/screen_prefs.h"

#include <cstdio>

ScreenPrefs screenPrefs;

// The longest dimming time is shorter than the shortest one for off, so they can't cross.
static const int TIMES = 4;
static const uint16_t DIM_TIMES[TIMES] = {30, 60, 120, 180}, OFF_TIMES[TIMES] = {300, 600, 900, 1800};

static int place_of(const uint16_t (&times)[TIMES], uint16_t t)
{
  for (int i = 0; i < TIMES; i++)
    if (times[i] == t) return i;
  return -1;
}

static uint16_t step_in(const uint16_t (&times)[TIMES], uint16_t now, int step)
{
  const int i = place_of(times, now) + step;
  return times[i < 0 ? 0 : i >= TIMES ? TIMES - 1 : i];
}

uint16_t dim_time(uint16_t now, int step) { return step_in(DIM_TIMES, now, step); }
uint16_t off_time(uint16_t now, int step) { return step_in(OFF_TIMES, now, step); }

Light screen_light(const ScreenPrefs &p, uint32_t idleMs)
{
  if (p.off && idleMs > p.offAfter * 1000u) return Light::Off;
  if (p.dim && idleMs > p.dimAfter * 1000u) return Light::Dim;
  return Light::Bright;
}

void format_screen_time(char *out, size_t size, uint16_t seconds)
{
  if (seconds < 60) snprintf(out, size, "%d sec", seconds);
  else snprintf(out, size, "%d min", seconds / 60);
}

ScreenPrefs valid_screen_prefs(ScreenPrefs p)
{
  const ScreenPrefs usual;
  if (place_of(DIM_TIMES, p.dimAfter) < 0) p.dimAfter = usual.dimAfter;
  if (place_of(OFF_TIMES, p.offAfter) < 0) p.offAfter = usual.offAfter;
  return p;
}
