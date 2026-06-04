#include <lcom/lcf.h>
#include "assets/start_btn.xpm"
#include "button_view.h"
#include "button_model.h"

static xpm_image_t img_btn_start;

int load_buttons() {
    uint8_t *pixmap = xpm_load((xpm_map_t)start_btn_xpm, XPM_8_8_8, &img_button_start);

    if (pixmap == NULL) {
        return 1;
    }

    return 0;
}

void unload_buttons() {
    if (img_button_start.bytes) {
        free(img_cursor.bytes);
        img_cursor.bytes = NULL;
    }
}

int draw_button(button* button) {
    switch(get_action(button)) {
        case 
    }
    if (vg_draw_img(0, 0,  ) != OK) {
        return 1;
    }
    return 0;
}