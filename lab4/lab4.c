// IMPORTANT: you must include the following line in all your C files
#include <lcom/lcf.h>

#include <stdint.h>
#include <stdio.h>

#include "mouse.h"

#include "timer.h"

// Any header files included below this line should have been created by you

int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need/ it]
  lcf_trace_calls("/home/lcom/labs/lab4/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/lab4/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}


int (mouse_test_packet)(uint32_t cnt) {
  uint8_t bit_no;

  if(my_mouse_enable_data_reporting()) return 1;

  if(mouse_subscribe_int(&bit_no)) {
    mouse_disable_data_reporting();
    return 1;
  }

  int ipc_status, r;
  message msg;

  uint32_t count = 0;

  struct packet packet;

  int byte_num = 0;


  while(count < cnt * 3) {
    /* Get a request message. */
    if ( (r = driver_receive(ANY, &msg, &ipc_status)) != 0 ) { 
        printf("driver_receive failed with: %d", r);
        continue;
    }
    if (is_ipc_notify(ipc_status)) { /* received notification */
        switch (_ENDPOINT_P(msg.m_source)) {
            case HARDWARE: /* hardware interrupt notification */
                if (msg.m_notify.interrupts & BIT(bit_no)) { /* subscribed interrupt */
                    count++;
                    mouse_ih();

                    if(get_mouse_status()) 
                      break;
                    
                    uint8_t byte = get_mouse_received_byte();

                    if(byte_num == 0 && !(byte & BIT(3))) break;

                    packet.bytes[byte_num] = byte;

                    switch (byte_num)
                    {
                    case 0:
                        packet.lb = byte & BIT(0);
                        packet.rb = byte & BIT(1);
                        packet.mb = byte & BIT(2);
                        packet.delta_x = byte & BIT(4) ? 0xFF00 : 0x0;
                        packet.delta_y = byte & BIT(5) ? 0xFF00 : 0x0;
                        packet.x_ov = byte & BIT(6);
                        packet.y_ov = byte & BIT(7);
                        byte_num++;
                        break;
                    case 1:
                        packet.delta_x |= byte;
                        byte_num++;
                        break;
                    case 2:
                        packet.delta_y |= byte;
                        mouse_print_packet(&packet);
                        byte_num = 0;
                        break;
                    }

                    
                }
                break;
            default:
                break; /* no other notifications expected: do nothing */
          }
      } else { /* received a standard message, not a notification */
          /* no standard messages expected: do nothing */
      }
  }


  if(mouse_unsubscribe_int()) {
    mouse_disable_data_reporting();
    return 1;
  }


  if(mouse_disable_data_reporting()) return 1;

  return 0;
}

int (mouse_test_async)(uint8_t idle_time) {
  uint8_t mouse_bit_no, timer_bit_no;

  if(my_mouse_enable_data_reporting()) return 1;

  if(timer_subscribe_int(&timer_bit_no)) {
    mouse_disable_data_reporting();
    return 1;
  }

  if(mouse_subscribe_int(&mouse_bit_no)) {
    timer_unsubscribe_int();
    mouse_disable_data_reporting();
    return 1;
  }

  int ipc_status, r;
  message msg;


  struct packet packet;

  int byte_num = 0;


  while(get_int_counter() < idle_time * sys_hz()) {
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
                if (msg.m_notify.interrupts & BIT(mouse_bit_no)) { /* subscribed interrupt */
                    set_int_counter(0);
                    mouse_ih();

                    if(get_mouse_status()) 
                      break;
                    
                    uint8_t byte = get_mouse_received_byte();

                    if(byte_num == 0 && !(byte & BIT(3))) break;

                    packet.bytes[byte_num] = byte;

                    switch (byte_num)
                    {
                    case 0:
                        packet.lb = byte & BIT(0);
                        packet.rb = byte & BIT(1);
                        packet.mb = byte & BIT(2);
                        packet.delta_x = byte & BIT(4) ? 0xFF00 : 0x0;
                        packet.delta_y = byte & BIT(5) ? 0xFF00 : 0x0;
                        packet.x_ov = byte & BIT(6);
                        packet.y_ov = byte & BIT(7);
                        byte_num++;
                        break;
                    case 1:
                        packet.delta_x |= byte;
                        byte_num++;
                        break;
                    case 2:
                        packet.delta_y |= byte;
                        mouse_print_packet(&packet);
                        byte_num = 0;
                        break;
                    }

                    
                }
                break;
            default:
                break; /* no other notifications expected: do nothing */
          }
      } else { /* received a standard message, not a notification */
          /* no standard messages expected: do nothing */
      }
  }


  if(mouse_unsubscribe_int()) {
    mouse_disable_data_reporting();
    timer_unsubscribe_int();
    return 1;
  }

  if(timer_unsubscribe_int()) {
    mouse_disable_data_reporting();
    return 1;
  }

  if(mouse_disable_data_reporting()) return 1;

  return 0;
}
