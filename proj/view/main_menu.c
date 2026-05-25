#include <lcom/lcf.h>

#include "main_menu.h"
#include "graphics_card.h"
#include "assets/snowy_mountains.xpm"

int(draw_bg)(){
    xpm_image_t img;

    uint8_t *pixmap = xpm_load((xpm_map_t)snowy_mountains_xpm, XPM_8_8_8, &img);

    if (pixmap == NULL) {
        printf("loading image failed\n");
    }

    img.bytes = pixmap;
    if (vg_draw_img(0, 0, img) != OK) {
        printf("drawing image failed\n");
    }

    return 0;
}

int draw_buttons
