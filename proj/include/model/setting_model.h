#ifndef _SETTING_UI_H_
#define _SETTING_UI_H_

#include <stdint.h>
#include "button_model.h"

typedef struct setting {
    const char *title;
    const char **options;
    bool isPressed;
    position pos;
    uint8_t option_count;
    uint8_t selected;
    uint16_t width;
    uint16_t height;
    ButtonAction action;
} setting;

int init_setting(setting* setting, const char* title, const char** options, uint8_t count, uint8_t selected, position pos, uint16_t width, uint16_t height, ButtonAction action);

bool is_setting_collision(setting* setting, uint16_t x, uint16_t y);

void press_setting(setting* setting);

bool release_setting(setting* setting);

#endif /* _SETTING_H_ */
