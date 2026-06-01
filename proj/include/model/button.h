#ifndef _BUTTON_H_
#define _BUTTON_H_

#include "position.h"

typedef struct button button;

typedef enum {
    START,
    EXIT,
    SETTINGS,
} ButtonAction;

int init_button(button* button, position pos, xpm_image_t* img, ButtonAction action);

ButtonAction get_button_action(button* button);

xpm_image_t* get_button_img(button* button);

position get_position(button* button);

bool is_collision(button* button, uint16_t x, uint16_t y);

void press_putton(button* button);

bool release_button(button* button);

#endif /* _BUTTON_H_ */
