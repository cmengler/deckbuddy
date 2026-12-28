#include "features/home/home_text.h"

#include <cstdio>

const char *home_title(const Roster &r) { return r.app[0] ? r.app : "Deckbuddy"; }

void queue_hint(char *out, size_t size, const QueueInfo &i)
{
  if (i.state == QueueState::None) snprintf(out, size, "Asking the server...");
  else if (i.state == QueueState::Failed) snprintf(out, size, "Not available");
  else if (i.pending == 0) snprintf(out, size, "Empty");
  else snprintf(out, size, "%d job%s waiting", i.pending, i.pending == 1 ? "" : "s");
}
