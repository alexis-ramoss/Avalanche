#include <lcom/lcf.h>

#include <strings.h>

#include "graphics_card.h"
#include "hero_view.h"

#include "assets/hero/hero1.xpm"


int(draw_hero)(int x, int y, char sprite_num){
    xpm_map_t sprites[] = { (xpm_map_t)hero1_xpm };

    xpm_image_t img;

    uint8_t *pixmap = xpm_load((xpm_map_t)sprites[sprite_num - 1], XPM_8_8_8, &img);

    if (pixmap == NULL) {
        return 1;
    }

    img.bytes = pixmap;
    if (vg_draw_img(x, y, img) != OK) {
        return 1;
    }

    return 0;
}
