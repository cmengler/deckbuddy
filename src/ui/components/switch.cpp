#include "ui/components/switch.h"

lv_obj_t *make_switch(lv_obj_t *parent, bool on)
{
  lv_obj_t *track = part(parent, 0, 0, 44, 24);
  part(track, 0, 3, 18, 18);
  switch_look(track, on);
  return track;
}

void switch_look(lv_obj_t *track, bool on)
{
  paint(track, on ? C_ACCENT : C_PRINT_TRACK, 0, 12);
  lv_obj_set_style_border_width(track, 0, 0);
  lv_obj_t *knob = lv_obj_get_child(track, 0);
  lv_obj_set_x(knob, print_px(on ? 23 : 3));
  paint(knob, on ? C_PRINT_BG : C_PRINT_DIM, 0, 9);
  lv_obj_set_style_border_width(knob, 0, 0);
}
