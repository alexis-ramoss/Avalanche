#include <lcom/lcf.h>

#include <lcom/lab3.h>

#include <stdbool.h>
#include <stdint.h>

#include "kbc.h"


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

  uint8_t bit_no;

  kbc_subscribe_int(&bit_no);

  int ipc_status, r;
  message msg;

  int count = 1000;

  uint8_t buffer[2];

  while( count-- ) { /* You may want to use a different condition */
    /* Get a request message. */
    if ( (r = driver_receive(ANY, &msg, &ipc_status)) != 0 ) { 
        printf("driver_receive failed with: %d", r);
        continue;
    }
    if (is_ipc_notify(ipc_status)) { /* received notification */
        switch (_ENDPOINT_P(msg.m_source)) {
            case HARDWARE: /* hardware interrupt notification */
                if (msg.m_notify.interrupts & BIT(bit_no)) { /* subscribed interrupt */
                    kbc_ih();

                    if(get_status()) 
                      break;
                    
                    uint8_t byte = get_scancode_byte();

                    if(buffer[0] == 0xe0) {
                      buffer[1] = byte;
                    } else {
                      buffer[0] = byte;
                    }

                    if(byte == 0xe0) break;

                    if(kbd_print_scancode(!(byte & 0x80), buffer[0] == 0xe0 ? 2 : 1, buffer)) {
                      buffer[0] = 0;
                      break;
                    }
                    if(byte == 0x81) return 0;
                    buffer[0] = 0;
                    
                }
                break;
            default:
                break; /* no other notifications expected: do nothing */
          }
      } else { /* received a standard message, not a notification */
          /* no standard messages expected: do nothing */
      }
  }

  kbc_unsubscribe_int();
  return 0;
}

int(kbd_test_poll)() {

  int count = 10000;
  uint32_t stat, scancode_byte;

  uint8_t buffer[2];


  while(count--) {

    if(sys_inb(KBC_ST_REG, &stat)) continue;

    if(!(stat & KBC_OBF)) continue;

    if(sys_inb(KBC_OUT_BUF, &scancode_byte)) continue;

    if(stat & (KBC_PARITY_ERR | KBC_TIMEOUT_ERR)) continue;

    uint8_t byte = scancode_byte & 0xFF;

    if(buffer[0] == 0xe0) {
      buffer[1] = byte;
    } else {
      buffer[0] = byte;
    }

    if(byte == 0xe0) continue;

    if(kbd_print_scancode(!(byte & 0x80), buffer[0] == 0xe0 ? 2 : 1, buffer)) {
      buffer[0] = 0;
      continue;
    }
    if(byte == 0x81) break;
    buffer[0] = 0;

  }



  // Enable keyboard interrupts
  uint8_t cmd = KBC_READ_CMD;
  if(kbc_issue_cmd(cmd)) return 1;

  int r;

  if((r = kbc_read_cmd_response()) == -1) return r;

  // Enable INT
  uint8_t cmd_byte = (r & 0xFF) | 0x1;

  cmd = KBC_WRITE_CMD;

  if(kbc_issue_cmd(cmd)) return 1;

  if(sys_outb(KBC_IN_BUF, cmd_byte)) return 1;

  return 0;
}

int(kbd_test_timed_scan)(uint8_t n) {
  /* To be completed by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}
