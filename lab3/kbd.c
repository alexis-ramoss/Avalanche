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
    
}