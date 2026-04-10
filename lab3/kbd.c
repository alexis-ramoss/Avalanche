#include <lcom/lcf.h>

#include <kbd.h>

#include <stdint.h>

int hook_id = 3; // For notification on bit 3

uint8_t key_codes[2];

uint8_t get_key_code() { return key_codes[0]; }

int(kbd_subscribe_int)(uint8_t *bit_no) {
    int code;
    *bit_no = hook_id;

    if ((code = sys_irqsetpolicy(KBD_IRQ, IRQ_REENABLE | IRQ_EXCLUSIVE,
                                 &hook_id)) != 0)
        return code;

    return 0;
}

int(kbd_unsubscribe_int)() {
    int code;

    if ((code = sys_irqrmpolicy(&hook_id)) != 0)
        return code;

    return 0;
}

void(kbc_ih)() {
    uint8_t status;
    uint8_t data;
    int currByte = 0;

    if (util_sys_inb(KBD_STATUS_REG, &status) != 0)
        return;

    if ((status & KBD_PARITY) || (status & KBD_TIMEOUT)) {
        if (status & KBD_OBF)
            util_sys_inb(KBD_BUFFER,
                         &data); // Discard the output buffer in case of error

        printf("ERROR: Keyboard Status Register yield a problem.\n");
    }

    else if ((status & KBD_OBF) && !(status & KBD_AUX)) {
        util_sys_inb(KBD_BUFFER, &data);

        key_codes[currByte] = data;

        currByte++;

        if (key_codes[0] == KBD_2_BYTE_IDENTIFIER && currByte == 1) {
            return;
        }

        bool make = (data & KBD_MAKE_OR_BREAK) ? false : true;
        kbd_print_scancode(make, currByte, &data);

        currByte = 0;
    }
}
