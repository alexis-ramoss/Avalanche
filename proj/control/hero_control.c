#include <lcom/lcf.h>

#include "hero_control.h"
#include "hero_model.h"
#include "game.h"
#include "kbd_scancodes.h"

static bool is_key_A_pressed = false;
static bool is_key_D_pressed = false;

void hero_action(uint8_t scancode){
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
    default:
        break;
    }
}

void hero_control_process_movement() {
    if (is_key_A_pressed && !is_key_D_pressed) {
        hero_set_accelaration(-HERO_ACCELERATION, 0.0f);
    } else if (is_key_D_pressed && !is_key_A_pressed) {
        hero_set_accelaration(HERO_ACCELERATION, 0.0f);
    } else {
        hero_set_accelaration(0.0f, 0.0f);
    }
}
