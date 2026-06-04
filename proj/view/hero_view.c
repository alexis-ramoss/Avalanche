#include <lcom/lcf.h>

#include <stdlib.h>
#include <strings.h>

#include "graphics_card.h"
#include "hero_view.h"

#include "assets/hero/hero1.xpm"
#include "assets/hero/hero2.xpm"
#include "assets/hero/hero3.xpm"
#include "assets/hero/harpoon.xpm"

static xpm_image_t hero_sprites[3];
static xpm_image_t img_weapon;

int load_hero(){
    xpm_map_t maps[] = {(xpm_map_t)hero1_xpm, (xpm_map_t)hero2_xpm, (xpm_map_t)hero3_xpm};
    
    for (int i = 0; i < 3; i++) {
        uint8_t *pixmap = xpm_load(maps[i], XPM_8_8_8, &hero_sprites[i]);

        if (pixmap == NULL) {
            return 1;
        }

        hero_sprites[i].bytes = pixmap;
    }
    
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
    for (int i = 0; i < 3; i++) {
        if (hero_sprites[i].bytes) {
            free(hero_sprites[i].bytes);
            hero_sprites[i].bytes = NULL;
        }
    }
}

void unload_weapon() {
    if (img_weapon.bytes) {
        free(img_weapon.bytes);
        img_weapon.bytes = NULL;
    }
}

int draw_hero(int x, int y, char sprite_num, bool flipped) {
    if (flipped) {
        if (vg_draw_sprite_flipped(x, y, hero_sprites[sprite_num - 1]) != OK) {
            return 1;
        }
    }
    else {
        if (vg_draw_sprite(x, y, hero_sprites[sprite_num - 1]) != OK) {
            return 1;
        }
    }

    return 0;
}

int draw_weapon(int x, int y, int height) {
    int original_height = img_weapon.height;
    if (height < original_height) img_weapon.height = height;

    int r = vg_draw_sprite(x, y, img_weapon);

    img_weapon.height = original_height;

    if (r != OK) {
        return 1;
    }
    return 0;
}
