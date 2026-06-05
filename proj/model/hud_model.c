#include <lcom/lcf.h>

#include "hud_model.h"
#include "timer.h"

static int start_tick = 0;
static int elapsed_seconds = 0;
static int score = 0;

void hud_init() {
    start_tick = get_int_counter();
    elapsed_seconds = 0;
    score = 0;
}

void hud_update() {
    int ticks = get_int_counter() - start_tick;
    elapsed_seconds = ticks / (int)sys_hz();
}

void hud_add_score(int points) {
    if (points > 0) {
        score += points;
    }
}

int hud_get_score() {
    return score;
}

int hud_get_elapsed_seconds() {
    return elapsed_seconds;
}
