#include <lcom/lcf.h>

#include <mouse.h>
#include <stdint.h>

static int hook_id_mouse = 2;
uint8_t mouse_byte;
bool mouse_error = false;

int (mouse_subscribe_int)(uint8_t *bit_no){
    *bit_no = hook_id_mouse;

    if (sys_irqsetpolicy(MOUSE_IRQ, IRQ_REENABLE | IRQ_EXCLUSIVE, &hook_id_mouse) != 0){
        return 1;
    }

    return 0;
}

int (mouse_unsubscribe_int)(){
    if (sys_irqrmpolicy(&hook_id_mouse) != 0){
        return 1;
    }

    return 0;
}

void (mouse_ih)(){
    uint8_t st;
    mouse_error = false;

    if(util_sys_inb(KBD_STAT_REG, &st) != 0){
        mouse_error = true;
        return;
    }

    if((st & KBD_OBF) && (st & KBD_AUX)){
        if (st & (KBD_PARITY | KBD_TIMEOUT)){
            mouse_error = true;
            return;
        }
        if (util_sys_inb(KBD_OUT_BUFF, &mouse_byte) != 0) {
            mouse_error = true;
        }
    }
}

int (mouse_write_cmd)(uint8_t cmd) {
    uint8_t st, ack;

    for (int i = 0; i < 10; i++){
        util_sys_inb(KBD_STAT_REG, &st);
        if (!(st & KBD_IBF)){
            sys_outb(KBD_CMD_REG, MOUSE_WRITE_BYTE);
            util_sys_inb(KBD_STAT_REG, &st);
            if (!(st & KBD_IBF)){
                sys_outb(KBD_OUT_BUFF, cmd);
                tickdelay(micros_to_ticks(20000));
                util_sys_inb(KBD_OUT_BUFF, &ack);
                if(ack == MOUSE_ACK_BYTE) return 0;
                if (ack == 0xFC) return 1;
            }
        }
        tickdelay(micros_to_ticks(20000));
    }
    return 1;
}

int (mouse_enable_data_reporting_custom)() {
    return mouse_write_cmd(MOUSE_ENABLE_DATA);
}

int (mouse_disable_data_reporting)(){
    return mouse_write_cmd(MOUSE_DISABLE_DATA);
}

void (mouse_parse_packet)(uint8_t *bytes, struct packet *pp){
    pp->bytes[0] = bytes[0];
    pp->bytes[1] = bytes[1];
    pp->bytes[2] = bytes[2];

    pp->lb = bytes[0] & BIT(0);
    pp->rb = bytes[0] & BIT(1);
    pp->mb = bytes[0] & BIT(2);
    pp->x_ov = bytes[0] & BIT(6);
    pp->y_ov = bytes[0] & BIT(7);

    if (bytes[0] & BIT(4)) pp->delta_x = bytes[1] | 0xFF00;
    else pp->delta_x = bytes[1];

    if(bytes[0] & BIT(5)) pp->delta_y = bytes[2] | 0xFF00;
    else pp->delta_y = bytes[2];
}

