#ifndef _KBD_H_
#define _KBD_H_

#include <lcom/lcf.h>

#define KBD_IRQ 1

#define KBD_STATUS_REG 0x64
#define KBD_BUFFER 0x60

#define KBD_OBF BIT(0)
#define KBD_IBF BIT(1)
#define KBD_SYS BIT(2)
#define KBD_A2 BIT(3)
#define KBD_INH BIT(4)
#define KBD_AUX BIT(5)
#define KBD_TIMEOUT BIT(6)
#define KBD_PARITY BIT(7)

#define KBD_MAKE_OR_BREAK BIT(7)
#define KBD_2_BYTE_IDENTIFIER 0xE0
#define KBD_ESC_CODE 0x81

uint8_t(get_key_code)();

int(kbd_subscribe_int)(uint8_t *bit_no);

int(kbd_unsubscribe_int)();

void(kbc_ih)();

#endif /* _KBD_H_ */
