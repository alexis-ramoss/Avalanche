#include <lcom/lcf.h>

#include <stdint.h>
#include <stdio.h>

#include "mouse.h"

int mouse_hook_id = 4;
int mouse_hook_id_orig = 4;

uint8_t data;
bool valid_data = false;

uint8_t(get_mouse_packet)(){ return data; }

bool(is_valid_data)(){ return valid_data; }

int(mouse_subscribe_int)(uint8_t *bit_no){
    int code;

    *bit_no = mouse_hook_id_orig;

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



void(mouse_ih)(){
    uint8_t status;

    valid_data = false;

    if (util_sys_inb(KBC_STATUS_REG, &status) != 0){
        printf("Failed to get status register\n");
        return;
    }

    if ((status & KBC_PARITY) || (status & KBC_TIMEOUT)) {
        if (status & KBC_OBF)
            util_sys_inb(KBC_BUFFER, &data); // Discard the output buffer in case of error

        printf("ERROR: KBC Status Register yield a problem.\n");
        return;
    }

    else if ((status & KBC_OBF) && (status & KBC_AUX)) {
        if (util_sys_inb(KBC_BUFFER, &data) != 0){
            printf("Failed to get output from buffer\n");
            return;
        }

        valid_data = true;
    }
}

