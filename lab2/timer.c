#include <lcom/lcf.h>
#include <lcom/timer.h>

#include <stdint.h>

#include "i8254.h"
#include "timer.h"

static uint32_t counter;

static int hook_id;

uint32_t get_int_counter() {
  return counter;
}

void set_int_counter(uint32_t value) {
  counter = value;
}


int (timer_set_frequency)(uint8_t timer, uint32_t freq) {
  if(freq == 0 || timer > 2) {
    return 1;
  }

  uint8_t conf;

  if(timer_get_conf(timer, &conf)) return 1;

  // copy first first 4 bits from conf, set timer val at bit 6
  uint8_t ctrl_word = (conf & 0xF) | timer << 6 | TIMER_LSB_MSB;

  if(sys_outb(TIMER_CTRL, ctrl_word)) return 1;

  uint16_t divider = TIMER_FREQ / freq;
  uint8_t msb;
  uint8_t lsb;

  if(util_get_LSB(divider, &lsb)) return 1;
  if(util_get_MSB(divider, &msb)) return 1;

  uint32_t timer_reg;

  if(timer == 0) {
    timer_reg = TIMER_0;
  } else if(timer == 1) {
    timer_reg = TIMER_1;
  } else {
    timer_reg = TIMER_2;
  }

  if(sys_outb(timer_reg, lsb)) return 1;
  if(sys_outb(timer_reg, msb)) return 1;

  return 0;
}

int (timer_subscribe_int)(uint8_t *bit_no) {

  *bit_no = hook_id = 1;

  int r;

  if((r = sys_irqsetpolicy(0, IRQ_REENABLE, &hook_id))) return r;

  return 0;
}

int (timer_unsubscribe_int)() {

  int r;

  if((r = sys_irqrmpolicy(&hook_id))) return r;

  return 0;
}

void (timer_int_handler)() {  
  counter++;
}

int (timer_get_conf)(uint8_t timer, uint8_t *st) {
  if(st == NULL || timer > 2) {
    return 1;
  }

  uint32_t mask = TIMER_RB_CMD | TIMER_RB_SEL(timer) | TIMER_RB_COUNT_;

  if(sys_outb(TIMER_CTRL, mask)) return 1;
  
  uint32_t timer_reg;

  if(timer == 0) {
    timer_reg = TIMER_0;
  } else if(timer == 1) {
    timer_reg = TIMER_1;
  } else {
    timer_reg = TIMER_2;
  }

  if(util_sys_inb(timer_reg, st)) return 1;

  return 0;
}

int (timer_display_conf)(uint8_t timer, uint8_t st,
                        enum timer_status_field field) {
  union timer_status_field_val val;

  switch(field) {

    case tsf_all:
      val.byte = st;
    break;
    case tsf_initial:
      // read the two bits at position 4
      val.in_mode = (st >> 4) & 0x3;
    break;
    case tsf_mode:
      // read the three bits at position 1
      val.count_mode = (st >> 1) & 0x7;
    break;
    case tsf_base:
      // read first bit
      val.bcd = st & 0x1;
    break;
    default:
      return 1;
  }

  if(timer_print_config(timer, field, val)) return 1;                     

  return 0; 
}
