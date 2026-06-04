#ifndef _MAIN_MENU_UI_H_
#define _MAIN_MENU_UI_H_

#include <stdint.h>
#include "button_model.h"

#define MAIN_MENU_BUTTON_COUNT 3

int init_main_menu_ui();

int on_button_press(uint16_t x, uint16_t y, bool is_pressed);

void update_button_hover(uint16_t x, uint16_t y);

size_t get_main_menu_button_count();

button* get_main_menu_buttons();

#endif /* _MAIN_MENU_UI_H_ */
