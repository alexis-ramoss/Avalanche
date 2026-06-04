#include <lcom/lcf.h>
#include "graphics_card.h"
#include "assets/start_btn.xpm"
#include "button_view.h"
#include "button_model.h"

static xpm_image_t img_btn_start;

int load_buttons() {
    uint8_t *pixmap = xpm_load((xpm_map_t)start_btn_xpm, XPM_8_8_8, &img_btn_start);

    if (pixmap == NULL) {
        return 1;
    }

    return 0;
}

void unload_buttons() {
    if (img_btn_start.bytes) {
        free(img_btn_start.bytes);
        img_btn_start.bytes = NULL;
    }
}

int draw_button(button* button) {
    xpm_image_t img;

    switch(get_button_action(button)) {
        case START:
        default:
            img = img_btn_start; 
    }

    position pos = get_position(button);
    if (vg_draw_sprite(pos.x - get_width(button) / 2 , pos.y + get_height(button) / 2, img) != OK) {
        return 1;
    }
    return 0;
}
