#include <lcom/lcf.h>
#include "model/cursor.h"
#include "model/position.h"

typedef struct {
    bool isLbPressed;
    position* pos;
    xpm_image_t* img;
} cursor;

static cursor* instance;

int init_cursor(xpm_image_t* img) {
    cursor cursor;
    position position;
    position.x = 1;
    position.y = 1;
    cursor.pos = &position;
    cursor.img = img;
    cursor.isLbPressed = false;
    instance = &cursor;
}

position* get_cursor_position();

void update_cursor_position(uint8_t delta_x, uint16_t delta_y) {
    // TODO: add bounds for screen size
    instance->pos->x += delta_x;
    instance->pos->y += delta_y;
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