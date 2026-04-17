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

int(status_get_and_check)(uint8_t *status){
    if (util_sys_inb(KBC_STATUS_REG, status) != 0) {
        printf("Failed to get status register\n");
        return 1;
    }

    if ((*status & KBC_PARITY) || (*status & KBC_TIMEOUT)) {
        printf("ERROR: KBC Status Register yield a problem.\n");
        return 1;
    }

    return 0;
}

int(mouse_enable_data_reporting_mine)() {
    uint8_t status;

    uint8_t acknowledge;

    int tries = 0;

    while (tries++ < MAX_TRIES) {
        if (status_get_and_check(&status) != 0) {
            return 1;
        }

        if ((status & KBC_IBF) == 0) {
            if (sys_outb(KBC_CMD_REG, KBC_WRITE_TO_AUX) != 0) {
                printf("Failed to get command register\n");
                return 1;
            }
        }

        else {
            tickdelay(micros_to_ticks(DELAY_US));
            continue;
        }

        if (status_get_and_check(&status) != 0) {
            return 1;
        }

        if ((status & KBC_IBF) == 0) {
            if (sys_outb(KBC_WRITE_CMD, KBC_ENABLE_DATA_REPORTING) != 0) {
                printf("Failed to write to command register\n");
                return 1;
            }
        }

        else {
            tickdelay(micros_to_ticks(DELAY_US));
            continue;
        }

        if (status_get_and_check(&status) != 0) {
            return 1;
        }

        if (status & KBC_OBF) {
            if (util_sys_inb(KBC_BUFFER, &acknowledge) != 0) {
                printf("Failed to get output from buffer\n");
                return 1;
            }

            if (acknowledge == KBC_ACKNOWLEDGE_SUCCESS) {
                break;
            }

            else if (acknowledge == KBC_ACKNOWLEDGE_FAILURE ||
                     acknowledge == KBC_ACKNOWLEDGE_ERROR) {
                tickdelay(micros_to_ticks(DELAY_US));
                continue;
            }

            else { // Received code from other interaction or unexpected
                   // behaviour
                tickdelay(micros_to_ticks(DELAY_US));
                continue;
            }
        }
    }

    if (tries == MAX_TRIES) {
        printf("Data reporting enabling timed out\n");
        return 1;
    }

    return 0;
}

int(mouse_disable_data_reporting)() {
    uint8_t status;

    uint8_t acknowledge;

    int tries = 0;

    while (tries++ < MAX_TRIES) {
        if (status_get_and_check(&status) != 0){
            return 1;
        }

        if ((status & KBC_IBF) == 0) {
            if (sys_outb(KBC_CMD_REG, KBC_WRITE_TO_AUX) != 0) {
                printf("Failed to get command register\n");
                return 1;
            }
        }

        else {
            tickdelay(micros_to_ticks(DELAY_US));
            continue;
        }

        if (status_get_and_check(&status) != 0) {
            return 1;
        }

        if ((status & KBC_IBF) == 0) {
            if (sys_outb(KBC_WRITE_CMD, KBC_DISABLE_DATA_REPORTING) != 0) {
                printf("Failed to write to command register\n");
                return 1;
            }
        }

        else {
            tickdelay(micros_to_ticks(DELAY_US));
            continue;
        }

        if (status_get_and_check(&status) != 0) {
            return 1;
        }

        if (status & KBC_OBF) {
            if (util_sys_inb(KBC_BUFFER, &acknowledge) != 0){
                printf("Failed to get output from buffer\n");
                return  1;
            }

            if (acknowledge == KBC_ACKNOWLEDGE_SUCCESS) {
                break;
            }

            else if (acknowledge == KBC_ACKNOWLEDGE_FAILURE ||
                     acknowledge == KBC_ACKNOWLEDGE_ERROR) {
                tickdelay(micros_to_ticks(DELAY_US));
                continue;
            }

            else { // Received code from other interaction or unexpected behaviour
                tickdelay(micros_to_ticks(DELAY_US));
                continue;
            }
        }
    }

    if (tries == MAX_TRIES){
        printf("Data reporting disabling timed out\n");
        return 1;
    }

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

#include <lcom/lcf.h>
// Include your header file here

void parse_mouse_packet(uint8_t raw_bytes[3], struct packet *pp) {
    pp->bytes[0] = raw_bytes[0];
    pp->bytes[1] = raw_bytes[1];
    pp->bytes[2] = raw_bytes[2];

    pp->lb = raw_bytes[0] & MOUSE_LB;
    pp->rb = raw_bytes[0] & MOUSE_RB;
    pp->mb = raw_bytes[0] & MOUSE_MB;

    pp->x_ov = raw_bytes[0] & MOUSE_X_OVF;
    pp->y_ov = raw_bytes[0] & MOUSE_Y_OVF;

    if (raw_bytes[0] & MOUSE_X_SIGN) {
        pp->delta_x = raw_bytes[1] | 0xFF00;
    } else {
        pp->delta_x = raw_bytes[1];
    }

    if (raw_bytes[0] & MOUSE_Y_SIGN) {
        pp->delta_y = raw_bytes[2] | 0xFF00;
    } else {
        pp->delta_y = raw_bytes[2];
    }
}
