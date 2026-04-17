#include <lcom/lcf.h>

#include <lcom/lab4.h>

#include "mouse.h"

#include "../lab3/kbc.h"
#include "../lab3/utils.h"

#include <stdbool.h>
#include <string.h>

int (timer_subscribe_int)(uint8_t *bit_no);
int (timer_unsubscribe_int)();
void (timer_int_handler)();

extern volatile uint32_t timer_interrupts;

#define MOUSE_IRQ 12
#define MOUSE_WRITE_CMD 0xD4
#define MOUSE_ACK 0xFA
#define MOUSE_NACK 0xFE
#define MOUSE_ERROR 0xFC
#define MOUSE_ENABLE_DATA_REPORTING 0xF4
#define MOUSE_DISABLE_DATA_REPORTING 0xF5

static int mouse_hook_id = 1;
static uint8_t mouse_last_byte = 0;
static bool mouse_has_byte = false;
static bool mouse_error = false;

static void mouse_reset_state(void) {
  mouse_last_byte = 0;
  mouse_has_byte = false;
  mouse_error = false;
}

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

static int mouse_cleanup(bool mouse_subscribed, bool timer_subscribed,
                         bool data_reporting_enabled) {
  int ret = 0;

  if (data_reporting_enabled && mouse_disable_data_reporting_local() != 0) {
    ret = 1;
  }

  if (mouse_subscribed && mouse_unsubscribe_int() != 0) {
    ret = 1;
  }

  if (timer_subscribed && timer_unsubscribe_int() != 0) {
    ret = 1;
  }

  return ret;
}

static int mouse_get_byte(uint8_t *byte, bool *error) {
  if (byte == NULL || error == NULL) {
    return 1;
  }

  if (!mouse_has_byte) {
    return 1;
  }

  *byte = mouse_last_byte;
  *error = mouse_error;
  mouse_has_byte = false;
  mouse_error = false;
  return 0;
}

static void mouse_parse_packet(struct packet *pp, const uint8_t bytes[3]) {
  pp->bytes[0] = bytes[0];
  pp->bytes[1] = bytes[1];
  pp->bytes[2] = bytes[2];
  pp->lb = (bytes[0] & BIT(0)) != 0;
  pp->rb = (bytes[0] & BIT(1)) != 0;
  pp->mb = (bytes[0] & BIT(2)) != 0;
  pp->x_ov = (bytes[0] & BIT(6)) != 0;
  pp->y_ov = (bytes[0] & BIT(7)) != 0;
  pp->delta_x = (int8_t)bytes[1];
  pp->delta_y = (int8_t)bytes[2];
}

static bool mouse_consume_packet_byte(uint8_t byte, struct packet *pp,
                                      uint8_t *packet_size) {
  static uint8_t packet_bytes[3];

  if (pp == NULL || packet_size == NULL) {
    return false;
  }

  if (*packet_size == 0) {
    if ((byte & BIT(3)) == 0) {
      return false;
    }

    packet_bytes[0] = byte;
    *packet_size = 1;
    return false;
  }

  packet_bytes[*packet_size] = byte;
  (*packet_size)++;

  if (*packet_size < 3) {
    return false;
  }

  mouse_parse_packet(pp, packet_bytes);
  *packet_size = 0;
  return true;
}

static bool mouse_process_packet_interrupt(struct packet *packet,
                                           uint8_t *packet_size,
                                           bool reset_idle,
                                           uint8_t *idle_seconds) {
  mouse_ih();

  uint8_t byte = 0;
  bool error = false;
  if (mouse_get_byte(&byte, &error) != 0) {
    return false;
  }

  if (error) {
    *packet_size = 0;
    return false;
  }

  if (!mouse_consume_packet_byte(byte, packet, packet_size)) {
    return false;
  }

  mouse_print_packet(packet);

  if (reset_idle && idle_seconds != NULL) {
    *idle_seconds = 0;
    timer_interrupts = 0;
  }

  return true;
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

void (mouse_ih)(void) {
  uint8_t status = 0;
  uint8_t byte = 0;

  if (util_sys_inb(KBC_ST_REG, &status) != 0) {
    mouse_error = true;
    return;
  }

  if ((status & KBC_ST_OBF) == 0) {
    return;
  }

  if (util_sys_inb(KBC_OUT_BUF, &byte) != 0) {
    mouse_error = true;
    return;
  }

  mouse_error = (status & (KBC_ST_PARITY | KBC_ST_TIMEOUT)) != 0;
  if ((status & KBC_ST_AUX) != 0) {
    mouse_last_byte = byte;
    mouse_has_byte = true;
  }
}

int (mouse_test_packet_impl)(uint32_t cnt) {
  uint8_t bit_no = 0;
  uint8_t packet_size = 0;
  uint32_t packets_read = 0;
  int ret = 0;
  bool enabled = false;
  struct packet packet;

  memset(&packet, 0, sizeof(packet));
  mouse_reset_state();

  if (mouse_subscribe_int(&bit_no) != 0) {
    return 1;
  }

  if (mouse_enable_data_reporting_local() != 0) {
    return mouse_cleanup(true, false, false);
  }

  enabled = true;

  while (packets_read < cnt) {
    int ipc_status = 0;
    int r = 0;
    message msg;

    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
      continue;
    }

    if (!is_ipc_notify(ipc_status)) {
      continue;
    }

    if (_ENDPOINT_P(msg.m_source) != HARDWARE) {
      continue;
    }

    if (msg.m_notify.interrupts & BIT(bit_no)) {
      if (mouse_process_packet_interrupt(&packet, &packet_size, false,
                                         NULL)) {
        packets_read++;
      }
    }
  }

  return mouse_cleanup(true, false, enabled) | ret;
}

int (mouse_test_async_impl)(uint8_t idle_time) {
  uint8_t mouse_bit_no = 0;
  uint8_t timer_bit_no = 0;
  uint8_t packet_size = 0;
  uint8_t idle_seconds = 0;
  struct packet packet;
  int ret = 0;
  bool mouse_enabled = false;

  memset(&packet, 0, sizeof(packet));
  mouse_reset_state();
  timer_interrupts = 0;

  if (timer_subscribe_int(&timer_bit_no) != 0) {
    return 1;
  }

  if (mouse_subscribe_int(&mouse_bit_no) != 0) {
    return mouse_cleanup(false, true, false);
  }

  if (mouse_enable_data_reporting_local() != 0) {
    return mouse_cleanup(true, true, false);
  }

  mouse_enabled = true;

  const uint32_t mouse_irq_set = BIT(mouse_bit_no);
  const uint32_t timer_irq_set = BIT(timer_bit_no);

  while (idle_seconds < idle_time) {
    int ipc_status = 0;
    int r = 0;
    message msg;

    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
      continue;
    }

    if (!is_ipc_notify(ipc_status)) {
      continue;
    }

    if (_ENDPOINT_P(msg.m_source) != HARDWARE) {
      continue;
    }

    if (msg.m_notify.interrupts & timer_irq_set) {
      timer_int_handler();
      if (timer_interrupts % sys_hz() == 0) {
        idle_seconds++;
      }
    }

    if (msg.m_notify.interrupts & mouse_irq_set) {
      if (mouse_process_packet_interrupt(&packet, &packet_size, true,
                                         &idle_seconds)) {
        continue;
      }
    }
  }

  return mouse_cleanup(true, true, mouse_enabled) | ret;
}