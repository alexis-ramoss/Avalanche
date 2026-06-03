#include <lcom/lcf.h>

#include <stdlib.h>
#include <strings.h>

#include "graphics_card.h"
#include "hero_view.h"

#include "assets/hero/hero1.xpm"
#include "assets/hero/harpoon.xpm"

static xpm_image_t img_hero;
static xpm_image_t img_weapon;

int load_hero(){
    uint8_t *pixmap = xpm_load((xpm_map_t)hero1_xpm, XPM_8_8_8, &img_hero);

    if (pixmap == NULL) {
        return 1;
    }

    img_hero.bytes = pixmap;

    return 0;
}

int load_weapon() {
    uint8_t *pixmap = xpm_load((xpm_map_t)harpoon_xpm, XPM_8_8_8, &img_weapon);

    if (pixmap == NULL) {
        return 1;
    }

    img_weapon.bytes = pixmap;

    return 0;
}

void unload_hero() {
    if (img_hero.bytes) {
        free(img_hero.bytes);
        img_hero.bytes = NULL;
    }
}

void unload_weapon() {
    if (img_weapon.bytes) {
        free(img_weapon.bytes);
        img_weapon.bytes = NULL;
    }
}

int draw_hero(int x, int y, char sprite_num) {
    if (vg_draw_sprite(x, y, img_hero) != OK) {
        return 1;
    }

    return 0;
}

int draw_weapon(int x, int y) {
    if (vg_draw_sprite(x, y, img_weapon) != OK) {
        return 1;
    }

    return 0;
}
