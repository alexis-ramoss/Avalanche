#include <lcom/lcf.h>

#include <lcom/lab3.h>
#include <lcom/timer.h>

#include <stdbool.h>
#include <stdint.h>

#include "kbc.h"
#include "utils.h"

extern volatile uint32_t timer_interrupts;

static int handle_scancode_byte(uint8_t byte, uint8_t bytes[2], uint8_t *size,
                                bool *done) {
  if (size == NULL || done == NULL) {
    return 1;
  }

  if (*size == 0) {
    bytes[0] = byte;

    if (byte == 0xE0) {
      *size = 1;
      return 0;
    }

    if (kbd_print_scancode((byte & BIT(7)) == 0, 1, bytes) != 0) {
      return 1;
    }

    if (byte == 0x81) {
      *done = true;
    }

    return 0;
  }

  if (*size == 1 && bytes[0] == 0xE0) {
    bytes[1] = byte;

    if (kbd_print_scancode((byte & BIT(7)) == 0, 2, bytes) != 0) {
      return 1;
    }

    *size = 0;
    return 0;
  }

  *size = 0;
  return 0;
}

static int read_scancode_poll(uint8_t *byte, bool *error) {
  return kbc_read_scancode_poll(byte, error);
}

static int process_keyboard_byte(uint8_t byte, bool error, uint8_t bytes[2],
                                 uint8_t *size, bool *done,
                                 uint8_t *elapsed_seconds) {
  if (size == NULL || done == NULL || elapsed_seconds == NULL) {
    return 1;
  }

  *elapsed_seconds = 0;

  if (error) {
    *size = 0;
    return 0;
  }

  return handle_scancode_byte(byte, bytes, size, done);
}

int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need it]
  lcf_trace_calls("/home/lcom/labs/lab3/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/lab3/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}

int(kbd_test_scan)() {
  uint8_t bit_no = 0;
  int ret = 0;

  util_reset_sys_inb_counter();

  if (kbc_subscribe_int(&bit_no) != 0) {
    return 1;
  }

  const uint32_t irq_set = BIT(bit_no);
  int ipc_status = 0;
  int r = 0;
  message msg;
  uint8_t bytes[2] = {0, 0};
  uint8_t size = 0;
  bool done = false;

  kbc_reset_state();

  while (!done) {
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
      continue;
    }

    if (!is_ipc_notify(ipc_status)) {
      continue;
    }

    switch (_ENDPOINT_P(msg.m_source)) {
      case HARDWARE:
        if (msg.m_notify.interrupts & irq_set) {
          kbc_ih();

          uint8_t byte = 0;
          bool error = false;
          if (kbc_get_scancode_byte(&byte, &error) != 0) {
            break;
          }

          if (error) {
            size = 0;
            break;
          }

          if (handle_scancode_byte(byte, bytes, &size, &done) != 0) {
            if (kbc_unsubscribe_int() != 0) {
              return 1;
            }
            ret = 1;
            done = true;
          }
        }
        break;
      default:
        break;
    }
  }

  if (kbc_unsubscribe_int() != 0) {
    return 1;
  }

  if (kbd_print_no_sysinb(util_get_sys_inb_counter()) != 0) {
    return 1;
  }

  return ret;
}

int(kbd_test_poll)() {
  uint8_t bytes[2] = {0, 0};
  uint8_t size = 0;
  bool done = false;
  int ret = 0;
  uint8_t original_cmd_byte = 0;

  kbc_reset_state();
  util_reset_sys_inb_counter();

  if (kbc_read_cmd_byte(&original_cmd_byte) != 0) {
    return 1;
  }

  if (kbc_write_cmd_byte(original_cmd_byte & (~KBC_CB_INT)) != 0) {
    return 1;
  }

  while (!done) {
    uint8_t byte = 0;
    bool error = false;

    if (read_scancode_poll(&byte, &error) != 0) {
      continue;
    }

    if (error) {
      size = 0;
      continue;
    }

    if (handle_scancode_byte(byte, bytes, &size, &done) != 0) {
      ret = 1;
      break;
    }
  }

  if (kbc_write_cmd_byte(original_cmd_byte | KBC_CB_INT) != 0) {
    ret = 1;
  }

  if (kbd_print_no_sysinb(util_get_sys_inb_counter()) != 0) {
    ret = 1;
  }

  return ret;
}

int(kbd_test_timed_scan)(uint8_t n) {
  uint8_t timer_bit_no = 0;
  uint8_t kbc_bit_no = 0;

  if (timer_subscribe_int(&timer_bit_no) != 0) {
    return 1;
  }

  if (kbc_subscribe_int(&kbc_bit_no) != 0) {
    if (timer_unsubscribe_int() != 0) {
      return 1;
    }
    return 1;
  }

  const uint32_t timer_irq_set = BIT(timer_bit_no);
  const uint32_t kbc_irq_set = BIT(kbc_bit_no);
  int ipc_status = 0;
  int r = 0;
  message msg;
  uint8_t bytes[2] = {0, 0};
  uint8_t size = 0;
  bool done = false;
  uint8_t elapsed_seconds = 0;

  timer_interrupts = 0;
  kbc_reset_state();

  while (!done && elapsed_seconds < n) {
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
      continue;
    }

    if (!is_ipc_notify(ipc_status)) {
      continue;
    }

    switch (_ENDPOINT_P(msg.m_source)) {
      case HARDWARE:
        if (msg.m_notify.interrupts & timer_irq_set) {
          timer_int_handler();
          if (timer_interrupts % sys_hz() == 0) {
            elapsed_seconds++;
          }
        }

        if (msg.m_notify.interrupts & kbc_irq_set) {
          kbc_ih();

          uint8_t byte = 0;
          bool error = false;
          if (kbc_get_scancode_byte(&byte, &error) != 0) {
            break;
          }

          if (process_keyboard_byte(byte, error, bytes, &size, &done,
                                    &elapsed_seconds) != 0) {
            if (kbc_unsubscribe_int() != 0) {
              return 1;
            }
            if (timer_unsubscribe_int() != 0) {
              return 1;
            }
            return 1;
          }
        }
        break;
      default:
        break;
    }
  }

  if (kbc_unsubscribe_int() != 0) {
    if (timer_unsubscribe_int() != 0) {
      return 1;
    }
    return 1;
  }

  if (timer_unsubscribe_int() != 0) {
    return 1;
  }

  return 0;
}