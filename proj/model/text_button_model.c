

#include <lcom/lcf.h>
#include "position.h"
#include "text_button_model.h"
#include "display_text.h"

int init_text_button(text_button* button, const char* text, uint32_t color, position pos, uint16_t size, ButtonAction action) {
    if (button == NULL) {
        return 1;
    }
    uint16_t length = 0;
    while(text[length]) length++;
    
    button->width = size * length;
    button->height = size == SMALL_FONT_W ? SMALL_FONT_H : LARGE_FONT_H;
    button->text = text;
    button->pos = pos;
    button->color = color;
    button->action = action;
    return 0;
}

bool is_text_button_collision(text_button* button, uint16_t x, uint16_t y) {
    int left   = (int)button->pos.x - button->width / 2;
    int right  = (int)button->pos.x + button->width / 2;
    int top    = (int)button->pos.y - button->height / 2;
    int bottom = (int)button->pos.y + button->height / 2;

    return x >= left && x <= right && y >= top && y <= bottom;
}

void press_text_button(text_button* button) {
    button->isPressed = true;
}

bool release_text_button(text_button* button) {
    if (button->isPressed) {
        button->isPressed = false;
        // effective release
        return true;
    }
    // button was not pressed
    return false;
}
