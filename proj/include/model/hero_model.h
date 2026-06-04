#ifndef _HERO_MODEL_H_
#define _HERO_MODEL_H_

#include <stdbool.h>
#include <stdint.h>

#define HERO_WIDTH 60
#define HERO_HEIGHT 80
#define HERO_MAX_SPEED 5.0f
#define HERO_ACCELERATION 0.5f
#define HERO_DECELERATION 0.3f
#define HERO_STOP_THRESHOLD 0.1f
#define HERO_SPRITE_NUM 3

#define WEAPON_MAX_HEIGHT 400

#define ANIMATION_SPEED 14

typedef struct {
    float x, y;
    float vx, vy;
    float ax, ay;
    bool weapon_fired;
    int weapon_offset;
    int sprite_num;
    int animation_timer;
    bool flipped;
} hero_t;


void hero_init(float x, float y);

hero_t *get_hero();

int get_weapon_offset();

void set_weapon_offset(int offset);

void hero_set_accelaration(float ax, float ay);

void hero_set_weapon_fired(bool fired);

void hero_update_physics();

#endif // _HERO_MODEL_H_
