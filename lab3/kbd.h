#ifndef _KBD_H_
#define _KBD_H_

#include <lcom/lcf.h>

#define KBD_IRQ 1

#define KBD_OUT_BUFF 0x60
#define KBD_IN_BUFF 0x60
#define KBD_STAT_REG 0x64
#define KBD_CMD_REG 0x64

#define KBD_PARITY BIT(7)
#define KBD_TIMEOUT BIT(6)
#define KBD_AUX BIT(5)
#define KBD_INH BIT(4)
#define KBD_A2 BIT(3)
#define KBD_SYS BIT(2)
#define KBD_IBF BIT(1)
#define KBD_OBF BIT(0)

#define KBD_MB BIT(7)
#define KBD_ESC 0x81

extern uint8_t scancode;
extern bool error_ih;

uint8_t(get_key_code)();

void(kbc_ih)();

int(kbd_subscribe_int)();

int(kbd_unsubscribe_int)();

int (kbd_read_out_buffer)(uint8_t *data);

int (kbd_reenable_interrupts)();

int (kbd_test_timed_scan)(uint8_t n);

#endif /* _KBD_H_ */
