#ifndef _LAB3_TIMER_H_
#define _LAB3_TIMER_H_

#include <stdbool.h>
#include <stdint.h>

int (timer_subscribe_int)(uint8_t *bit_no);
int (timer_unsubscribe_int)();
void (timer_int_handler)();

extern volatile uint32_t timer_interrupts;

#endif