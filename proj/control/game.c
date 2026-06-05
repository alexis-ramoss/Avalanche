#include <lcom/lcf.h>

#include "timer.h"
#include "kbd.h"
#include "utils.h"
#include "graphics_card.h"
#include "mouse.h"

#include "arena.h"
#include "button_model.h"
#include "button_view.h"
#include "cursor_model.h"
#include "cursor_view.h"
#include "display_text.h"
#include "game.h"
#include "hero_control.h"
#include "hero_model.h"
#include "hero_view.h"
#include "hud_model.h"
#include "hud_view.h"
#include "kbd_scancodes.h"
#include "main_menu.h"
#include "main_menu_ui.h"
#include "prefs.h"
#include "settings.h"
#include "settings_ui.h"
#include "snowball_model.h"
#include "snowball_view.h"

int ipc_status;
message msg;
int r;

uint8_t timer_bit_no;
uint8_t mouse_bit_no;
uint8_t kbd_bit_no;


GameState state;
bool state_change;

uint8_t scancode[2];

uint8_t mouse_packet[3];
uint8_t curr_byte = 0;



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

    if ((r = kbd_subscribe_int(&kbd_bit_no)) != OK) {
        return 1;
    }

    if (mouse_enable_data_reporting_mine() != 0) {
        return 1;
    }

    if ((r = mouse_subscribe_int(&mouse_bit_no)) != 0) {
        return 1;
    }

    state = MAIN_MENU;
    state_change = true;

    return 0;
}

int game_exit() {
    if (vg_exit() != OK) {
        return 1;
    }

    if ((r = timer_unsubscribe_int()) != OK) {
        return 1;

    }

    if ((r = mouse_unsubscribe_int()) != 0) {
        return 1;
    }

    if (mouse_disable_data_reporting() != 0) {
        return 1;
    }

    if ((r = kbd_unsubscribe_int()) != OK)
        return 1;

    return 0;
}

GameState game_get_state(){
    return state;
}

void game_set_state(GameState new_state){
    state = new_state;
    state_change = true;
}

int main_menu_init() {

    if (load_main_menu() != OK) return 1;
    if (load_buttons() != OK) return 1;
    if (init_main_menu_ui() != OK) return 1;
    if (init_cursor() != OK) return 1;
    if (load_cursor() != OK) return 1;
    if (load_atlas() != OK) return 1;

    // settings

    if(init_settings_ui() != OK) return 1;
    if(load_settings() != OK) return 1;
    
    state_change = false;

    return 0;
}

void main_menu_exit() {
    unload_main_menu();
    unload_cursor();
    unload_buttons();
    unload_settings();
}

int arena_init() {
    load_arena();
    load_hero();
    load_weapon();

    state_change = false;

    hero_init(MIDDLE_SCREEN_X - HERO_WIDTH/2, GROUND_LEVEL_HEIGHT - HERO_HEIGHT);
    snowballs_init();
    hud_init();

    return 0;
}

