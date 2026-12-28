#include "ui/backlight.h"
#include "ui/session.h"
#include "ui/theme.h"
#include "ui/widgets.h"

static const uint8_t BRIGHT = 100, DIM = 35; // backlight, percent

// In front of everything while the light is off, so no screen has to know: it takes the touch
// that wakes the panel. Black, for a board that can't switch its light off.
static lv_obj_t *shade;

static void shade_pressed(lv_event_t *e)
{
  lv_indev_wait_release(lv_event_get_indev(e)); // the rest of this touch presses nothing
  ui_touched();
  ui_set_light(Light::Bright);
}

void ui_backlight_begin()
{
  shade = ui_plain(lv_layer_sys());
  lv_obj_set_size(shade, lv_pct(100), lv_pct(100));
  lv_obj_set_style_bg_opa(shade, LV_OPA_COVER, 0);
  lv_obj_set_style_bg_color(shade, lv_color_hex(C_BLACK), 0);
  lv_obj_add_flag(shade, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_event_cb(shade, shade_pressed, LV_EVENT_PRESSED, nullptr);
  ui_show(shade, false);
}

void ui_set_light(Light l)
{
  if (l == ui_session.light) return;
  ui_session.light = l;
  ui_show(shade, l == Light::Off);
  display_brightness(l == Light::Off ? 0 : l == Light::Dim ? DIM : BRIGHT);
}

void ui_sleep()
{
  ui_session.sleepAsked = true;
  ui_set_light(Light::Off);
}

void ui_touched()
{
  ui_session.activeAt = millis() | 1;
  ui_session.sleepAsked = false;
}

uint32_t ui_idle_ms()
{
  // `activeAt` is made odd, so just after a touch it can lie a millisecond ahead of the clock.
  const uint32_t idle = millis() - ui_session.activeAt;
  return idle == UINT32_MAX ? 0 : idle;
}

bool ui_touch_wakes()
{
  ui_touched();
  if (ui_session.light == Light::Bright) return false;
  ui_set_light(Light::Bright);
  return true;
}
