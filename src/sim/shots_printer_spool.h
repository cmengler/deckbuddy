// Screenshots of the printer spool screen, opened from a printer.
#pragma once
#include <string>
#include "bambuddy/model.h"

// The slots, a spool taken out, others put in one after another, another printer picked there, and what is shown while there are no slots.
bool printer_spool_shots(const std::string &dir, const Roster &printers);

// An answer that comes while the other screen is open is not that screen's: a spool taken out while a
// maintenance task is open, and a task marked done while the slots are.
bool crossed_answers();
