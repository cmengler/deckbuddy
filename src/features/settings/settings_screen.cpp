// The panel's own settings. A change counts at once and is saved as it is made.
#include "features/settings/settings_screen.h"
#include "ui/fonts.h"
#include "ui/icons.h"
#include "ui/panel.h"
#include "ui/parts.h"
#include "platform/screen_prefs.h"
#include "ui/backlight.h"
#include "ui/button.h"
#include "ui/command.h"
#include "ui/components/button.h"
#include "ui/components/card.h"
#include "ui/components/header.h"
#include "ui/components/switch.h"

// Mockup pixels.
static const int ROW_H = 49, ROW_GAP = 4;
static const int SWITCH_W = 72, STEP_W = 46, TIME_W = 58;
static const int SWITCH_X = PAD + INNER_W - SWITCH_W, LONGER_X = SWITCH_X - STEP_W, TIME_X = LONGER_X - TIME_W,
                 SHORTER_X = TIME_X - STEP_W;
static const int FOOT_Y = 272 - PAD - BUTTON_H, HALF_W = (INNER_W - PAD) / 2;
enum { DIM, OFF, WAKE, ROWS };

static lv_obj_t *box;
static UiButton btnBack, btnShorter[WAKE], btnLonger[WAKE];
static lv_obj_t *lblTime[WAKE], *toggle[ROWS];
static IconButton btnReset, btnSleep;

static bool &choice(int row) { return row == DIM ? screenPrefs.dim : row == OFF ? screenPrefs.off : screenPrefs.wake; }
static uint16_t &time_of(int row) { return row == DIM ? screenPrefs.dimAfter : screenPrefs.offAfter; }
static uint16_t stepped(int row, int step) { return row == DIM ? dim_time(time_of(row), step) : off_time(time_of(row), step); }

static void step_look(UiButton &b, bool on)
{
  lv_obj_set_style_text_color(b.label, lv_color_hex(on ? C_TEXT : C_CARET_OFF), 0);
}

static void show_choices()
{
  for (int i = 0; i < ROWS; i++) switch_look(toggle[i], choice(i));
  for (int i = 0; i < WAKE; i++) {
    char time[12];
    format_screen_time(time, sizeof(time), time_of(i));
    say(lblTime[i], time);
    lv_obj_set_style_text_color(lblTime[i], lv_color_hex(choice(i) ? C_TEXT : C_PRINT_OFF), 0);
    step_look(btnShorter[i], stepped(i, -1) != time_of(i));
    step_look(btnLonger[i], stepped(i, 1) != time_of(i));
  }
}

static void changed()
{
  screen_prefs_save();
  show_choices();
}

static void back_fire(UiButton &)
{
  nav_open(ScreenId::Home);
  panel_show_queue();
}

static void switch_tap(int row)
{
  choice(row) = !choice(row);
  changed();
}

static void step_time(int row, int step)
{
  const uint16_t t = stepped(row, step);
  if (t == time_of(row)) return;
  time_of(row) = t;
  changed();
}

static void shorter_fire(UiButton &b) { step_time(b.tag, -1); }
static void longer_fire(UiButton &b) { step_time(b.tag, 1); }

// It restarts the panel into its setup, and erases nothing.
static void reset_fire(UiButton &b)
{
  ui_button_empty(b);
  ui_open_settings();
}

static void sleep_fire(UiButton &) { ui_sleep(); }

// ---------------------------------------------------------------- the screen

// Bare: the row it stands on is its ground.
static void step_button(UiButton &b, const char *symbol, void (*fire)(UiButton &), int row, int x, int y)
{
  make_symbol(b, box, symbol, fire, row, x, y, STEP_W, ROW_H);
  lv_obj_set_style_bg_opa(b.btn, LV_OPA_TRANSP, 0);
  lv_obj_set_style_border_width(b.btn, 0, 0);
}

static void build_row(int i)
{
  static const struct {
    const char *name, *hint;
  } looks[ROWS] = {{"Dim screen", "When untouched"},
                   {"Turn off screen", "Touch to wake"},
                   {"Wake for printers", "Errors, pauses and finished prints"}};
  const int y = TOP + i * (ROW_H + ROW_GAP);
  lv_obj_t *r = list_row(box, PAD, y, INNER_W, ROW_H, 12, 0);
  lv_obj_t *names = column(r, 0);
  text(names, Text::RowTitle, C_TEXT, looks[i].name);
  text(names, Text::Hint, C_PRINT_DIM, looks[i].hint);

  if (i != WAKE) {
    step_button(btnShorter[i], LV_SYMBOL_MINUS, shorter_fire, i, SHORTER_X, y);
    lv_obj_t *middleBox = part(box, TIME_X, y, TIME_W, ROW_H);
    lblTime[i] = middle(text(middleBox, Text::Value, C_TEXT, ""));
    lv_obj_align(lblTime[i], LV_ALIGN_CENTER, 0, 0);
    step_button(btnLonger[i], LV_SYMBOL_PLUS, longer_fire, i, LONGER_X, y);
  }

  lv_obj_t *end = part(box, SWITCH_X, y, SWITCH_W, ROW_H);
  toggle[i] = make_switch(end, false);
  lv_obj_center(toggle[i]);
  on_tap(end, switch_tap, i);
}

static void foot_button(IconButton &b, const char *words, const lv_image_dsc_t *icon, void (*fire)(UiButton &), bool hold, int x)
{
  make_button(b, box, fire, 0, x, FOOT_Y, HALF_W, BUTTON_H);
  ui_button_set(b.b, words, Kind::Quiet, hold);
  ui_outline_button(b.b, C_PRINT_QUIET, C_PRINT_QUIET_TEXT, Text::Button);
  if (hold) lv_obj_set_style_bg_color(b.b.fill, lv_color_hex(C_CARET_OFF), 0);
  ui_place_icon(b.b, b.icon, icon, C_PRINT_QUIET_TEXT);
}

static void build()
{
  if (box) return;
  box = make_screen();
  HeaderProps head = header_props("Settings", back_fire);
  head.sub = "Screen and device";
  make_header(box, btnBack, head);
  for (int i = 0; i < ROWS; i++) build_row(i);
  foot_button(btnReset, "Reset device", &icon_hold, reset_fire, true, PAD);
  foot_button(btnSleep, "Screen off now", &icon_moon, sleep_fire, false, PAD + HALF_W + PAD);
  show_choices();
}

// Nothing on it comes from Bambuddy, so once drawn it stays: a hold goes on under a redraw.
static void draw(const Snapshot &, const Roster &) { build(); }

static void close(bool now)
{
  if (!box) return;
  if (now) lv_obj_delete(box);
  else lv_obj_delete_async(box);
  box = nullptr;
}

const Screen settings_screen = {nullptr, draw, close, nullptr, false};
