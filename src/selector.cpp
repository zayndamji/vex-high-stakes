#include "main.h"

typedef struct {
  lv_obj_t * button;
  lv_obj_t * label;
  lv_style_t * style;
} lvgl_button;

std::vector<lvgl_button> button_map;

void refresh_button(int index) {
  lv_obj_add_flag(button_map.at(index).button, LV_OBJ_FLAG_HIDDEN);
  lv_obj_clear_flag(button_map.at(index).button, LV_OBJ_FLAG_HIDDEN);
}

static void event_handler(lv_event_t * e) {
  lv_event_code_t code = lv_event_get_code(e);
  lv_obj_t * obj = lv_event_get_target(e);

  if (code == LV_EVENT_CLICKED) {
    int index = lv_obj_get_index(obj);
    
    if (index == 0) {
      printf("Match\n");
      lv_style_set_border_color(button_map.at(0).style, lv_color_hex(0x39FF14));
      lv_style_set_text_color(button_map.at(0).style, lv_color_hex(0x39FF14));
      lv_style_set_border_color(button_map.at(1).style, lv_color_white());
      lv_style_set_text_color(button_map.at(1).style, lv_color_white());
      refresh_button(0);
      refresh_button(1);
    } else if (index == 1) {
      printf("Skills\n");
      lv_style_set_border_color(button_map.at(1).style, lv_color_hex(0x39FF14));
      lv_style_set_text_color(button_map.at(1).style, lv_color_hex(0x39FF14));
      lv_style_set_border_color(button_map.at(0).style, lv_color_white());
      lv_style_set_text_color(button_map.at(0).style, lv_color_white());
      refresh_button(0);
      refresh_button(1);
    }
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
  create_button("Match", 150, 50, 10, 5);
  create_button("Skills", 150, 50, 165, 5);
}