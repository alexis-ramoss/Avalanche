#include <lcom/lcf.h>

#include "graphics_card.h"
#include "snowball_model.h"
#include "snowball_view.h"

static uint32_t get_snowball_color(SnowballSize size) {
    switch (size) {
        case SNOWBALL_LARGE:
            return 0xE8F7FF;
        case SNOWBALL_MEDIUM:
            return 0xD5EDFF;
        case SNOWBALL_SMALL:
            return 0xC2E3FF;
        default:
            return 0xFFFFFF;
    }
}

static int draw_filled_circle(int cx, int cy, int radius, uint32_t color) {
    for (int dy = -radius; dy <= radius; dy++) {
        int y = cy + dy;
        int max_dx = 0;

        while ((max_dx + 1) * (max_dx + 1) + dy * dy <= radius * radius) {
            max_dx++;
        }

        if (vg_draw_hline(cx - max_dx, y, (uint16_t)(2 * max_dx + 1), color) != OK) {
            return 1;
        }
    }

    return 0;
}

int draw_snowballs() {
    snowball_t *snowballs = get_snowballs();

    for (int i = 0; i < MAX_SNOWBALLS; i++) {
        if (!snowballs[i].active) {
            continue;
        }

        int radius = snowball_get_radius(snowballs[i].size);
        int x = (int)snowballs[i].x;
        int y = (int)snowballs[i].y;

        if (draw_filled_circle(x, y, radius,
                               get_snowball_color(snowballs[i].size)) != OK) {
            return 1;
        }
    }

    return 0;
}
