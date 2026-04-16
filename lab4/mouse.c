#include <lcom/lcf.h>

#include <stdint.h>
#include <stdio.h>

#include "mouse.h"

int mouse_hook_id = 4;

int(mouse_subscribe_int)(uint8_t *bit_no){
    int code;
    *bit_no = mouse_hook_id;

    if ((code = sys_irqsetpolicy(MOUSE_IRQ, IRQ_REENABLE | IRQ_EXCLUSIVE, &mouse_hook_id)) != 0)
        return code;

    return 0;
}

int(mouse_unsubscribe_int)(){
    int code;

    if ((code = sys_irqrmpolicy(&mouse_hook_id)) != 0)
        return code;

    return 0;
}

void(mouse_ih)();