#include <lcom/lcf.h>

#include "button.h"
#include "position.h"

struct button {

    bool isPressed;
    ButtonAction action;
    position pos;
    // might be replaced by sprite struct
    xpm_image_t *img;

};

int init_button(button* button, position pos, xpm_image_t* img, ButtonAction action) {
    button->pos = pos;
    button->img = img;
    button->action = action;
    return 0;
}

ButtonAction get_button_action(button* button) { return button->action; }

xpm_image_t* get_button_img(button* button) { return button->img; }

position get_position(button* button) { return button->pos; }

bool is_collision(button* button, uint16_t x, uint16_t y) {
    return button->pos.x + button->img->width / 2 >= x 
    && button->pos.x - button->img->width / 2 <= x 
    && button->pos.y + button->img->height / 2 >= y 
    && button->pos.y - button->img->height / 2 <= y; 
}

void press_putton(button* button) {
    button->isPressed = true;
}

bool release_button(button* button) {
    if (button->isPressed) {
        button->isPressed = false;
        return true;
    }
    return false;
}

