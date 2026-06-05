#include <lcom/lcf.h>

#include "timer.h"

#include "hero_control.h"
#include "hero_model.h"
#include "game.h"
#include "kbd_scancodes.h"

static bool is_key_A_pressed = false;
static bool is_key_D_pressed = false;
static int weapon_fire_start = 0;


void hero_update() {
    if (get_hero()->weapon_fired) {
        int elapsed = get_int_counter() - weapon_fire_start;
        int total = (int)(sys_hz() / 2);

        if (elapsed > total) {
            get_hero()->weapon_fired = false;
            get_hero()->weapon_offset = 0;
        } else {
            get_hero()->weapon_offset = (WEAPON_MAX_HEIGHT * elapsed) / total;
        }
    } else {
        get_hero()->weapon_offset = 0;
    }

    hero_control_process_movement();
    hero_update_physics();
}

void hero_handle_key(uint8_t scancode) {
    switch (scancode) {
        case SCAN_MAKE_D:
            is_key_D_pressed = true;
            break;

        case SCAN_MAKE_A:
            is_key_A_pressed = true;
            break;

        case SCAN_BREAK_D:
            is_key_D_pressed = false;
            break;

        case SCAN_BREAK_A:
            is_key_A_pressed = false;
            break;

        case SCAN_MAKE_SPACE:
            if (!get_hero()->weapon_fired) {
                fire_weapon();
            }
            break;

        default:
            break;
    }
}

void hero_control_reset() {
    is_key_A_pressed = false;
    is_key_D_pressed = false;
}

void hero_control_process_movement() {
    if (is_key_A_pressed && !is_key_D_pressed) {
        get_hero()->ax = -HERO_ACCELERATION;
        get_hero()->ay = 0.0f;
    } else if (is_key_D_pressed && !is_key_A_pressed) {
        get_hero()->ax = HERO_ACCELERATION;
        get_hero()->ay = 0.0f;
    } else {
        get_hero()->ax = 0.0f;
        get_hero()->ay = 0.0f;
    }
}

void fire_weapon() {
    weapon_fire_start = get_int_counter();
    get_hero()->weapon_fired = true;
    get_hero()->weapon_offset = 0;
}
