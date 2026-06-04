#include <lcom/lcf.h>
#include "cursor_model.h"
#include "position.h"
#include "assets/cursor.xpm"
#include "graphics_card.h"

struct cursor {
    bool isLbPressed;
    position pos;
};

static cursor instance;

int init_cursor() {
    instance.pos.x = 400u;
    instance.pos.y = 300u;
    instance.isLbPressed = false;
    return 0;
}

position get_cursor_position() { return instance.pos; }

void update_cursor_position(int16_t delta_x, int16_t delta_y) {
    int x = (int)instance.pos.x + delta_x;
    int y = (int)instance.pos.y - delta_y;

    if (x < 0) {
        x = 0;
    } else if (x >= SCREEN_X_RES) {
        x = SCREEN_X_RES - 1;
    }

    if (y < 0) {
        y = 0;
    } else if (y >= SCREEN_Y_RES) {
        y = SCREEN_Y_RES - 1;
    }

    instance.pos.x = (uint16_t)x;
    instance.pos.y = (uint16_t)y;
}
void press_cursor_lb() {
    instance.isLbPressed = true;
}

bool release_cursor_lb() {
    if (instance.isLbPressed) {
        instance.isLbPressed = false;
        return true;
    }
    return false;
}
