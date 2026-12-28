// 480x272 Assign screen: a printer's slots and the spool in each, and a spool, scanned or picked,
// to put in one. Opened from Home, or by the spool in the status screen's header.
#pragma once
#include <lvgl.h>
#include "bambuddy/model.h"
#include "ui/navigator.h"

extern const Screen printer_spool_screen; // opened by name: from Home

void printer_spool_create(lv_obj_t *header); // the spool in `header`, which opens it for the printer on screen
void printer_spool_draw_badge(const Snapshot &s);
// Back was pressed, and the status screen of `printerId` is to come. Once for each press.
bool printer_spool_claim(int &printerId);
void printer_spool_on_result(Command cmd, bool ok, const char *toast);
