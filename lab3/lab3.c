#include <lcom/lab3.h>
#include <lcom/lcf.h>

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
    uint8_t bit_no;
    int ipc_status;
    message msg;
    int r;

    if ((r = kbd_subscribe_int(&bit_no)) != 0) {
        printf("kbd_subscribe_int failed with: %d\n", r);
        return 1;
    }

    while (get_key_code() != KBD_ESC_CODE) {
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
    uint8_t status, data;
    uint8_t scancode[2];
    int size = 0;


    while (true) {
        if (util_sys_inb(KBD_STATUS_REG, &status) != 0) {
            printf("Hardware access denied!\n");
            return 1;
        }

        if (status & KBD_OBF) {
            if (status & KBC_READ_CMD) {
                util_sys_inb(KBD_BUFFER, &data);
                continue;
            }

            if (util_sys_inb(KBC_WRITE_CMD, &data) != 0)
                break;

            scancode[size++] = data;
            if (data == KBD_2_BYTE_IDENTIFIER && size == 1)
                continue;

            kbd_print_scancode(!(data & KBD_MAKE_OR_BREAK), size, scancode);

            if (data == KBD_ESC_CODE)
                return 0;
            size = 0;
        }
        tickdelay(micros_to_ticks(20000));
    }
    return 0;
}

int(kbd_test_timed_scan)(uint8_t n) {
    /* To be completed by the students */
    printf("%s is not yet implemented!\n", __func__);

    return 1;
}
