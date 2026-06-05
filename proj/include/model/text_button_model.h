#ifndef _TEXT_BUTTON_MODEL_H_
#define _TEXT_BUTTON_MODEL_H_

#include <lcom/lcf.h>
#include "position.h"
#include "button_model.h"

typedef struct text_button {
    uint16_t width, height;
    bool isPressed;
    ButtonAction action;
    position pos;
    const char* text;
    uint32_t color;
} text_button;

int init_text_button(text_button* button, const char* text, uint32_t color, position pos, uint16_t size, ButtonAction action);

bool is_text_button_collision(text_button* button, uint16_t x, uint16_t y);

void press_text_button(text_button* button);

bool release_text_button(text_button* button);


#endif /* _TEXT_BUTTON_MODEL_H_ */
