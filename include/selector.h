#pragma once

#include "main.h"

void lvgl_screen_init();
void refresh_all_buttons();

typedef struct {
  lv_obj_t * button;
  lv_obj_t * label;
  lv_style_t * style;
} lvgl_button;

extern std::vector<lvgl_button> button_map;
extern lv_obj_t * stats_label;

extern int color;
extern int autonType;
extern int matchType;
extern int withAllianceStake;
extern int riskLevel;