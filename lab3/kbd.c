#include <lcom/lcf.h>

#include "kbd.h"

#include <stdint.h>

int hook_id_kbd = 3; // For notification on bit 3

uint8_t key_codes[2];

uint8_t scancode[2];
bool scancode_ready = false;
int scancode_size = 0;

uint8_t get_key_code() { return key_codes[0]; }

int(kbd_subscribe_int)(uint8_t *bit_no) {
    int code;
    *bit_no = hook_id_kbd;

    if ((code = sys_irqsetpolicy(KBD_IRQ, IRQ_REENABLE | IRQ_EXCLUSIVE,
                                 &hook_id_kbd)) != 0)
        return code;

    return 0;
}

int(kbd_unsubscribe_int)() {
    int code;

    if ((code = sys_irqrmpolicy(&hook_id_kbd)) != 0)
        return code;

    return 0;
}

void(kbc_ih)() {
    uint8_t status;
    uint8_t data;
    int currByte = 0;

    if (util_sys_inb(KBC_STATUS_REG, &status) != 0)
        return;

    if ((status & KBC_PARITY) || (status & KBC_TIMEOUT)) {
        if (status & KBC_OBF)
            util_sys_inb(KBC_BUFFER, &data); // Discard the output buffer in case of error

        printf("ERROR: Keyboard Status Register yield a problem.\n");
    }

    else if ((status & KBC_OBF) && !(status & KBC_AUX)) {
        util_sys_inb(KBC_BUFFER, &data);

        key_codes[currByte] = data;

        currByte++;

        if (key_codes[0] == KBC_2_BYTE_IDENTIFIER && currByte == 1) {
            return;
        }

        bool make = (data & KBC_MAKE_OR_BREAK) ? false : true;
        kbd_print_scancode(make, currByte, &data);

        currByte = 0;
    }
}

int(kbc_read_cmd_response)(uint8_t *cmd) {
    uint8_t status;
    for (int i = 0; i < MAX_RETRIES; i++){
        if (util_sys_inb(KBC_STATUS_REG, &status) != 0){
            printf("Failed to get status register\n");
            return 1;
        }
        
        if (status & KBC_OBF) {
            if (util_sys_inb(KBC_BUFFER, cmd) != 0) {
                printf("Failed to get output from buffer\n");
                return 1;
            }
            return 0;
        }
        else tickdelay(micros_to_ticks(DELAY_US));
    }
    printf("Couldn't get key code\n");
    return 1;
}

int(kbc_read_cmd_byte)(uint8_t *cmd) {
    uint8_t status;

    if (sys_outb(KBC_CMD_REG, KBC_READ_CMD) != 0) {
        printf("Failed to send read command\n");
        return 1;
    }

    for (int i = 0; i < MAX_RETRIES; i++) {
        if (util_sys_inb(KBC_STATUS_REG, &status) != 0){
            printf("Failed to get status register\n");
            return 1;
        }
        
        if (status & KBC_OBF) {
            if (util_sys_inb(KBC_BUFFER, cmd) != 0){
                printf("Failed to get output from buffer\n");
                return 1;
            }
            return 0;
        } else
            tickdelay(micros_to_ticks(DELAY_US/MAX_RETRIES));
    }
    printf("Couldn't get command byte\n");
    return 1;
}

int(kbc_write_cmd)(uint8_t bit, bool value) {
    uint8_t status;
    uint8_t cmd;

    if (kbc_read_cmd_byte(&cmd) != 0)
        return 1;

    if (value)
        cmd |= bit;
    else
        cmd &= ~bit;

    if (sys_outb(KBC_CMD_REG, KBC_WRITE_CMD) != 0) {
        printf("Failed to send write command\n");
        return 1;
    }

    for (int i = 0; i < MAX_RETRIES; i++) {
        if (util_sys_inb(KBC_STATUS_REG, &status) != 0) {
            printf("Failed to get status register\n");
            return 1;
        }

        if (!(status & KBC_IBF)) {
            if (sys_outb(KBC_BUFFER, cmd) != 0){
                printf("Failed to send command byte\n");
                return 1;
            }
            if ((status & (KBC_PARITY | KBC_TIMEOUT)) != 0){
                printf("Parity/Timeout error\n");
                return 1;
            }
            return 0;
        }
        else tickdelay(micros_to_ticks(DELAY_US/MAX_RETRIES));
    }
    printf("Couldn't send command byte\n");
    return 1;
}
