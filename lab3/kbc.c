#include <lcom/lcf.h>
#include "kbc.h"


static int status;

static uint32_t scancode_byte;

static int hook_id;

int get_status() {
    return status;
}

uint8_t get_scancode_byte() {
    return scancode_byte & 0xFF;
}

int kbc_subscribe_int(uint8_t *bit_no) {

  *bit_no = hook_id = 5;

  int r;

  if((r = sys_irqsetpolicy(1, IRQ_REENABLE | IRQ_EXCLUSIVE, &hook_id))) return r;

  return 0;
}

int kbc_unsubscribe_int() {

  int r;

  if((r = sys_irqrmpolicy(&hook_id))) return r;

  return 0;
}

void (kbc_ih)() {
    uint32_t st;

    if((status = sys_inb(KBC_ST_CMD, &st))) return;

    status = (st & KBC_PARITY) | (st & KBC_TIMEOUT);


    if(st & KBC_OBF) {
        if((status = sys_inb(KBC_IN_OUT, &scancode_byte))) return;
    } else {
        status = 1;
    }
}
