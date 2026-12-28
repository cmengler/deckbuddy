// What Home says. No LVGL in here, so the unit tests cover it.
#pragma once
#include <cstddef>
#include "bambuddy/model.h"

const char *home_title(const Roster &r); // the server's name; the panel's own until it is known
void queue_hint(char *out, size_t size, const QueueInfo &i);     // Home's card: "7 jobs waiting"
