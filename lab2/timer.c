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

    uint8_t timer_n = 0x00;

    switch (timer)
    {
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

    if (util_sys_inb(timer_n, st)) return 1;

    return 0;
}

int(timer_display_conf)(uint8_t timer, uint8_t st,
                        enum timer_status_field field)
{
    /* To be implemented by the students */
    printf("%s is not yet implemented!\n", __func__);

    return 1;
}
