#include "bambuddy/fleet_watch.h"

static PrinterPill last_seen(const FleetWatch &w, int id)
{
  for (int i = 0; i < w.count; i++)
    if (w.seen[i].id == id) return w.seen[i].pill;
  return PrinterPill::Offline;
}

bool fleet_needs_someone(FleetWatch &w, const Roster &r)
{
  if (!r.known) return false;
  FleetWatch next;
  bool news = false;
  for (int i = 0; i < r.count; i++) {
    const PrinterCard &p = r.printers[i];
    const PrinterPill was = last_seen(w, p.id);
    // Offline is no news of its own: what it was doing before is what the next answer is held against.
    FleetWatch::Seen &seen = next.seen[next.count++];
    seen.id = p.id;
    seen.pill = p.pill == PrinterPill::Offline ? was : p.pill;
    if (was == PrinterPill::Offline || p.pill == was) continue;
    const bool finished = was == PrinterPill::Printing && p.pill == PrinterPill::Idle;
    news |= finished || p.pill == PrinterPill::Paused || p.pill == PrinterPill::Error;
  }
  w = next;
  return news;
}
