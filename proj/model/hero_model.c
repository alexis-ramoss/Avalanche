#include <lcom/lcf.h>

#include <math.h>

#include "game.h"
#include "hero_model.h"

static hero_t hero;

void hero_init(float x, float y) {
    hero.x = x;
    hero.y = y;
    hero.vx = 0.0f;
    hero.vy = 0.0f;
    hero.ax = 0.0f;
    hero.ay = 0.0f;
    hero.weapon_fired = false;
    hero.sprite_num = 1;
}

hero_t* get_hero() {
    return &hero;
}

void hero_set_accelaration(float ax, float ay){
    hero.ax = ax;
    hero.ay = ay;
}

void hero_set_weapon_fired(bool fired) {
    hero.weapon_fired = fired;
}


void hero_update_physics() {
    hero.vx += hero.ax;
    hero.vy += hero.ay;

    if (hero.ax == 0.0f) {
        if (hero.vx > HERO_STOP_THRESHOLD) {
            hero.vx -= HERO_DECELERATION;
            if (hero.vx < HERO_STOP_THRESHOLD)
                hero.vx = 0.0f;
        } else if (hero.vx < -HERO_STOP_THRESHOLD) {
            hero.vx += HERO_DECELERATION;
            if (hero.vx > -HERO_STOP_THRESHOLD)
                hero.vx = 0.0f;
        } else {
            hero.vx = 0.0f;
        }
    }

    if (hero.vx > HERO_MAX_SPEED) {
        hero.vx = HERO_MAX_SPEED;
    } else if (hero.vx < -HERO_MAX_SPEED) {
        hero.vx = -HERO_MAX_SPEED;
    }

    hero.x += hero.vx;
    hero.y += hero.vy;

    
    if (hero.x < 0) hero.x = 0;
    if (hero.x + HERO_WIDTH > H_RES) hero.x = H_RES - HERO_WIDTH;
    if (hero.y < 0) hero.y = 0;
    if (hero.y + HERO_HEIGHT > V_RES) hero.y = V_RES - HERO_HEIGHT;
}
