#ifndef _CURSOR_H_
#define _CURSOR_H_
#include <lcom/lcf.h>

#include "position.h"

typedef struct cursor cursor;

int init_cursor();

int draw_cursor();

position get_cursor_position();

void update_cursor_position(uint8_t delta_x, uint16_t delta_y);

void press_cursor_lb();

bool release_cursor_lb();

#endif /* _CURSOR_H_ */
