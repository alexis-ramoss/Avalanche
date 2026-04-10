#include <lcom/lcf.h>

#include "kbc.h"
#include "utils.h"

static int kbc_hook_id = 0;
static uint8_t kbc_last_byte = 0;
static bool kbc_has_byte = false;
static bool kbc_error = false;

int (kbc_subscribe_int)(uint8_t *bit_no) {
  if (bit_no == NULL) {
    return 1;
  }

  *bit_no = (uint8_t) kbc_hook_id;
  if (sys_irqsetpolicy(1, IRQ_REENABLE | IRQ_EXCLUSIVE, &kbc_hook_id) != OK) {
    return 1;
  }

  return 0;
}

int (kbc_unsubscribe_int)() {
  if (sys_irqrmpolicy(&kbc_hook_id) != OK) {
    return 1;
  }

  return 0;
}

void (kbc_ih)() {
  uint8_t status;
  uint8_t byte;

  if (util_sys_inb(0x64, &status) != OK) {
    kbc_error = true;
    return;
  }

  if (status & (BIT(7) | BIT(6))) {
    kbc_error = true;
  }

  if (status & BIT(0)) {
    if (util_sys_inb(0x60, &byte) != OK) {
      kbc_error = true;
      return;
    }

    kbc_last_byte = byte;
    kbc_has_byte = true;
  }
}

int (kbc_get_scancode_byte)(uint8_t *byte, bool *error) {
  if (byte == NULL || error == NULL) {
    return 1;
  }

  if (!kbc_has_byte) {
    return 1;
  }

  *byte = kbc_last_byte;
  *error = kbc_error;
  kbc_has_byte = false;
  kbc_error = false;

  return 0;
}

void (kbc_reset_state)() {
  kbc_last_byte = 0;
  kbc_has_byte = false;
  kbc_error = false;
}