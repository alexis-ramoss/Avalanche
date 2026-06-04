#include <lcom/lcf.h>
#include "button_model.h"
#include "main_menu_ui.h"

static button buttons[MAIN_MENU_BUTTON_COUNT];

static uint8_t btn_count = 0;

int add_button(position pos, uint16_t width, uint16_t height, ButtonAction action) {
    return init_button(&buttons[btn_count++], pos, width, height, action);
}

int init_main_menu_ui() {
    btn_count = 0;
    int r = 0;
    r |= add_button((position) {400, 300}, 200, 40, ACTION_START);
    return r;
}

int on_button_press(uint16_t x, uint16_t y, bool is_pressed) {
    for(size_t i = 0; i < MAIN_MENU_BUTTON_COUNT; i++) {
        button* ptr = &buttons[i];

        if (!is_collision(ptr, x, y))
            continue;

        if (is_pressed) { // press
            press_putton(ptr);
            break;
        } else if (release_button(ptr)) { // release
            return get_button_action(ptr);
        }
    }

    return -1;
}

button* get_main_menu_buttons() { return buttons; }
