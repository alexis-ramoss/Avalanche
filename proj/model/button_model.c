#include <lcom/lcf.h>

#include "button_model.h"
#include "position.h"

int init_button(button* button, position pos, uint16_t width, uint16_t height, ButtonAction action) {
    if (button == NULL) {
        return 1;
    }
    button->pos = pos;
    button->action = action;
    button->height = height;
    button->width = width;
    return 0;
}

ButtonAction get_button_action(button* button) { return button->action; }

uint16_t get_width(button* button) { return button->width; }

uint16_t get_height(button* button) { return button->height; }

position get_position(button* button) { return button->pos; }

bool is_button_collision(button* button, uint16_t x, uint16_t y) {
    int left   = (int)button->pos.x - button->width / 2;
    int right  = (int)button->pos.x + button->width / 2;
    int top    = (int)button->pos.y - button->height / 2;
    int bottom = (int)button->pos.y + button->height / 2;

    return x >= left && x <= right && y >= top && y <= bottom;
}

void press_button(button* button) {
    button->isPressed = true;
}

bool release_button(button* button) {
    if (button->isPressed) {
        button->isPressed = false;
        // effective release
        return true;
    }
    // button was not pressed
    return false;
}

