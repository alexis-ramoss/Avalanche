#include <lcom/lcf.h>

#include "kbc.h"
#include "utils.h"

static int kbc_write_cmd_port(uint8_t port, uint8_t value) {
  for (int i = 0; i < KBC_RETRIES; i++) {
    uint8_t status = 0;
    if (util_sys_inb(KBC_ST_REG, &status) != 0) {
      return 1;
    }

    if ((status & KBC_ST_IBF) == 0) {
      if (sys_outb(port, value) != OK) {
        return 1;
      }
      return 0;
    }

    tickdelay(micros_to_ticks(KBC_DELAY_US));
  }

  return 1;
}

static int kbc_read_output(uint8_t *byte, bool *error, bool keyboard_data_only) {
  if (byte == NULL || error == NULL) {
    return 1;
  }

  for (int i = 0; i < KBC_RETRIES; i++) {
    uint8_t status = 0;
    if (util_sys_inb(KBC_ST_REG, &status) != 0) {
      return 1;
    }

    if (status & KBC_ST_OBF) {
      if (util_sys_inb(KBC_OUT_BUF, byte) != 0) {
        return 1;
      }

      *error = (status & (KBC_ST_PARITY | KBC_ST_TIMEOUT)) != 0;

      if (keyboard_data_only && (status & KBC_ST_AUX)) {
        *error = true;
      }

      return 0;
    }

    tickdelay(micros_to_ticks(KBC_DELAY_US));
  }

  return 1;
}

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

  if (util_sys_inb(KBC_ST_REG, &status) != OK) {
    kbc_error = true;
    return;
  }

  if (status & (KBC_ST_PARITY | KBC_ST_TIMEOUT)) {
    kbc_error = true;
  }

  if (status & KBC_ST_OBF) {
    if (util_sys_inb(KBC_OUT_BUF, &byte) != OK) {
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

int (kbc_read_scancode_poll)(uint8_t *byte, bool *error) {
  return kbc_read_output(byte, error, true);
}

int (kbc_read_cmd_byte)(uint8_t *cmd_byte) {
  if (cmd_byte == NULL) {
    return 1;
  }

  if (kbc_write_cmd_port(KBC_CMD_REG, KBC_CMD_READ_CMD_BYTE) != 0) {
    return 1;
  }

  bool error = false;
  if (kbc_read_output(cmd_byte, &error, false) != 0) {
    return 1;
  }

  if (error) {
    return 1;
  }

  return 0;
}

int (kbc_write_cmd_byte)(uint8_t cmd_byte) {
  if (kbc_write_cmd_port(KBC_CMD_REG, KBC_CMD_WRITE_CMD_BYTE) != 0) {
    return 1;
  }

  if (kbc_write_cmd_port(KBC_IN_BUF, cmd_byte) != 0) {
    return 1;
  }

  return 0;
}