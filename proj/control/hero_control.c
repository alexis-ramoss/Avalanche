#include <lcom/lcf.h>

#include "hero_control.h"
#include "hero_model.h"
#include "game.h"
#include "kbd_scancodes.h"

int hero_action(uint8_t scancode){
    switch (scancode) {
    case SCAN_MAKE_D:
        hero_move(1, 0);
        break;
    case SCAN_MAKE_A:
        hero_move(-1, 0);
        break;
    default:
        break;
    }

    return 0;
}
