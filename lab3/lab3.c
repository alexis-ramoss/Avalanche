#include <lcom/lcf.h>

#include <lcom/lab3.h>

#include <stdbool.h>
#include <stdint.h>

#include "kbc.h"
#include "timer.h"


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

  if(kbc_subscribe_int(&bit_no)) return 1;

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

                    if(get_kbc_status()) 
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
                    if(byte == 0x81) count = 0;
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
  #ifdef LAB3
  extern int call_counter;
  printf("sys_inb() called %d times\n", call_counter);
  #endif

  if(kbc_unsubscribe_int()) return 1;
  return 0;
}

int(kbd_test_poll)() {

  uint8_t byte;
  uint8_t buffer[2];


  while(true) {
    // poll every 0.5 miliseconds
    tickdelay(micros_to_ticks(500));

    if(kbc_poll(&byte)) continue;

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

  #ifdef LAB3
  extern int call_counter;
  printf("sys_inb() called %d times\n", call_counter);
  #endif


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


  uint8_t timer_bit_no, kbc_bit_no;

  if(kbc_subscribe_int(&kbc_bit_no)) return 1;

  if(timer_subscribe_int(&timer_bit_no)) return 1;

  int ipc_status, r;
  message msg;

  uint8_t buffer[2];

  while( get_int_counter() < n * sys_hz() ) { /* You may want to use a different condition */
    /* Get a request message. */
    if ( (r = driver_receive(ANY, &msg, &ipc_status)) != 0 ) { 
        printf("driver_receive failed with: %d", r);
        continue;
    }
    if (is_ipc_notify(ipc_status)) { /* received notification */
        switch (_ENDPOINT_P(msg.m_source)) {
            case HARDWARE: /* hardware interrupt notification */
                if (msg.m_notify.interrupts & BIT(timer_bit_no)) { 
                    timer_int_handler();
                }
                if (msg.m_notify.interrupts & BIT(kbc_bit_no)) { /* subscribed interrupt */
                    set_int_counter(0);
                    kbc_ih();

                    if(get_kbc_status()) 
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
                    if(byte == 0x81) set_int_counter(n * sys_hz());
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

  if(kbc_unsubscribe_int()) {
    timer_unsubscribe_int();
    return 1;
  }

  if(timer_unsubscribe_int()) return 1;
  
  return 0;
}
