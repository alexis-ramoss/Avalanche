#include <lcom/lcf.h>

#include "setting_model.h"
#include "display_text.h"



int draw_setting(setting* setting) {
    position pos = setting->pos;

    if(draw_text(setting->title, pos.x, pos.y, SMALL_FONT_W , 0x2F4A6D))
        return 1;

    uint16_t offset = SMALL_FONT_W * 12;

    if(draw_text(setting->options[setting->selected], pos.x + offset, pos.y, SMALL_FONT_W, 0x5AA9FF)) {
        return 1;
    }
    return 0;
}

