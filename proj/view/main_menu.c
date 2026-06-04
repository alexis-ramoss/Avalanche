#include <lcom/lcf.h>

#include <stdlib.h>
#include "main_menu.h"
#include "graphics_card.h"
#include "assets/snowy_mountains.xpm"


static xpm_image_t img;

int load_main_menu(){
    uint8_t *pixmap = xpm_load((xpm_map_t)snowy_mountains_xpm, XPM_8_8_8, &img);

    if (pixmap == NULL) {
        return 1;
    }

    img.bytes = pixmap;

    return 0;
}

void unload_main_menu() {
    if (img.bytes) {
        free(img.bytes);
        img.bytes = NULL;
    }
}
    
int draw_main_menu_bg(){
    if (vg_draw_img(0, 0, img) != OK) {
        return 1;
    }

    return 0;
}
