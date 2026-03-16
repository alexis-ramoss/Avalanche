#include <lcom/lcf.h>
#include <lcom/timer.h>

#include <stdint.h>

#include "i8254.h"

int (timer_set_frequency)(uint8_t timer, uint32_t freq) {
  if (timer > 2) return 1;  // Invalid timer
  if (freq == 0) return 1;  // Invalid frequency
  
  uint8_t status;
  if (timer_get_conf(timer, &status) != 0) return 1;
  
  uint8_t control_word = 0;
  
  switch (timer) {
    case 0: control_word |= TIMER_SEL0; break;
    case 1: control_word |= TIMER_SEL1; break;
    case 2: control_word |= TIMER_SEL2; break;
    default: return 1;
  }
  
  control_word |= TIMER_LSB_MSB;
  
  control_word |= (status & 0x0F);
  
  if (sys_outb(TIMER_CTRL, control_word) != 0) return 1;
  
  uint16_t divider = (uint16_t)(TIMER_FREQ / freq);
  
  uint8_t timer_port;
  switch (timer) {
    case 0: timer_port = TIMER_0; break;
    case 1: timer_port = TIMER_1; break;
    case 2: timer_port = TIMER_2; break;
    default: return 1;
  }
  
  uint8_t lsb, msb;
  if (util_get_LSB(divider, &lsb) != 0) return 1;
  if (util_get_MSB(divider, &msb) != 0) return 1;
  
  if (sys_outb(timer_port, lsb) != 0) return 1;
  if (sys_outb(timer_port, msb) != 0) return 1;
  
  return 0;
}

int (timer_subscribe_int)(uint8_t *bit_no) {
    /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

int (timer_unsubscribe_int)() {
  /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

void (timer_int_handler)() {
  /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);
}

int (timer_get_conf)(uint8_t timer, uint8_t *st) {
  if (st == NULL) return 1;
  if (timer > 2) return 1; 
  
  uint8_t readback_cmd = TIMER_RB_CMD | TIMER_RB_COUNT_ | TIMER_RB_SEL(timer);
  
  if (sys_outb(TIMER_CTRL, readback_cmd) != 0) return 1;
  
  uint8_t timer_port;
  switch (timer) {
    case 0: timer_port = TIMER_0; break;
    case 1: timer_port = TIMER_1; break;  
    case 2: timer_port = TIMER_2; break;
    default: return 1;
  }
  
  return util_sys_inb(timer_port, st);
}

int (timer_display_conf)(uint8_t timer, uint8_t st, enum timer_status_field field) {
  union timer_status_field_val conf;
  
  switch (field) {
    case tsf_all:
      conf.byte = st;
      break;
      
    case tsf_initial: {
      uint8_t init_bits = (st & (BIT(5) | BIT(4))) >> 4;
      switch (init_bits) {
        case 0: conf.in_mode = INVAL_val; break;
        case 1: conf.in_mode = LSB_only; break;
        case 2: conf.in_mode = MSB_only; break;
        case 3: conf.in_mode = MSB_after_LSB; break;
        default: return 1;
      }
      break;
    }
    
    case tsf_mode: {
      conf.count_mode = (st & (BIT(3) | BIT(2) | BIT(1))) >> 1;
      break;
    }
    
    case tsf_base: {
      conf.bcd = (st & TIMER_BCD) ? true : false;
      break;
    }
    
    default:
      return 1;
  }
  
  return timer_print_config(timer, field, conf);
}
