#include "sim/shots_printer_spool.h"

#include <lvgl.h>

#include "sim/scenarios.h"
#include "app/ui_app.h"
#include "bambuddy/command_rules.h"
#include "ui/command.h"
#include "sim/state.h"
#include "sim/fake_bambuddy.h"
#include "sim/screen.h"
#include "sim/finger.h"
#include "sim/shots.h"

static int spool_in(int ams, int tray)
{
  Slot slot;
  slot.ams = (uint8_t)ams;
  slot.tray = (uint8_t)tray;
  const Assignment *a = assignment_of(cur, slot);
  return a ? a->spoolId : 0;
}

bool printer_spool_shots(const std::string &dir, const Roster &printers)
{
  lv_display_t *disp = shotDisplay;
  auto shot = [&](const char *name) {
    lv_refr_now(disp);
    return save(dir, name);
  };
  auto hold = [&](const char *text, int ms) {
    lv_point_t at = button(text);
    press(disp, at.x, at.y, ms);
  };
  cur = scenarios[0].make();
  cur.seq = nextSeq();
  ui_set_roster(printers);
  spin(50);
  tap(disp, SPOOL);
  spin(800); // the inventory
  if (!shot("printer-spool") || !expect(shows("Assign spool") && shows("SLOT A1") && shows("#12"), "the printer's slots")) return false;
  tap(disp, button(LV_SYMBOL_RIGHT));
  if (!shot("printer-spool-page-2") || !expect(shows("SLOT A3") && !shows("SLOT A1"), "the second page of slots")) return false;
  tap(disp, button(LV_SYMBOL_LEFT));
  if (!expect(!shows("Assign spool"), "Back goes to the printer")) return false;
  tap(disp, SPOOL);

  // A slot with a spool: Remove is a hold, and leaves the slot chosen.
  tap(disp, label_target("SLOT A1"));
  if (!shot("printer-spool-remove")) return false;
  unsigned before = mockCommands;
  answerAfterMs = 1200;
  hold("Remove", 800);
  if (!shot("printer-spool-remove-hold")) return false;
  release();
  if (!expect(mockCommands == before, "a short hold removes nothing")) return false;
  commandsFail = true;
  hold("Remove", 1700);
  release();
  spin(2200);
  commandsFail = false;
  if (!shot("printer-spool-remove-failed") || !expect(spool_in(0, 0) == 12, "a failed remove leaves the spool")) return false;
  hold("Remove", 1700);
  if (!shot("printer-spool-remove-fired")) return false;
  release();
  tap(disp, label_target("Spool")); // nothing else can be done meanwhile
  if (!shot("printer-spool-removing") || !expect(shows("Assign spool"), "a remove under way blocks the cards")) return false;
  spin(900); // answered, and not read back yet
  if (!expect(notice_says("Spool removed from slot A1") && !find_button(lv_screen_active(), "Remov"), "removed at once")) return false;
  spin(1200);
  if (!shot("printer-spool-removed") || !expect(!spool_in(0, 0), "removed")) return false;
  answerAfterMs = 500;
  spin(NOTICE_WAIT_MS);
  scan_spool();
  spin(200);
  if (!shot("printer-spool-assign-spool") || !expect(shows("Assign to slot A1"), "the slot stays for the spool")) return false;
  tap(disp, label_target("Assign to slot A1"));
  spin(200); // answered, and not read back yet
  if (!shot("printer-spool-assign-toast") || !expect(notice_says("Spool assigned to slot A1") && shows("#3"), "the slot has it at once")) return false;
  spin(NOTICE_WAIT_MS);
  if (!shot("printer-spool-assign-done") || !expect(spool_in(0, 0) == 3 && find_button(lv_screen_active(), "Remove"), "assigned to A1")) return false;

  // Straight out again, then the next spool, which gets a slot of its own.
  hold("Remove", 1700);
  release();
  spin(1000);
  if (!expect(!spool_in(0, 0), "removed right after it was assigned")) return false;
  spin(NOTICE_WAIT_MS);
  scan_spool();
  spin(200);
  tap(disp, label_target("Assign to slot A1"));
  spin(NOTICE_WAIT_MS);
  scan_spool();
  spin(200);
  if (!shot("printer-spool-assign-next") || !expect(shows("Pick a slot"), "the next spool gets a slot of its own")) return false;
  tap(disp, label_target("SLOT A1"));
  if (!shot("printer-spool-assign-already") || !expect(shows("Already in slot A1"), "that spool is there")) return false;
  tap(disp, button(LV_SYMBOL_RIGHT));
  tap(disp, label_target("SLOT A3"));
  tap(disp, label_target("Assign to slot A3"));
  spin(NOTICE_WAIT_MS);
  if (!shot("printer-spool-assign-second") || !expect(spool_in(0, 2) == 3 && !spool_in(0, 0), "moved to A3")) return false;

  // An answer that comes after Back, while the screen is open again, is not about what it shows.
  answerAfterMs = 1500;
  hold("Remove", 1700);
  release();
  tap(disp, button(LV_SYMBOL_LEFT));
  tap(disp, SPOOL);
  tap(disp, label_target("SLOT A2"));
  spin(1500);
  if (!shot("printer-spool-assign-late-answer") || !expect(!notice_says("Spool removed from slot A2"), "a late answer")) return false;
  answerAfterMs = 500;
  spin(NOTICE_WAIT_MS);

  // Another printer: the slot was not that one's. Back is to the first printer all the same.
  scan_spool();
  spin(200);
  if (!expect(shows("Assign to slot A2"), "a slot chosen before the spool")) return false;
  tap(disp, label_target("X1C"));
  tap(disp, label_target("Printer 2"));
  if (!shot("printer-spool-assign-other-printer") || !expect(shows("Pick a slot") && cur.printerId == 2, "another printer clears the slot")) return false;
  tap(disp, button(LV_SYMBOL_LEFT));
  spin(200);
  if (!expect(cur.printerId == 1 && !shows("Assign spool"), "Back goes to the first printer")) return false;

  // Not read yet: the other printer's status is still there, or none.
  tap(disp, SPOOL);
  Snapshot known = cur;
  cur.printerId = 2;
  cur.seq = nextSeq();
  spin(50);
  if (!shot("printer-spool-reading") || !expect(shows("Reading slots..."), "another printer's slots")) return false;
  cur = known;
  cur.assignedKnown = false;
  cur.assignedCount = 0;
  cur.seq = nextSeq();
  spin(50);
  if (!expect(!shows("No spool assigned"), "unknown is not empty")) return false;
  cur.slotCount = 0;
  cur.assignedKnown = true;
  cur.seq = nextSeq();
  spin(50);
  if (!shot("printer-spool-none")) return false;
  tap(disp, button(LV_SYMBOL_LEFT));

  cur = scenario_named("slots-many");
  cur.seq = nextSeq();
  spin(50);
  tap(disp, SPOOL);
  if (!shot("printer-spool-many")) return false;
  tap(disp, button(LV_SYMBOL_RIGHT));
  tap(disp, button(LV_SYMBOL_RIGHT));
  if (!shot("printer-spool-many-3")) return false;
  virtualMs += 61000; // left alone
  spin(50);
  return expect(!shows("Assign spool"), "closes by itself");
}

