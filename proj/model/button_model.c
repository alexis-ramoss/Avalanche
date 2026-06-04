#include <lcom/lcf.h>

#include "button_model.h"
#include "position.h"

struct button {
    uint16_t width, height;
    bool isPressed;
    ButtonAction action;
    position pos;
};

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

bool is_collision(button* button, uint16_t x, uint16_t y) {
    return button->pos.x + button->width / 2 >= x 
    && button->pos.x - button->width / 2 <= x 
    && button->pos.y + button->height / 2 >= y 
    && button->pos.y - button->height / 2 <= y; 
}

void press_putton(button* button) {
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

