#include <lcom/lcf.h>
#include <kbd.h>

#include <stdint.h>

int hook_id = 9;
int key_code;

int(kbd_subscribe_int)(uint8_t *bit_no)
{
    int code;

    if ((code = sys_irqsetpolicy(KBD_IRQ, IRQ_REENABLE | IRQ_EXCLUSIVE, &hook_id)) != 0) return code;

    *bit_no = hook_id;

    return 0;
}

int(kbd_unsubscribe_int)()
{
    int code;

    if ((code = sys_irqrmpolicy(&hook_id)) != 0) return code;

    return 0;
}

void (kbc_ih)()
{
    uint8_t status;

    sys_inb(KBD_STATUS_REG, &status);

    if ((status & KBD_PARITY) && (status & KBD_TIMEOUT)) {
        
    }
}

int(kbd_get_conf)()
{
    uint8_t rbCommand = TIMER_RB_CMD | TIMER_RB_COUNT_ | TIMER_RB_SEL(timer);

    if (sys_outb(TIMER_CTRL, rbCommand)) return 1;

    uint8_t timer_n = 0x00;

    if (util_sys_inb(timer_n, st)) return 1;

    return 0;
}