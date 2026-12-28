// A switch that shows on or off. What it stands on takes the tap.
#pragma once
#include "ui/parts.h"

lv_obj_t *make_switch(lv_obj_t *parent, bool on);
void switch_look(lv_obj_t *track, bool on);
