#include <lcom/lcf.h>

#include <kbd.h>
#include <stdint.h>


static int hook_id_kbd = KBD_IRQ; 
uint8_t scancode = 0; 
bool error_ih = false; 

void (kbc_ih)(void) {
    uint8_t status;

    if (util_sys_inb(KBD_STAT_REG, &status) != 0) {
        error_ih = true;
        return;
    }

    if (status & KBD_OBF) {
        uint8_t temp_data;
        
        if (util_sys_inb(KBD_OUT_BUFF, &temp_data) != 0) {
            error_ih = true;
            return;
        }

        if (status & (KBD_PARITY | KBD_TIMEOUT)) {
            error_ih = true; 
        } 
        else {
            scancode = temp_data;
            error_ih = false; 
        }
    }
    else {
        error_ih = true; 
    }
}

uint8_t (get_key_code)(void) {
    return scancode;
}

int (kbd_subscribe_int)(uint8_t *bit_no) {
    if (bit_no == NULL) return 1;
    *bit_no = BIT(hook_id_kbd);

    if (sys_irqsetpolicy(KBD_IRQ, IRQ_REENABLE | IRQ_EXCLUSIVE, &hook_id_kbd) != 0) {
        return 1;
    }
    return 0;
}

int (kbd_unsubscribe_int)() {
    if (sys_irqrmpolicy(&hook_id_kbd) != 0) {
        return 1;
    }
    return 0;
}

int (kbd_read_out_buffer)(uint8_t *data) {
    uint8_t stat;
    while( 1 ) {
        if (util_sys_inb(KBD_STAT_REG, &stat) != 0) return 1;
        if( stat & KBD_OBF ) {
            if (util_sys_inb(KBD_OUT_BUFF, data) != 0) return 1;
            if ( (stat & (KBD_PARITY | KBD_TIMEOUT)) == 0 )
                return 0;
            else
                return 1;
        }
        tickdelay(micros_to_ticks(20000));
    }
}

int (kbd_reenable_interrupts)() {
    uint8_t cmd_byte;

    if (sys_outb(KBD_CMD_REG, 0x20) != 0) return 1;

    if (util_sys_inb(KBD_OUT_BUFF, &cmd_byte) != 0) return 1;

    cmd_byte |= BIT(0);

    if (sys_outb(KBD_CMD_REG, 0x60) != 0) return 1;

    if (sys_outb(KBD_IN_BUFF, cmd_byte) != 0) return 1;

    return 0;
}
