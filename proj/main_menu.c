#include <lcom/lcf.h>

#include "include/main_menu.h"
#include "../lab5/graphics_card.h"
#include "assets/snowy_mountains.h"

int(draw_bg)(){
    xpm_image_t pixmap;

    xpm_load((xpm_map_t)snowy_mountains_xpm, XPM_INDEXED, &pixmap);

    if (vg_draw_img(0, 0, pixmap) != OK) {
        printf("drawing image failed\n");
    }

    return 0;
}
