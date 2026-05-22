#include <lcom/lcf.h>

#include "timer.h"
#include "utils.h"
#include "graphics_card.h"

#include "control/game.h"
#include "main_menu.h"

int ipc_status;
message msg;
int r;

uint8_t timer_bit_no;

GameState state;
bool state_switch = false;

int game_init() {
    if (access_vram_buffer(VBE_MODE_8_8_8) != OK) {
        return 1;
    }

    if (set_video_mode(VBE_MODE_8_8_8) != OK) {
        return 1;
    }

    if ((r = timer_subscribe_int(&timer_bit_no)) != 0) {
        return 1;
    }

    state = MAIN_MENU;
    state_switch = true;

    return 0;
}

int game_exit() {
    if (vg_exit() != OK) {
        return 1;
    }

    if ((r = timer_unsubscribe_int()) != 0) {
        return 1;
    }
    return 0;
}

GameState game_get_state(){
    return state;
}

void game_set_state(GameState new_state){
    state = new_state;
}

int game_tick() {
    /* Get a request message. */
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
        return 0;
    }
    if (is_ipc_notify(ipc_status)) { /* received notification */
        switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE: /* hardware interrupt notification */
            if (msg.m_notify.interrupts &
                BIT(timer_bit_no)) { /* subscribed interrupt */
                               /* process it */
                timer_int_handler();
            }
            break;
        default:
            break; /* no other notifications expected: do nothing */
        }
    } else { /* received a standard message, not a notification */
        /* no standard messages expected: do nothing */
    }

    switch (state) {
    case MAIN_MENU:
        if (state_switch) { draw_bg(); state_switch = false;}

        if (get_int_counter() >= (int)(5 * sys_hz())) {
            game_set_state(PLAYING); 
            state_switch = true;
            set_int_counter(0);
        }
        break;

    case PLAYING:
        if (state_switch) {
            vg_draw_hline(50, 50, 100,
                          0x0000FF);
            state_switch = false;
        }

        if (get_int_counter() >= (int)(5 * sys_hz())) {
            game_set_state(EXIT);
        }
        break;
        
    default:
        break;
    }

    return 0;
}
