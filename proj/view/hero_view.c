#include <lcom/lcf.h>

#include <stdlib.h>
#include <strings.h>

#include "graphics_card.h"
#include "hero_view.h"

#include "assets/hero/hero1.xpm"

static xpm_image_t img;

int load_hero(){
    uint8_t *pixmap = xpm_load((xpm_map_t)hero1_xpm, XPM_8_8_8, &img);

    if (pixmap == NULL) {
        return 1;
    }

    img.bytes = pixmap;

    return 0;
}

void unload_hero() {
    if (img.bytes) {
        free(img.bytes);
        img.bytes = NULL;
    }
}

int draw_hero(int x, int y, char sprite_num) {
    if (vg_draw_img(x, y, img) != OK) {
        return 1;
    }

    return 0;
}
