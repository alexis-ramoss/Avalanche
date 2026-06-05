#include <lcom/lcf.h>

#include "button_model.h"
#include "setting_model.h"
#include "position.h"

int init_setting(setting* setting, const char* title, const char** options, uint8_t count, uint8_t selected, 
                 position pos, uint16_t width, uint16_t height, ButtonAction action) {

    if (setting == NULL) {
        return 1;
    }
    setting->title = title;
    setting->options = options;
    setting->option_count = count;
    setting->selected = selected;
    setting->pos = pos;
    setting->action = action;
    setting->height = height;
    setting->width = width;
    return 0;
}

bool is_setting_collision(setting* setting, uint16_t x, uint16_t y) {
    int left   = (int)setting->pos.x;
    int right  = (int)setting->pos.x + setting->width;
    int top    = (int)setting->pos.y;
    int bottom = (int)setting->pos.y + setting->height;

    return x >= left && x <= right && y >= top && y <= bottom;
}

void press_setting(setting* setting) {
    setting->isPressed = true;
}

bool release_setting(setting* setting) {
    if (setting->isPressed) {
        setting->isPressed = false;
        setting->selected = (setting->selected + 1) % setting->option_count;
        // effective release
        return true;
    }
    // button was not pressed
    return false;
}

