#include <lcom/lab3.h>
#include <lcom/lcf.h>

#include "kbd.h"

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
    uint8_t bit_no;
    int ipc_status;
    message msg;
    int r;

    if ((r = kbd_subscribe_int(&bit_no)) != 0) {
        printf("kbd_subscribe_int failed with: %d\n", r);
        return 1;
    }

    while (get_key_code() != KBC_ESC_CODE) {
        /* Get a request message. */
        if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
            printf("driver_receive failed with: %d", r);
            continue;
        }
        if (is_ipc_notify(ipc_status)) { /* received notification */
            switch (_ENDPOINT_P(msg.m_source)) {
            case HARDWARE: /* hardware interrupt notification */
                if (msg.m_notify.interrupts &
                    BIT(bit_no)) { /* subscribed interrupt */
                    /* process it */
                    kbc_ih();
                }
                break;
            default:
                break; /* no other notifications expected: do nothing */
            }
        } else { /* received a standard message, not a notification */
                 /* no standard messages expected: do nothing */
        }
    }

    if ((r = kbd_unsubscribe_int()) != 0) {
        printf("kbd_unsubscribe_int failed with: %d\n", r);
        return 1;
    }

    return 0;
}

int(kbd_test_poll)() {
    uint8_t data = 0x0;
    uint8_t scancode[2];
    int code_size = 0;

    while (data != KBC_ESC_CODE) {
        if (kbc_read_cmd_response(&data) != 0)
            continue;

        scancode[code_size++] = data; // Grabs possibly a 1 or 2 byte scan code

        if (data == KBC_2_BYTE_IDENTIFIER && code_size == 1)
            continue;

        kbd_print_scancode(!(data & KBC_MAKE_OR_BREAK), code_size, scancode);

        code_size = 0;

        tickdelay(micros_to_ticks(DELAY_US / MAX_RETRIES));
    }

    if (kbc_write_cmd((KBC_ENABLE_INTERRUPTS_KBD), true) != 0) {
        return 1;
    }
    printf("Interrupts back up\n");

    return 0;
}

// Extern variables linked from timer.c
extern int int_counter;

// Extern variables linked from your kbd.c (Adjust names if you named them
// differently)
extern uint8_t scancode[2];
extern int scancode_size;
extern bool scancode_ready;

int(kbd_test_timed_scan)(uint8_t n) {
    int ipc_status, r;
    message msg;
    uint8_t kbd_bit_no, timer_bit_no;

    // 1. Subscribe to both interrupts
    if (kbd_subscribe_int(&kbd_bit_no) != 0)
        return 1;
    if (timer_subscribe_int(&timer_bit_no) != 0)
        return 1;

    // Create the masks for checking which interrupt fired
    uint32_t kbd_irq_set = BIT(kbd_bit_no);
    uint32_t timer_irq_set = BIT(timer_bit_no);

    int_counter = 0; // Reset the idle timer
    bool is_esc = false;

    // The default timer frequency is 60Hz. So n seconds = n * 60 interrupts.
    int time_limit = n * 60;

    // 2. The combined event loop
    // Runs until ESC is pressed OR the idle time limit is reached
    while (!is_esc && (int_counter < time_limit)) {

        if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
            printf("driver_receive failed with: %d", r);
            continue;
        }

        if (is_ipc_notify(ipc_status)) {
            switch (_ENDPOINT_P(msg.m_source)) {
            case HARDWARE:

                // --- TIMER INTERRUPT DETECTED ---
                if (msg.m_notify.interrupts & timer_irq_set) {
                    timer_int_handler(); // Increments int_counter
                }

                // --- KEYBOARD INTERRUPT DETECTED ---
                if (msg.m_notify.interrupts & kbd_irq_set) {
                    kbc_ih(); // Read from the KBC buffer

                    // If the scancode is fully assembled (handles 2-byte codes)
                    if (scancode_ready) {

                        bool make = !(scancode[scancode_size - 1] & 0x80);
                        kbd_print_scancode(make, scancode_size, scancode);

                        // Check if the released key was ESC (0x81)
                        if (scancode[scancode_size - 1] == 0x81) {
                            is_esc = true;
                        }

                        // CRITICAL STEP: Reset the idle timer because a key was
                        // pressed!
                        int_counter = 0;

                        // Reset scancode array state for the next keypress
                        scancode_size = 0;
                        scancode_ready = false;
                    }
                }
                break;
            default:
                break;
            }
        }
    }

    // 3. Unsubscribe from both devices before exiting
    if (kbd_unsubscribe_int() != 0){
        printf("kbd_unsubscribe_int failed");
        return 1;
    }
    if (timer_unsubscribe_int() != 0){
        printf("timer_unsubscribe_int failed");
        return 1;
    }

    return 0;
}
