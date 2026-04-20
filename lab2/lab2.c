#include <lcom/lcf.h>
#include <lcom/lab2.h>

#include <stdbool.h>
#include <stdint.h>

#include "timer.h"

int main(int argc, char *argv[])
{
    // sets the language of LCF messages (can be either EN-US or PT-PT)
    lcf_set_language("EN-US");

    // enables to log function invocations that are being "wrapped" by LCF
    // [comment this out if you don't want/need it]
    lcf_trace_calls("/home/lcom/labs/lab2/trace.txt");

    // enables to save the output of printf function calls on a file
    // [comment this out if you don't want/need it]
    lcf_log_output("/home/lcom/labs/lab2/output.txt");

    // handles control over to LCF
    // [LCF handles command line arguments and invokes the right function]
    if (lcf_start(argc, argv))
        return 1;

    // LCF clean up tasks
    // [must be the last statement before return]
    lcf_cleanup();

    return 0;
}

int(timer_test_read_config)(uint8_t timer, enum timer_status_field field)
{
    uint8_t st;

    if (timer_get_conf(timer, &st))
        return 1;

    if (timer_display_conf(timer, st, field))
        return 1;

    return 0;
}

int(timer_test_time_base)(uint8_t timer, uint32_t freq)
{
    /* To be implemented by the students */
    printf("%s is not yet implemented!\n", __func__);

    return 1;
}

int(timer_test_int)(uint8_t time)
{
    int ipc_status;
    message msg;
    int r;

    uint8_t bit_no;

    if ((r = timer_subscribe_int(&bit_no)) != 0){
        printf("timer_subscribe_int failed with: %d\n", r);
        return 1;
    }

    while (get_int_counter() < (time*60))
    {
        /* Get a request message. */
        if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0)
        {
            printf("driver_receive failed with: %d\n", r);
            continue;
        }
        if (is_ipc_notify(ipc_status))
        { /* received notification */
            switch (_ENDPOINT_P(msg.m_source))
            {
            case HARDWARE: /* hardware interrupt notification */
                if (msg.m_notify.interrupts & BIT(bit_no))
                {                   /* subscribed interrupt */
                     /* process it */
                    timer_int_handler();
                    
                    if ((get_int_counter() % 60) == 0) timer_print_elapsed_time();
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

    if ((r = timer_unsubscribe_int()) != 0){
        printf("timer_unsubscribe_int failed with: %d\n", r);
        return 1;
    }

    return 0;
}
