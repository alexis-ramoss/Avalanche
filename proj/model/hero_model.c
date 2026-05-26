#include <lcom/lcf.h>

#include "hero_model.h"

static Hero hero;

void hero_init(int x, int y) {
    hero.x = x;
    hero.y = y;
    hero.sprite_num = 1;
}

void hero_move(int dx, int dy) {
    hero.x += dx;
    hero.y += dy;
}


Hero* get_hero() {
    return &hero;
}
