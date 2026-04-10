#include <lcom/lcf.h>
#include <lcom/lab3.h>

#include <kbd.h>

#include <stdbool.h>
#include <stdint.h>

int main(int argc, char *argv[])
{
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

int(kbd_test_scan)()
{
    extern uint8_t key_code;
    uint8_t bit_no;
    int ipc_status;
    message msg;
    int r;

    if ((r = kbd_subscribe_int(&bit_no)) != 0){
        printf("kbd_subscribe_int failed with: %d\n", r);
        return 1;
    }

    while (key_code != 0x81)
    { /* You may want to use a different condition */
        /* Get a request message. */
        if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0)
        {
            printf("driver_receive failed with: %d", r);
            continue;
        }
        if (is_ipc_notify(ipc_status))
        { /* received notification */
            switch (_ENDPOINT_P(msg.m_source))
            {
            case HARDWARE: /* hardware interrupt notification */
                if (msg.m_notify.interrupts & BIT(bit_no))
                {       /* subscribed interrupt */
                    /* process it */
                    kbc_ih();

                    kbd_print_scancode((key_code & KBD_MAKE_OR_BREAK) ? 0 : 1, 0x1, &key_code);
                }
                break;
            default:
                break; /* no other notifications expected: do nothing */
            }
        }
        else
        { /* received a standard message, not a notification */
            /* no standard messages expected: do nothing */
        }
    }

    if ((r = kbd_unsubscribe_int()) != 0){
        printf("kbd_unsubscribe_int failed with: %d\n", r);
        return 1;
    }

    return 0;
}

int(kbd_test_poll)()
{
    /* To be completed by the students */
    printf("%s is not yet implemented!\n", __func__);

    return 1;
}

int(kbd_test_timed_scan)(uint8_t n)
{
    /* To be completed by the students */
    printf("%s is not yet implemented!\n", __func__);

    return 1;
}
