#include <lcom/lcf.h>

#include "main_menu.h"
#include "graphics_card.h"
#include "assets/snowy_mountains.xpm"


static xpm_image_t* bg_img;

int init_main_menu() {
    xpm_image_t img;

    uint8_t *pixmap = xpm_load((xpm_map_t)snowy_mountains_xpm, XPM_8_8_8, &img);

    if (pixmap == NULL) {
        printf("loading image failed\n");
        return 1;
    }

    bg_img = &img;
    return 0;
}

int(draw_bg)(){

    if(bg_img == NULL) {
        printf("main menu not initiated");
        return 1;
    }

    if (vg_draw_img_bytes(0, 0, bg_img->width, bg_img->height, bg_img->bytes) != OK) {
        printf("drawing image failed\n");
    }

    return 0;
}
