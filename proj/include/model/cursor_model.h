#ifndef _CURSOR_MODEL_H_
#define _CURSOR_MODEL_H_
#include <lcom/lcf.h>

#include "position.h"

#define SCREEN_Y_RES 600
#define SCREEN_X_RES 800

typedef struct cursor cursor;

int init_cursor();

position get_cursor_position();

void update_cursor_position(int16_t delta_x, int16_t delta_y);

void press_cursor_lb();

bool release_cursor_lb();

#endif /* _CURSOR_MODEL_H_ */
