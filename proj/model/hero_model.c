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
    hero.weapon_offset = 0;
    hero.sprite_num = 1;
    hero.animation_timer = 0;
    hero.flipped = false;
}

hero_t* get_hero() {
    return &hero;
}

int get_weapon_offset() { return get_hero()->weapon_offset; }

void set_weapon_offset(int offset) { get_hero()->weapon_offset = offset; }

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

    if (hero.vx > 0) {
        hero.flipped = true;
    } else if (hero.vx < 0) {
        hero.flipped = false;
    }

    if (hero.vx != 0.0f || hero.vy != 0.0f) {
        hero.animation_timer++;
        if (hero.animation_timer >= (int)(ANIMATION_SPEED * ((float)FPS / (float)sys_hz()))) {
            hero.sprite_num = (hero.sprite_num % HERO_SPRITE_NUM) + 1;
            hero.animation_timer = 0;
        }
    } else {
        hero.sprite_num = 1;
        hero.animation_timer = 0;
    }

    
    if (hero.x < 0) hero.x = 0;
    if (hero.x + HERO_WIDTH > H_RES) hero.x = H_RES - HERO_WIDTH;
    if (hero.y < 0) hero.y = 0;
    if (hero.y + HERO_HEIGHT > V_RES) hero.y = V_RES - HERO_HEIGHT;
}
