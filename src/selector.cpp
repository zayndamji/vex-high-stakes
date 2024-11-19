#include "main.h"

std::vector<lvgl_button> button_map;
int color = 0;
int autonType = 1;
int matchType = 0;
int withAllianceStake = 0;
int riskLevel = 0;
lv_obj_t * stats_label;

void refresh_all_buttons() {
  for (int i = 0; i < button_map.size(); i++) {
    lv_style_set_border_color(button_map.at(i).style, lv_color_white());
    lv_style_set_text_color(button_map.at(i).style, lv_color_white());
  }

  if (color == 0) {
    lv_style_set_border_color(button_map.at(0).style, lv_color_hex(0xFF3131));
    lv_style_set_text_color(button_map.at(0).style, lv_color_hex(0xFF3131));
  } else if (color == 1) {
    lv_style_set_border_color(button_map.at(1).style, lv_color_hex(0x00D2FF));
    lv_style_set_text_color(button_map.at(1).style, lv_color_hex(0x00D2FF));
  }

  if (autonType == 0) {
    lv_style_set_border_color(button_map.at(2).style, lv_color_hex(0x39FF14));
    lv_style_set_text_color(button_map.at(2).style, lv_color_hex(0x39FF14));
  } else if (autonType == 1) {
    lv_style_set_border_color(button_map.at(3).style, lv_color_hex(0x39FF14));
    lv_style_set_text_color(button_map.at(3).style, lv_color_hex(0x39FF14));
  } else if (autonType == 2) {
    lv_style_set_border_color(button_map.at(4).style, lv_color_hex(0x39FF14));
    lv_style_set_text_color(button_map.at(4).style, lv_color_hex(0x39FF14));
  }

  if (matchType == 0) {
    lv_style_set_border_color(button_map.at(5).style, lv_color_hex(0x39FF14));
    lv_style_set_text_color(button_map.at(5).style, lv_color_hex(0x39FF14));
  } else if (matchType == 1) {
    lv_style_set_border_color(button_map.at(6).style, lv_color_hex(0x39FF14));
    lv_style_set_text_color(button_map.at(6).style, lv_color_hex(0x39FF14));
  } else if (matchType == 2) {
    lv_style_set_border_color(button_map.at(7).style, lv_color_hex(0x39FF14));
    lv_style_set_text_color(button_map.at(7).style, lv_color_hex(0x39FF14));
  }

  if (withAllianceStake == 0) {
    lv_style_set_border_color(button_map.at(8).style, lv_color_hex(0x39FF14));
    lv_style_set_text_color(button_map.at(8).style, lv_color_hex(0x39FF14));
  } else if (withAllianceStake == 1) {
    lv_style_set_border_color(button_map.at(9).style, lv_color_hex(0x39FF14));
    lv_style_set_text_color(button_map.at(9).style, lv_color_hex(0x39FF14));
  }

  if (riskLevel == 0) {
    lv_style_set_border_color(button_map.at(10).style, lv_color_hex(0x39FF14));
    lv_style_set_text_color(button_map.at(10).style, lv_color_hex(0x39FF14));
  } else if (riskLevel == 1) {
    lv_style_set_border_color(button_map.at(11).style, lv_color_hex(0x39FF14));
    lv_style_set_text_color(button_map.at(11).style, lv_color_hex(0x39FF14));
  }

  for (int i = 0; i < button_map.size(); i++) {
    if (!lv_obj_has_flag(button_map.at(i).button, LV_OBJ_FLAG_HIDDEN)) {
      lv_obj_add_flag(button_map.at(i).button, LV_OBJ_FLAG_HIDDEN);
      lv_obj_clear_flag(button_map.at(i).button, LV_OBJ_FLAG_HIDDEN);
    }
  }
}

static void event_handler(lv_event_t * e) {
  lv_event_code_t code = lv_event_get_code(e);
  lv_obj_t * obj = lv_event_get_target(e);

  if (code == LV_EVENT_CLICKED) {
    int index = lv_obj_get_index(obj);
    
    switch (index) {
      case 0:
        // printf("Red\n");
        color = 0;
        break;
      case 1:
        // printf("Blue\n");
        color = 1;
        break;
      case 2:
        // printf("AWP\n");
        autonType = 0;
        break;
      case 3:
        // printf("Zone 1\n");
        autonType = 1;
        break;
      case 4:
        // printf("Zone 2\n");
        autonType = 2;
        break;
      case 5:
        // printf("Quals\n");
        matchType = 0;
        break;
      case 6:
        // printf("Elims\n");
        matchType = 1;
        break;
      case 7:
        // printf("Skills\n");
        matchType = 2;
        break;
      case 8:
        // printf("No Alliance Stake\n");
        withAllianceStake = 0;
        break;
      case 9:
        // printf("Alliance Stake\n");
        withAllianceStake = 1;
        break;
      case 10:
        // printf("Safe Auton\n");
        riskLevel = 0;
        break;
      case 11:
        // printf("Rush Auton\n");
        riskLevel = 1;
        break;
    }

    refresh_all_buttons();
  }
}

void create_button(std::string button_text, int width, int height, int x, int y) {
  lv_style_t * style = new lv_style_t();
  lv_style_init(style);
  lv_style_set_bg_color(style, lv_color_black());
  lv_style_set_border_width(style, 2);
  lv_style_set_border_color(style, lv_color_white());

  lv_obj_t * btn = lv_btn_create(lv_scr_act());
  lv_obj_add_event_cb(btn, event_handler, LV_EVENT_ALL, NULL);
  lv_obj_align(btn, LV_ALIGN_TOP_LEFT, x, y);
  lv_obj_set_size(btn, width, height);
  lv_obj_add_style(btn, style, 0);

  lv_obj_t * label = lv_label_create(btn);
  lv_label_set_text(label, button_text.c_str());
  lv_obj_center(label);

  lvgl_button button = { btn, label, style };
  button_map.push_back(button);
}

void lvgl_screen_init() {
  // leaking memory rn
  create_button("Red", 230, 30, 5, 5);
  create_button("Blue", 230, 30, 245, 5);
  
  create_button("AWP", 150, 30, 5, 40);
  create_button("Negative", 150, 30, 160, 40);
  create_button("Positive", 150, 30, 315, 40);

  create_button("Quals", 150, 30, 5, 75);
  create_button("Elims", 150, 30, 160, 75);
  create_button("Skills", 150, 30, 315, 75);

  create_button("No Alliance", 230, 30, 245, 110);
  create_button("Alliance", 230, 30, 5, 110);

  create_button("Safe", 230, 30, 245, 145);
  create_button("Rush", 230, 30, 5, 145);

  stats_label = lv_label_create(lv_scr_act());
  lv_label_set_text(stats_label, "Stats Label is Disabled.");
  lv_obj_center(stats_label);
  lv_obj_align(stats_label, LV_ALIGN_TOP_LEFT, 5, 200);

  refresh_all_buttons();
}