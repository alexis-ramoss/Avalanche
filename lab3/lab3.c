#include <lcom/lcf.h>

#include <lcom/lab3.h>
#include <kbd.h>

#include <stdbool.h>
#include <stdint.h>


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
    int ipc_status, r;
    message msg;
    uint8_t irq_set;
    
    uint8_t bytes[2];
    uint8_t size = 0;
    bool make;

    if (kbd_subscribe_int(&irq_set) != 0) return 1;

    while (scancode != KBD_ESC) {
        
        if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
            printf("driver_receive failed with: %d", r);
            continue;
        }

        if (is_ipc_notify(ipc_status)) {
            switch (_ENDPOINT_P(msg.m_source)) {
                case HARDWARE:
                    if (msg.m_notify.interrupts & irq_set) {
                        kbc_ih();

                        if (error_ih) continue;

                        uint8_t code = get_key_code();

                        bytes[size] = code;
                        size++;

                        if (code == 0xE0) {
                            continue;
                        }

                        make = !(code & KBD_MB);

                        kbd_print_scancode(make, size, bytes);

                        size = 0;
                    }
                    break;
                default:
                    break;
            }
        }
    }

    if (kbd_unsubscribe_int() != 0) return 1;

    return 0;
}

int(kbd_test_poll)() {
    uint8_t code;
    uint8_t bytes[2];
    int size = 0;

    scancode = 0; 

    while (scancode != KBD_ESC) {
        if (kbd_read_out_buffer(&code) == 0) {
            bytes[size++] = code;
            
            if (code == 0xE0) continue;

            bool make = !(code & KBD_MB);
            kbd_print_scancode(make, size, bytes);
            
            scancode = code; 
            size = 0;

            if (scancode == KBD_ESC) break; 
        }
    }
    if (kbd_reenable_interrupts() != 0) return 1;
    
    return 0;
}

int(kbd_test_timed_scan)(uint8_t n) {
    int ipc_status, r;
    message msg;
    uint8_t kbd_irq_set, timer_irq_set;
    uint8_t bytes[2];
    uint8_t size = 0;
    
    extern int counter;
    int idle_time = 0;

    if (kbd_subscribe_int(&kbd_irq_set) != 0) return 1;
    if (timer_subscribe_int(&timer_irq_set) != 0) {
        kbd_unsubscribe_int();
        return 1;
    }

    while (scancode != KBD_ESC && idle_time < n) {
        
        if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
            continue;
        }

        if (is_ipc_notify(ipc_status)) {
            switch (_ENDPOINT_P(msg.m_source)) {
                case HARDWARE:
                    if (msg.m_notify.interrupts & timer_irq_set) {
                        timer_int_handler();
                        if (counter % 60 == 0) {
                            idle_time++;
                        }
                    }

                    if (msg.m_notify.interrupts & kbd_irq_set) {
                        kbc_ih();
                        
                        counter = 0;
                        idle_time = 0;

                        uint8_t code = get_key_code();
                        bytes[size++] = code;

                        if (code != 0xE0) {
                            kbd_print_scancode(!(code & KBD_MB), size, bytes);
                            size = 0;
                        }
                    }
                    break;
            }
        }
    }

    timer_unsubscribe_int();
    kbd_unsubscribe_int();

    if (idle_time >= n) printf("Timed out after %d seconds!\n", n);
    
    return 0;
}