bool crossed_answers()
{
  lv_display_t *disp = shotDisplay;
  auto hold = [&](const char *text) {
    lv_point_t at = button(text);
    press(disp, at.x, at.y, 1700);
    release();
  };
  cur = scenarios[0].make();
  cur.seq = nextSeq();
  spin(NOTICE_WAIT_MS);
  tap(disp, {screenW / 2, 20}); // wakes the panel
  answerAfterMs = 3000;
  tap(disp, SPOOL);
  tap(disp, label_target("SLOT A1"));
  hold("Remove");
  tap(disp, button(LV_SYMBOL_LEFT)); // the status screen
  tap(disp, WRENCH);
  tap(disp, label_target("Clean Build Plate"));
  if (!expect(sent.waiting && shows("Hold to mark done"), "a remove under way shows on a maintenance task")) return false;
  while (sent.waiting) spin(50);
  spin(100);
  if (!expect(shows("Hold to mark done") && !shows("Marked done"), "a remove's answer marked a task done")) return false;
  spin(NOTICE_WAIT_MS);
  if (!expect(!spool_in(0, 0), "the spool is still in its slot")) return false;
  hold("Hold to mark done");
  tap(disp, button(LV_SYMBOL_LEFT)); // the tasks
  tap(disp, button(LV_SYMBOL_LEFT)); // the status screen
  tap(disp, SPOOL);
  if (!expect(sent.waiting && shows("Assign spool"), "the slots don't open while a task is saved")) return false;
  while (sent.waiting) spin(50);
  spin(NOTICE_WAIT_MS);
  answerAfterMs = 500;
  if (!expect(shows("Assign spool") && !spool_in(0, 0) && cur.tasksDue == 0, "a task's answer changed the slots, or was lost")) return false;
  tap(disp, button(LV_SYMBOL_LEFT));
  return true;
}
