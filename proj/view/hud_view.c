#include <lcom/lcf.h>

#include "game.h"
#include "graphics_card.h"
#include "hud_model.h"
#include "hud_view.h"

#define HUD_COLOR 0xF8FAFF
#define HUD_SHADOW 0x32404A
#define DIGIT_WIDTH 16
#define DIGIT_HEIGHT 28
#define DIGIT_THICKNESS 3
#define DIGIT_GAP 5

static const bool digit_segments[10][7] = {
    {true, true, true, true, true, true, false},
    {false, true, true, false, false, false, false},
    {true, true, false, true, true, false, true},
    {true, true, true, true, false, false, true},
    {false, true, true, false, false, true, true},
    {true, false, true, true, false, true, true},
    {true, false, true, true, true, true, true},
    {true, true, true, false, false, false, false},
    {true, true, true, true, true, true, true},
    {true, true, true, true, false, true, true}
};

static int draw_filled_rect(int x, int y, int width, int height, uint32_t color) {
    for (int i = 0; i < height; i++) {
        if (vg_draw_hline((uint16_t)x, (uint16_t)(y + i), (uint16_t)width,
                          color) != OK) {
            return 1;
        }
    }

    return 0;
}

static int draw_segment(int x, int y, bool horizontal, uint32_t color) {
    int w = horizontal ? DIGIT_WIDTH : DIGIT_THICKNESS;
    int h = horizontal ? DIGIT_THICKNESS : DIGIT_HEIGHT / 2;

    return draw_filled_rect(x, y, w, h, color);
}

static int draw_digit(int x, int y, int digit, uint32_t color) {
    if (digit < 0 || digit > 9) {
        return 1;
    }

    const bool *seg = digit_segments[digit];

    if (seg[0] && draw_segment(x, y, true, color) != OK)
        return 1;
    if (seg[1] && draw_segment(x + DIGIT_WIDTH - DIGIT_THICKNESS, y,
                               false, color) != OK)
        return 1;
    if (seg[2] &&
        draw_segment(x + DIGIT_WIDTH - DIGIT_THICKNESS,
                     y + DIGIT_HEIGHT / 2, false, color) != OK)
        return 1;
    if (seg[3] && draw_segment(x, y + DIGIT_HEIGHT - DIGIT_THICKNESS, true,
                               color) != OK)
        return 1;
    if (seg[4] && draw_segment(x, y + DIGIT_HEIGHT / 2, false, color) != OK)
        return 1;
    if (seg[5] && draw_segment(x, y, false, color) != OK)
        return 1;
    if (seg[6] && draw_segment(x, y + DIGIT_HEIGHT / 2 - DIGIT_THICKNESS / 2,
                               true, color) != OK)
        return 1;

    return 0;
}

static int draw_number(int x, int y, int value, int min_digits, uint32_t color) {
    int digits[10];
    int count = 0;

    if (value < 0) {
        value = 0;
    }

    do {
        digits[count++] = value % 10;
        value /= 10;
    } while (value > 0 && count < 10);

    while (count < min_digits && count < 10) {
        digits[count++] = 0;
    }

    for (int i = count - 1; i >= 0; i--) {
        if (draw_digit(x, y, digits[i], color) != OK) {
            return 1;
        }
        x += DIGIT_WIDTH + DIGIT_GAP;
    }

    return 0;
}

static int draw_colon(int x, int y, uint32_t color) {
    if (draw_filled_rect(x, y + 7, 3, 3, color) != OK) {
        return 1;
    }

    if (draw_filled_rect(x, y + 18, 3, 3, color) != OK) {
        return 1;
    }

    return 0;
}

int draw_hud() {
    int elapsed = hud_get_elapsed_seconds();
    int seconds = elapsed % 60;
    int minutes = (elapsed / 60) % 100;
    int score = hud_get_score();

    int timer_x = 20;
    int timer_y = 20;

    int score_digits = 1;
    int tmp = score;
    while (tmp >= 10) {
        score_digits++;
        tmp /= 10;
    }

    int score_width = score_digits * (DIGIT_WIDTH + DIGIT_GAP) - DIGIT_GAP;
    int score_x = H_RES - 20 - score_width;

    if (draw_number(timer_x + 1, timer_y + 1, minutes, 2, HUD_SHADOW) != OK)
        return 1;
    if (draw_colon(timer_x + 2 * (DIGIT_WIDTH + DIGIT_GAP) + 1, timer_y + 1,
                   HUD_SHADOW) != OK)
        return 1;
    if (draw_number(timer_x + 2 * (DIGIT_WIDTH + DIGIT_GAP) + DIGIT_GAP + 4,
                    timer_y + 1, seconds, 2, HUD_SHADOW) != OK)
        return 1;

    if (draw_number(timer_x, timer_y, minutes, 2, HUD_COLOR) != OK)
        return 1;
    if (draw_colon(timer_x + 2 * (DIGIT_WIDTH + DIGIT_GAP), timer_y, HUD_COLOR) !=
        OK)
        return 1;
    if (draw_number(timer_x + 2 * (DIGIT_WIDTH + DIGIT_GAP) + DIGIT_GAP + 3,
                    timer_y, seconds, 2, HUD_COLOR) != OK)
        return 1;

    if (draw_number(score_x + 1, timer_y + 1, score, 1, HUD_SHADOW) != OK)
        return 1;

    if (draw_number(score_x, timer_y, score, 1, HUD_COLOR) != OK)
        return 1;

    return 0;
}
