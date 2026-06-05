#ifndef _GAME_H_
#define _GAME_H_

#include <lcom/lcf.h>
#include "button_model.h"

#define FPS 30

#define H_RES 800
#define V_RES 600

#define MIDDLE_SCREEN_X 400
#define GROUND_LEVEL_HEIGHT 540

typedef enum {
    MAIN_MENU,
    PLAYING,
    SETTINGS,
    SCOREBOARD,
    EXIT
} GameState;

typedef enum {
    EASY,
    MEDIUM,
    HARD
} Difficulty;

int game_init();

int game_exit();

GameState game_get_state();

void game_set_state(GameState new_state);

int main_menu_init();

void main_menu_exit();

int arena_init();

void arena_exit();

int game_tick();

void handle_button_action(ButtonAction action);

void handle_mouse_packet(struct packet pp);

#endif /* _GAME_H_ */
