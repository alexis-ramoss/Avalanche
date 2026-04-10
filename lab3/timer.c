#include <lcom/lcf.h>

#include <stdint.h>

#include "i8254.h"

static int timer_hook_id = 0;
volatile uint32_t timer_interrupts = 0;

int (timer_subscribe_int)(uint8_t *bit_no) {
  if (bit_no == NULL) {
    return 1;
  }

  *bit_no = (uint8_t) timer_hook_id;

  if (sys_irqsetpolicy(TIMER0_IRQ, IRQ_REENABLE, &timer_hook_id) != OK) {
    return 1;
  }

  return 0;
}

int (timer_unsubscribe_int)() {
  if (sys_irqrmpolicy(&timer_hook_id) != OK) {
    return 1;
  }

  return 0;
}

void (timer_int_handler)() {
  timer_interrupts++;
}