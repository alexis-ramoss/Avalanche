#include <lcom/lcf.h>
#include <lcom/timer.h>

#include <stdint.h>

#include "i8254.h"

int(timer_set_frequency)(uint8_t timer, uint32_t freq)
{
    /* To be implemented by the students */
    printf("%s is not yet implemented!\n", __func__);

    return 1;
}

int(timer_subscribe_int)(uint8_t *bit_no)
{
    /* To be implemented by the students */
    printf("%s is not yet implemented!\n", __func__);

    return 1;
}

int(timer_unsubscribe_int)()
{
    /* To be implemented by the students */
    printf("%s is not yet implemented!\n", __func__);

    return 1;
}

void(timer_int_handler)()
{
    /* To be implemented by the students */
    printf("%s is not yet implemented!\n", __func__);
}

int(timer_get_conf)(uint8_t timer, uint8_t *st)
{
    uint8_t rbCommand = TIMER_RB_CMD | TIMER_RB_COUNT_ | TIMER_RB_SEL(timer);

    if (sys_outb(TIMER_CTRL, rbCommand)) return 1;

    if (util_sys_inb(TIMER_0, st)) return 1;

    return 0;
}

int(timer_display_conf)(uint8_t timer, uint8_t config,
                        enum timer_status_field field)
{
    union timer_status_field_val value;

    switch (field) { // Choose what to place in the timer status field value based on the field received
        case tsf_all:
            value.byte = config;
            break;

        case tsf_initial:
            value.in_mode = (enum timer_init) ((config >> 4) & 0x03); 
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
