#include <lcom/lcf.h>
#include "button_model.h"
#include "main_menu_ui.h"

static button buttons[MAIN_MENU_BUTTON_COUNT];

static size_t btn_count = 0;

int add_button(position pos, uint16_t width, uint16_t height, ButtonAction action) {
    return init_button(&buttons[btn_count++], pos, width, height, action);
}

int init_main_menu_ui() {
    btn_count = 0;
    int r = 0;
    r |= add_button((position) {400, 280}, 300, 100, ACTION_START);
    r |= add_button((position) {400, 385}, 300, 100, ACTION_SETTINGS);
    r |= add_button((position) {400, 490}, 300, 100, ACTION_EXIT);
    return r;
}

int on_button_press(uint16_t x, uint16_t y, bool is_pressed) {
    int action = -1;

    for (size_t i = 0; i < btn_count; i++) {
        button *ptr = &buttons[i];
        bool colliding = is_button_collision(ptr, x, y);

        if (is_pressed) {
            if (colliding) {
                press_button(ptr);
            }

        } else if (release_button(ptr) && colliding) {
                action = get_button_action(ptr);
        }
    }

    return action;
}

void update_button_hover(uint16_t x, uint16_t y) {
    for (size_t i = 0; i < btn_count; i++) {
        buttons[i].isHovered = is_button_collision(&buttons[i], x, y);
    }
}

button* get_main_menu_buttons() { return buttons; }

size_t get_main_menu_button_count() { return btn_count; }
