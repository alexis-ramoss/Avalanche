#include <lcom/lcf.h>
#include <lcom/lab4.h>

#include <stdint.h>
#include <stdio.h>

#include "mouse.h"
#include "timer.h"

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

int(mouse_test_packet)(uint32_t cnt) {
    uint8_t bit_no;

    int ipc_status;
    message msg;
    int r;

    uint8_t data;
    uint8_t mouse_packet[3];
    int curr_byte = 0;
    struct packet pp;

    if (mouse_enable_data_reporting_mine() != 0) {
        printf("error enabling mouse data reporting\n");
        return 1;
    }

    if (mouse_subscribe_int(&bit_no) != 0) {
        printf("error subscribing to mouse interrupts\n");
        return 1;
    }

    while (cnt > 0) {
        /* Get a request message. */
        if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
            printf("driver_receive failed with: %d", r);
            continue;
        }
        if (is_ipc_notify(ipc_status)) { /* received notification */
            switch (_ENDPOINT_P(msg.m_source)) {
            case HARDWARE: /* hardware interrupt notification */
                if (msg.m_notify.interrupts & BIT(bit_no)) { /* subscribed interrupt */
                    /* process it */
                    mouse_ih();

                    data = get_mouse_packet();
                    
                    if (is_valid_data()){
                        if (curr_byte == 0 && !(data & BIT(3))) { // Synchronize byte number
                            continue;
                        }

                        mouse_packet[curr_byte] = data;

                        curr_byte++;
                        curr_byte %= 3;

                        if (curr_byte == 0){
                            parse_mouse_packet(mouse_packet, &pp);

                            mouse_print_packet(&pp);

                            cnt--;
                        }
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

    if (mouse_unsubscribe_int() != 0) {
        printf("error unsubscribing from mouse interrupts\n");
        return 1;
    }

    if (mouse_disable_data_reporting() != 0){
        printf("error disabling data reporting\n");
        return 1;
    }

    return 0;
}

int(mouse_test_async)(uint8_t idle_time) {
    uint8_t mouse_bit_no;
    uint8_t timer_bit_no;

    int ipc_status;
    message msg;
    int r;

    uint8_t data;
    uint8_t mouse_packet[3];
    int curr_byte = 0;
    struct packet pp;

    extern int int_counter;

    uint8_t curr_idle_time = 0;

    if (mouse_enable_data_reporting_mine() != 0) {
        printf("error enabling mouse data reporting\n");
        return 1;
    }

    if (mouse_subscribe_int(&mouse_bit_no) != 0) {
        printf("error subscribing to mouse interrupts\n");
        return 1;
    }

    if (timer_subscribe_int(&timer_bit_no) != 0) {
        printf("error subscribing to timer interrupts\n");
        return 1;
    }

    
    while (curr_idle_time < idle_time) {
        /* Get a request message. */
        if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
            printf("driver_receive failed with: %d", r);
            continue;
        }
        if (is_ipc_notify(ipc_status)) { /* received notification */
            switch (_ENDPOINT_P(msg.m_source)) {
            case HARDWARE: /* hardware interrupt notification */
                if (msg.m_notify.interrupts &
                    BIT(mouse_bit_no)) { /* subscribed interrupt */
                    /* process it */
                    mouse_ih();

                    data = get_mouse_packet();

                    if (is_valid_data()) {
                        if (curr_byte == 0 &&
                            !(data & BIT(3))) { // Synchronize byte number
                            continue;
                        }

                        mouse_packet[curr_byte] = data;

                        curr_byte++;
                        curr_byte %= 3;

                        if (curr_byte == 0) {
                            parse_mouse_packet(mouse_packet, &pp);

                            mouse_print_packet(&pp);

                            curr_idle_time = 0;
                            int_counter = 0;
                        }
                    }
                }

                else if (msg.m_notify.interrupts &
                         BIT(timer_bit_no)) { /* subscribed interrupt */
                    /* process it */
                    timer_int_handler();

                    if (int_counter % 60 == 0) {
                        curr_idle_time++;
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

    if (mouse_unsubscribe_int() != 0) {
        printf("error unsubscribing from mouse interrupts\n");
        return 1;
    }

    if (timer_unsubscribe_int() != 0) {
        printf("error unsubscribing from timer interrupts\n");
        return 1;
    }

    if (mouse_disable_data_reporting() != 0) {
        printf("error disabling data reporting\n");
        return 1;
    }

    return 0;
}
