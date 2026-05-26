#include <lcom/lcf.h>

#include "timer.h"
#include "utils.h"
#include "graphics_card.h"

#include "game.h"
#include "main_menu.h"
#include "arena.h"
#include "hero_view.h"

int ipc_status;
message msg;
int r;

uint8_t timer_bit_no;

GameState state;

int game_init() {
    if (access_vram_buffer(VBE_MODE_8_8_8) != OK) {
        return 1;
    }

    if (set_video_mode(VBE_MODE_8_8_8) != OK) {
        return 1;
    }

    if ((r = timer_subscribe_int(&timer_bit_no)) != OK) {
        return 1;
    }

    state = MAIN_MENU;

    return 0;
}

int game_exit() {
    if (vg_exit() != OK) {
        return 1;
    }

    if ((r = timer_unsubscribe_int()) != OK) {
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
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != OK) {
        return 1;
    }
    if (is_ipc_notify(ipc_status)) { /* received notification */
        switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE: /* hardware interrupt notification */
            if (msg.m_notify.interrupts &
                BIT(timer_bit_no)) { /* subscribed interrupt */
                               /* process it */
                timer_int_handler();

                if (get_int_counter() % FPS == 0) {
                    switch (state) {
                        case MAIN_MENU:
                            if (draw_bg() != OK)
                                return 1;

                            if (get_int_counter() % (5 * sys_hz()) == 0) {
                                game_set_state(PLAYING);
                            }
                            break;

                        case PLAYING:
                            if (draw_arena() != OK)
                                return 1;
                            if (draw_hero(100, 100, 1) != OK)
                                return 1;

                            if (get_int_counter() % (5 * sys_hz()) == 0) {
                                game_set_state(EXIT);
                            }
                            break;

                        default:
                            break;
                    }
                }
            }
            break;
        default:
            break; /* no other notifications expected: do nothing */
        }
    } else { /* received a standard message, not a notification */
        /* no standard messages expected: do nothing */
    }

    return 0;
}
