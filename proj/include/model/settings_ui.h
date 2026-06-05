#ifndef _SETTINGS_UI_H_
#define _SETTINGS_UI_H_

#include <stdint.h>
#include "setting_model.h"
#include "text_button_model.h"

#define SETTINGS_BUTTON_COUNT 3

int init_settings_ui();

int on_setting_press(uint16_t x, uint16_t y, bool is_pressed);

size_t get_setting_count();

setting* get_setting_buttons();

text_button* get_back_button();

#endif /* _SETTINGS_UI_H_ */
