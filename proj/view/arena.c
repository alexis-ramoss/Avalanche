#include <lcom/lcf.h>

#include <stdlib.h>
#include "assets/snow_arena.xpm"
#include "graphics_card.h"
#include "arena.h"

static xpm_image_t img;

int load_arena() {
    uint8_t *pixmap = xpm_load((xpm_map_t)snow_arena_xpm, XPM_8_8_8, &img);

    if (pixmap == NULL) {
        return 1;
    }

    img.bytes = pixmap;

    return 0;
}

void unload_arena() {
    if (img.bytes) {
        free(img.bytes);
        img.bytes = NULL;
    }
}

int draw_arena() {
    if (vg_draw_img(0, 0, img) != OK) {
        return 1;
    }

    return 0;
}
