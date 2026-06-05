#ifndef _BUTTON_MODEL_H_
#define _BUTTON_MODEL_H_

#include "position.h"

typedef enum {
    ACTION_START,
    ACTION_EXIT,
    ACTION_SETTINGS,
    ACTION_FPS,
    ACTION_SOUND,
    ACTION_DIFFICULTY,
    ACTION_BACK,
    ACTION_CURSOR,
} ButtonAction;

typedef struct button {
    uint16_t width, height;
    bool isPressed;
    bool isHovered;
    ButtonAction action;
    position pos;
} button;

int init_button(button* button, position pos, uint16_t width, uint16_t height, ButtonAction action);

ButtonAction get_button_action(button* button);

uint16_t get_width(button* button);

uint16_t get_height(button* button);

position get_position(button* button);

bool is_button_collision(button* button, uint16_t x, uint16_t y);

void press_button(button* button);

bool release_button(button* button);


#endif /* _BUTTON_MODEL_H_ */
