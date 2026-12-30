// How everything looks: colours, text styles, sizes and spacing, by role. Screens and components
// take them from here, so a change is made once. Not for use outside the UI.
#pragma once
#include <stdint.h>

// Colours, by role. Words keep a contrast of 4.5:1 or more on every fill: C_TEXT on most, and
// C_ON_ACCENT on the accent, which is too bright for light words.
//
// The accent is the cyan of the logo: printing now, what is chosen, and the main button.
static const uint32_t C_ACCENT = 0x00CFFD, C_ON_ACCENT = 0x0D1318;
static const uint32_t C_TEXT = 0xECEFF1, C_DIM = 0xA0A0A0;
// Disabled page and scroll carets. Darker than C_DIM so an unavailable arrow recedes.
static const uint32_t C_CARET_OFF = 0x484848;
// The wide printing screen, from its 480x272 mockup. C_PRINT_BG is behind every screen, and is
// what shows for a moment between two of them.
static const uint32_t C_PRINT_BG = 0x000000, C_PRINT_CARD = 0x101010;
static const uint32_t C_PRINT_DIM = 0x8CA3AF, C_PRINT_AMBER = 0xE08A1E;
static const uint32_t C_PRINT_PAUSE = C_ACCENT, C_PRINT_TRACK = 0x303030, C_PRINT_WRENCH = 0x8A4B05;
static const uint32_t C_PRINT_STOP = 0xB3261E, C_PRINT_STOP_TEXT = 0xFF9A92;
static const uint32_t C_PRINT_PAUSE_TEXT = 0xFFB454, C_PRINT_OK = 0x7DDC9A;
static const uint32_t C_PRINT_FAIL = 0xFF9A92, C_PRINT_WAIT = 0xA6BBC6, C_PRINT_JOB_DIM = 0x7D929D;
static const uint32_t C_PRINT_ERR_BG = 0x2A1311, C_PRINT_ERR_TITLE = 0xFFB4AB;
static const uint32_t C_PRINT_LOST_BG = 0x3A2606, C_PRINT_QUEUE = 0x182C40;
static const uint32_t C_PRINT_QUIET = 0x284458, C_PRINT_QUIET_TEXT = 0xD2E0E7;
static const uint32_t C_PRINT_BTN_TEXT = C_ACCENT;
static const uint32_t C_PRINT_OFF = 0x848484; // the words on a button that can't be pressed now
static const uint32_t C_BLUE = 0x00709A, C_AMBER = 0x9C5700, C_GREEN = 0x2A722E, C_RED = 0xC62828, C_GREY = 0x505050;
static const uint32_t C_OK_TEXT = 0x81C784, C_BAD_TEXT = 0xFF8A80, C_WARN_TEXT = 0xFFB74D;
static const uint32_t C_CHIP = 0x263238, C_ROW = 0x181818, C_LIT = 0xF2C037, C_BAR = C_ACCENT;
// What a held button fills with, per kind: a shade of its own colour that C_TEXT reads on.
static const uint32_t C_FILL_GO = 0x43A047, C_FILL_NEUTRAL = 0x00709A, C_FILL_QUIET = 0x607D8B;
static const uint32_t C_FILL_ACCENT = 0xA6EEFF; // on a button that is the accent itself, under C_ON_ACCENT

// Grounds, borders and words of one meaning, for pills, rings, tiles and rows.
static const uint32_t C_PICKED = 0x083048; // behind what is chosen, with an accent border
static const uint32_t C_INFO_BG = 0x083048, C_INFO_LINE = 0x00627F, C_INFO_TEXT = C_ACCENT;     // printing now
static const uint32_t C_GOOD_BG = 0x102418, C_GOOD_LINE = 0x2A6F3E, C_GOOD_TEXT = 0x8FE0A8;     // done, ready
static const uint32_t C_ACCENT_BG = 0x083048, C_ACCENT_LINE = 0x00627F, C_ACCENT_FILL = 0x00627F; // the filament is there
static const uint32_t C_ACCENT_PASSED = 0x00708F; // a step already taken
static const uint32_t C_WARM_BG = 0x251D0A, C_WARM_LINE = 0x5A4A1A;                             // the queue, on Home
static const uint32_t C_MISS_BG = 0x2A1D08, C_MISS_TEXT = 0xFFD9A0;                             // no slot, or a wrong one
static const uint32_t C_STAGED_BG = 0x1C1733, C_STAGED_TEXT = 0xB39DFF;                         // waits to be started by hand
static const uint32_t C_NEXT_OFF = 0x181818; // a filled button that can't be pressed now
static const uint32_t C_ROW_ON = 0x103342;   // C_ROW with the accent laid over it
static const uint32_t C_LOGO = C_ACCENT;     // the logo, on the loading screen and Home
static const uint32_t C_BRIGHT = 0xF2F5F9, C_WHITE = 0xFFFFFF, C_BLACK = 0x000000;

// ---- text, by role, the headings in order of size. ui/fonts.h gives the font of each.
enum class Text : uint8_t {
  Number,      // one that is typed in, on its own
  Statement,   // the headline of a screen that says one thing
  Question,    // and of one that asks or confirms
  Headline,    // a status card's state; a large value
  Title,       // a screen's name; the name on a card
  RowTitle,    // the first line of a row
  CellTitle,   // the name in a narrow cell
  Mark,        // a slot's name, a place in the queue
  Pill,
  Button,      // the words on a button
  Value,       // a time or an amount
  Label, LabelSmall, LabelTiny, // short words beside or under something
  Caps,        // a kicker in capitals
  Body, BodySmall, Hint, Caption, // running words, from large to small
};

// ---- sizes and spacing, in pixels of the 480x272 mockups
static const int PAD = 8;       // around a screen
static const int HEAD_H = 40;   // the header, and the buttons in it
static const int BACK_W = 44;
static const int TOP = 54;      // where the body starts
static const int BODY_H = 210, INNER_W = 464;
static const int BUTTON_H = 48; // a main button along the bottom
// A list of rows or cards, with the page buttons on its right.
static const int RAIL_W = 48, ARROW_H = 56, LIST_W = INNER_W - RAIL_W - 8;
static const int CARD_R = 12, ROW_R = 10; // corners: cards; rows, tiles and buttons
static const int BORDER = 2;
static const int BAR_H = 7;

static const uint32_t HOLD_MS = 1500; // for anything that starts a print or can't be undone
