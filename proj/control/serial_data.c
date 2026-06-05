#include <lcom/lcf.h>

#include "hero_control.h"
#include "game.h"

static int serial_state = 0;
static uint8_t remote_scancode = 0;

void process_serial_data(uint8_t data) {
    if (serial_state == 0) {
        if (data == 'K') {
            serial_state = 1;
        }
    } else if (serial_state == 1) {
        remote_scancode = data;
        if (game_get_state() == MULTIPLAYER) {
            hero_action(remote_scancode); // Delegate remote KBD input
        }
        serial_state = 0;
    } 
}
