// Notices when a printer starts to need someone, between one reading of the fleet and the next.
#pragma once
#include "bambuddy/model.h"

struct FleetWatch {
  struct Seen {
    int id = 0;
    PrinterPill pill = PrinterPill::Offline;
  } seen[MAX_PRINTERS];
  int count = 0;
};

// True when a printer has paused, failed or finished since the last call. Not for what was already
// so when the printer was first seen, nor when it only drops off the network and comes back.
bool fleet_needs_someone(FleetWatch &w, const Roster &r);
