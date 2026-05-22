#include <lcom/lcf.h>

#include "assets/snow_arena.xpm"
#include "graphics_card.h"
#include "arena.h"

int(draw_arena)() {
    xpm_image_t img;

    uint8_t *pixmap = xpm_load((xpm_map_t)snow_arena_xpm, XPM_8_8_8, &img);

    if (pixmap == NULL) {
        return 1;
    }

    img.bytes = pixmap;
    if (vg_draw_img(0, 0, img) != OK) {
        return 1;
    }

    return 0;
}
