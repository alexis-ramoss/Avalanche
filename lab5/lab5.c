// IMPORTANT: you must include the following line in all your C files
#include <lcom/lcf.h>

#include <lcom/lab5.h>

#include <stdint.h>
#include <stdio.h>

#include "video.h"
#include "kbc.h"

// Any header files included below this line should have been created by you

int main(int argc, char *argv[]) {
    // sets the language of LCF messages (can be either EN-US or PT-PT)
    lcf_set_language("EN-US");

    // enables to log function invocations that are being "wrapped" by LCF
    // [comment this out if you don't want/need it]
    lcf_trace_calls("/home/lcom/labs/lab5/trace.txt");

    // enables to save the output of printf function calls on a file
    // [comment this out if you don't want/need it]
    lcf_log_output("/home/lcom/labs/lab5/output.txt");

    // handles control over to LCF
    // [LCF handles command line arguments and invokes the right function]
    if (lcf_start(argc, argv))
        return 1;

    // LCF clean up tasks
    // [must be the last statement before return]
    lcf_cleanup();

    return 0;
}

int(video_test_init)(uint16_t mode, uint8_t delay) {
    if(video_set_vbe_mode(mode)) return 1;

    if(sleep(delay)){
        vg_exit();
        return 1;
    }

    if(vg_exit()) return 1;

    return 0;
}

int(video_test_rectangle)(uint16_t mode, uint16_t x, uint16_t y,
                          uint16_t width, uint16_t height, uint32_t color) {


    if(vg_init(mode) == NULL) return 1;

    if(vg_draw_rectangle(x, y, width, height, color)) {
        vg_exit();
        return 1;
    }

    uint8_t bit_no;

    if(kbc_subscribe_int(&bit_no)) return 1;

    int ipc_status, r;
    message msg;

    bool is_esc_not_read = true;

    while( is_esc_not_read ) { /* You may want to use a different condition */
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

                      is_esc_not_read = get_scancode_byte() != 0x81;
                  }
                  break;
              default:
                  break; /* no other notifications expected: do nothing */
            }
        } else { /* received a standard message, not a notification */
            /* no standard messages expected: do nothing */
        }
    }

    vg_exit();

    if(kbc_unsubscribe_int()) return 1;

    return 0;
}

int(video_test_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y) {

    const uint16_t mode = 0x105;

    if(vg_init(mode) == NULL) return 1;

    if(vg_draw_xpm(xpm, x, y)) {
        vg_exit();
        return 1;
    }

    uint8_t bit_no;

    if(kbc_subscribe_int(&bit_no)) return 1;

    int ipc_status, r;
    message msg;

    bool is_esc_not_read = true;

    while( is_esc_not_read ) { /* You may want to use a different condition */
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

                      is_esc_not_read = get_scancode_byte() != 0x81;
                  }
                  break;
              default:
                  break; /* no other notifications expected: do nothing */
            }
        } else { /* received a standard message, not a notification */
            /* no standard messages expected: do nothing */
        }
    }

    vg_exit();

    if(kbc_unsubscribe_int()) return 1;

    return 0;
}
