#ifndef _LAB3_KBC_H_
#define _LAB3_KBC_H_

#include <stdbool.h>
#include <stdint.h>

int (kbc_subscribe_int)(uint8_t *bit_no);
int (kbc_unsubscribe_int)();
void (kbc_ih)();
int (kbc_get_scancode_byte)(uint8_t *byte, bool *error);
void (kbc_reset_state)();

#endif