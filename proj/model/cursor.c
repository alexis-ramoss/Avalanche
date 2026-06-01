#include <lcom/lcf.h>
#include "cursor.h"
#include "position.h"
#include "assets/cursor.xpm"
#include "graphics_card.h"

struct cursor {
    bool isLbPressed;
    position pos;
    xpm_image_t* img;
};

static cursor* instance;

int init_cursor() {
    xpm_image_t img;

    uint8_t *pixmap = xpm_load((xpm_map_t)cursor_xpm, XPM_8_8_8, &img);

    if (pixmap == NULL) {
        printf("loading image failed\n");
        return 1;
    }

    cursor cursor;
    position position;
    position.x = 1;
    position.y = 1;
    cursor.pos = position;
    cursor.img = &img;
    cursor.isLbPressed = false;
    instance = &cursor;
    return 0;
}

int draw_cursor() {
    if (vg_draw_img(0, 0, *(instance->img)) != OK) {
        return 1;
    }
    return 0;
}

position get_cursor_position() { return instance->pos; }

void update_cursor_position(uint8_t delta_x, uint16_t delta_y) {
    // TODO: add bounds for screen size
    instance->pos.x += delta_x;
    instance->pos.y += delta_y;
}

void press_cursor_lb() {
    instance->isLbPressed = true;
}

bool release_cursor_lb() {
    if (instance->isLbPressed) {
        instance->isLbPressed = false;
        return true;
    }
    return false;
}