void arena_exit() {
    unload_arena();
    unload_hero();
    unload_weapon();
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
                if (get_int_counter() % (sys_hz() / get_fps()) == 0) {
                    switch (state) {
                    case MAIN_MENU:
                        if (state_change) {
                            scancode[0] = 0;
                            if (main_menu_init() != OK)
                                return 1;
                        }

                        if (draw_main_menu_bg() != OK)
                            return 1;

                        if (draw_main_menu_ui() != OK)
                            return 1;

                        if (draw_cursor() != OK)
                            return 1;

                        vg_flip_page();

                        if (scancode[0] == SCAN_BREAK_SPACE) {
                            main_menu_exit();
                            game_set_state(PLAYING);
                            scancode[0] = 0;
                        } else if (scancode[0] == SCAN_BREAK_ESC) {
                            main_menu_exit();
                            game_set_state(EXIT);
                            scancode[0] = 0;
                        }
                        break;

                    case PLAYING:
                        if (state_change) {
                            scancode[0] = 0;
                            if (arena_init() != OK)
                                return 1;
                        }

                        if (draw_arena() != OK)
                            return 1;

                        hud_update();
                        hero_action(scancode[0]);
                        snowballs_update();

                        if (snowballs_hit_player((int)get_hero()->x,
                                                 (int)get_hero()->y,
                                                 HERO_WIDTH,
                                                 HERO_HEIGHT)) {
                            get_hero()->lifes--;
                            get_hero()->x = MIDDLE_SCREEN_X - HERO_WIDTH/2;

                            if (get_hero()->lifes <= 0){
                                game_exit();
                                game_set_state(MAIN_MENU);
                            }
                            break;
                        }

                        if (get_hero()->weapon_fired) {
                            int offset = get_hero()->weapon_offset;
                            int harpoon_x = get_hero()->x + HERO_WIDTH / 2;
                            int harpoon_top = get_hero()->y + HERO_HEIGHT / 2 - offset;
                            int harpoon_bottom = get_hero()->y + HERO_HEIGHT / 2;
                            int points = snowballs_hit_by_harpoon(harpoon_x,
                                                                  harpoon_top,
                                                                  harpoon_bottom);

                            if (snowballs_hit_by_harpoon(harpoon_x, harpoon_top,
                                                         harpoon_bottom)) {
                                get_hero()->weapon_fired = false;
                                get_hero()->weapon_offset = 0;
                            }

                            if (points > 0) {
                                hud_add_score(points);
                                get_hero()->weapon_fired = false;
                                get_hero()->weapon_offset = 0;
                            }
                        }

                        if (draw_snowballs() != OK)
                            return 1;

                        if (draw_hero(get_hero()->x, get_hero()->y,
                                      get_hero()->sprite_num,
                                      get_hero()->flipped) != OK)
                            return 1;

                        if (get_hero()->weapon_fired) {
                            int Yoffset = get_hero()->weapon_offset;
                            int Xoffset = HERO_WIDTH/2 + WEAPON_WIDTH*2 - 15;

                            if (!get_hero()->flipped) {
                                Xoffset = -Xoffset + WEAPON_WIDTH*2;
                            }

                            if (draw_weapon(get_hero()->x + Xoffset,
                                            get_hero()->y + HERO_HEIGHT / 2 -
                                                Yoffset + 8,
                                            Yoffset) != OK)
                                return 1;
                        }

                        if (draw_hud() != OK)
                            return 1;

                        vg_flip_page();

                        if (scancode[0] == SCAN_BREAK_ESC) {
                            arena_exit();
                            game_set_state(MAIN_MENU);
                        }
                        break;
                    case SETTINGS:
                        if (state_change) {
                            scancode[0] = 0;
                            state_change = false;
                        }

                        if (draw_settings_bg() != OK)
                            return 1;

                        if (draw_settings_ui() != OK)
                            return 1;

                        if (draw_cursor() != OK)
                            return 1;

                        vg_flip_page();

                        if (scancode[0] == SCAN_BREAK_ESC) {
                            main_menu_exit();
                            game_set_state(EXIT);
                            scancode[0] = 0;
                        }
                    break;
                    default:
                        break;
                    }
                }
            }

            if (msg.m_notify.interrupts & BIT(kbd_bit_no)) {
                kbc_ih();

                if (get_scancode_ready()) {
                    scancode[0] = get_scancode();
                }
            }

            if (msg.m_notify.interrupts &
                BIT(mouse_bit_no)) { /* subscribed interrupt */
                mouse_ih();
                uint8_t data = get_mouse_packet();
                    
                if (!is_valid_data() 
                || (curr_byte == 0 && !(data & BIT(3)))) { // Synchronize byte number
                    break;
                }

                mouse_packet[curr_byte++] = data;
                curr_byte %= 3;

                struct packet pp;

                if (curr_byte == 0) {
                    parse_mouse_packet(mouse_packet, &pp);
                    handle_mouse_packet(pp);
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

void handle_mouse_packet(struct packet pp) {
    update_cursor_position((int16_t)pp.delta_x, (int16_t)pp.delta_y);
    position pos = get_cursor_position();
    switch(state) {
        case MAIN_MENU:
            if (pp.lb) {
                if(press_cursor_lb()) {
                    on_button_press(pos.x, pos.y, true);
                    break;
                }
            } else if (release_cursor_lb()) {
                int action = on_button_press(pos.x, pos.y, false);
                if (action != -1)
                    handle_button_action(action);
            }
            update_button_hover(pos.x, pos.y);
        break;
        case SETTINGS:
            if (pp.lb) {
                if(press_cursor_lb()) {
                    on_setting_press(pos.x, pos.y, true);
                    break;
                }
            } else if (release_cursor_lb()) {
                int action = on_setting_press(pos.x, pos.y, false);
                if (action != -1)
                    handle_button_action(action);
            }
        break;
        default:
        break;
    }
}

void handle_button_action(ButtonAction action) {
    switch(action) {
        case ACTION_START:
            main_menu_exit();
            game_set_state(PLAYING);
            break;
        case ACTION_SETTINGS:
            game_set_state(SETTINGS);
            break;
        case ACTION_EXIT:
            main_menu_exit();
            game_set_state(EXIT);
            break;
        case ACTION_BACK:
            game_set_state(MAIN_MENU);
            break;
        case ACTION_FPS:
            toggle_fps();
            break;
        case ACTION_DIFFICULTY:
            toggle_difficulty();
            break;
        case ACTION_CURSOR:
            toggle_cursor();
            break;
        default:
            break;
    }
}
