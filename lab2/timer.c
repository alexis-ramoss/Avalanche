#include <lcom/lcf.h>
#include <lcom/timer.h>
#include <lcom/lab2.h>
#include <stdint.h>

#include "i8254.h"

int counter = 0;
int hook_id = 0;

int (timer_set_frequency)(uint8_t timer, uint32_t freq) {
  /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

int (timer_subscribe_int)(uint8_t *bit_no) {
  if (bit_no == NULL) return 1;

  *bit_no = BIT(hook_id);
  if (sys_irqsetpolicy(0, IRQ_REENABLE, &hook_id) != 0) return 1;

  return 0;
}

int (timer_unsubscribe_int)() {
  if (sys_irqrmpolicy(&hook_id) != 0) return 1;

  return 0;
}

void (timer_int_handler)() {
  counter++;
}

int (timer_get_conf)(uint8_t timer, uint8_t *st) {
  if (st == NULL) {return 1;}
  uint8_t cmd = TIMER_RB_CMD | TIMER_RB_COUNT_ | TIMER_RB_SEL(timer);

  if (sys_outb(TIMER_CTRL, cmd) != 0) {return 1;}

  uint8_t port;
  switch (timer)
  {
    case 0: port = TIMER_0; break;
    case 1: port = TIMER_1; break;
    case 2: port = TIMER_2; break;
    default: return 1;
  }

  if (util_sys_inb(port, st) != 0) {return 1;}

  return 0;
}

int (timer_display_conf)(uint8_t timer, uint8_t conf,
                        enum timer_status_field field) {
  union timer_status_field_val val;

  if (field == tsf_all) {
    val.byte = conf;
  }
  else if (field == tsf_initial) {
    val.in_mode = (conf >> 4) & 0x03;
  }
  else if (field == tsf_mode) {
    val.count_mode = (conf >> 1) & 0x07;
    if (val.count_mode > 5)
      val.count_mode &= 0x03;
  }
  else if (field == tsf_base) {
    val.bcd = conf & 0x01;
  }
  else {
    return 1;
  }

  return timer_print_config(timer, field, val);
}
