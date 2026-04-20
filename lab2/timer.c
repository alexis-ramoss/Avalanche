#include <lcom/lcf.h>
#include <lcom/timer.h>

#include <stdint.h>

#include "i8254.h"

#include "utils.h"

int int_counter = 0;
int timer_hook_id = 10;

int(get_int_counter)() { return int_counter; }

int(set_int_counter)(int value) { int_counter = value; return 0; }

int(timer_set_frequency)(uint8_t timer, uint32_t freq) {
    /* To be implemented by the students */
    printf("%s is not yet implemented!\n", __func__);

    return 1;
}

int(timer_subscribe_int)(uint8_t *bit_no) {
    int code;

    if ((code = sys_irqsetpolicy(TIMER0_IRQ, IRQ_REENABLE, &timer_hook_id)) !=
        0)
        return code;

    *bit_no = timer_hook_id;

    return 0;
}

int(timer_unsubscribe_int)() {
    int code;

    if ((code = sys_irqrmpolicy(&timer_hook_id)) != 0)
        return code;

    return 0;
}

void(timer_int_handler)() { ++int_counter; }

int(timer_get_conf)(uint8_t timer, uint8_t *st) {
    uint8_t rbCommand = TIMER_RB_CMD | TIMER_RB_COUNT_ | TIMER_RB_SEL(timer);

    if (sys_outb(TIMER_CTRL, rbCommand))
        return 1;

    uint8_t timer_n = 0x00;

    switch (timer) {
    case 0:
        timer_n = TIMER_0;
        break;
    case 1:
        timer_n = TIMER_1;
        break;
    case 2:
        timer_n = TIMER_2;
    default:
        break;
    }

    if (util_sys_inb(timer_n, st))
        return 1;

    return 0;
}

int(timer_display_conf)(uint8_t timer, uint8_t config,
                        enum timer_status_field field) {
    union timer_status_field_val value;

    switch (field) { // Choose what to place in the timer status field value
                     // based on the field received
    case tsf_all:
        value.byte = config;
        break;

    case tsf_initial:
        value.in_mode = (enum timer_init)((config >> 4) & 0x03);
        break;

    case tsf_mode:
        value.count_mode = (config >> 1) & 0x07;
        break;

    case tsf_base:
        value.bcd = (config & 0x01);
        break;

    default:
        return 1;
    }

    return timer_print_config(timer, field, value);
}
