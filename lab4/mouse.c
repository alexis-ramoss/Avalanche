#include <lcom/lcf.h>

#include <lcom/lab4.h>

#include "mouse.h"

#include "../lab3/kbc.h"
#include "../lab3/utils.h"

#include <stdbool.h>

#define MOUSE_IRQ 12
#define MOUSE_WRITE_CMD 0xD4
#define MOUSE_ACK 0xFA
#define MOUSE_NACK 0xFE
#define MOUSE_ERROR 0xFC
#define MOUSE_ENABLE_DATA_REPORTING 0xF4
#define MOUSE_DISABLE_DATA_REPORTING 0xF5

static int mouse_hook_id = 1;

static int mouse_write_kbc(uint8_t port, uint8_t value) {
  for (int attempt = 0; attempt < KBC_RETRIES; attempt++) {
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

static int mouse_read_output(uint8_t *byte, bool *error) {
  if (byte == NULL || error == NULL) {
    return 1;
  }

  for (int attempt = 0; attempt < KBC_RETRIES; attempt++) {
    uint8_t status = 0;
    if (util_sys_inb(KBC_ST_REG, &status) != 0) {
      return 1;
    }

    if (status & KBC_ST_OBF) {
      if (util_sys_inb(KBC_OUT_BUF, byte) != 0) {
        return 1;
      }

      *error = (status & (KBC_ST_PARITY | KBC_ST_TIMEOUT)) != 0;
      if ((status & KBC_ST_AUX) == 0) {
        *error = true;
      }

      return 0;
    }

    tickdelay(micros_to_ticks(KBC_DELAY_US));
  }

  return 1;
}

static int mouse_read_ack(uint8_t *ack) {
  bool error = false;
  if (mouse_read_output(ack, &error) != 0) {
    return 1;
  }

  if (error) {
    return 1;
  }

  return 0;
}

static int mouse_send_command_once(uint8_t command, uint8_t *ack) {
  if (mouse_write_kbc(KBC_CMD_REG, MOUSE_WRITE_CMD) != 0) {
    return 1;
  }

  if (mouse_write_kbc(KBC_OUT_BUF, command) != 0) {
    return 1;
  }

  return mouse_read_ack(ack);
}

static int mouse_send_command(uint8_t command) {
  for (int attempt = 0; attempt < KBC_RETRIES; attempt++) {
    uint8_t ack = 0;
    if (mouse_send_command_once(command, &ack) != 0) {
      return 1;
    }

    if (ack == MOUSE_ACK) {
      return 0;
    }

    if (ack != MOUSE_NACK && ack != MOUSE_ERROR) {
      return 1;
    }

    tickdelay(micros_to_ticks(KBC_DELAY_US));
  }

  return 1;
}

static int mouse_enable_data_reporting_local(void) {
  return mouse_send_command(MOUSE_ENABLE_DATA_REPORTING);
}

static int mouse_disable_data_reporting_local(void) {
  return mouse_send_command(MOUSE_DISABLE_DATA_REPORTING);
}

int (mouse_subscribe_int)(uint8_t *bit_no) {
  if (bit_no == NULL) {
    return 1;
  }

  *bit_no = (uint8_t)mouse_hook_id;
  if (sys_irqsetpolicy(MOUSE_IRQ, IRQ_REENABLE | IRQ_EXCLUSIVE, &mouse_hook_id) != OK) {
    return 1;
  }

  return 0;
}

int (mouse_unsubscribe_int)() {
  if (sys_irqrmpolicy(&mouse_hook_id) != OK) {
    return 1;
  }

  return 0;
}

int (mouse_test_packet_impl)(uint32_t cnt) {
  (void)cnt;
  return 1;
}

int (mouse_test_async_impl)(uint8_t idle_time) {
  (void)idle_time;
  return 1;
}