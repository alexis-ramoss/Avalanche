#ifndef _KBD_H_
#define _KBD_H_

#include <lcom/lcf.h>

#define KBD_IRQ 1

#define KBC_STATUS_REG 0x64
#define KBC_BUFFER 0x60

#define KBC_OBF BIT(0)
#define KBC_IBF BIT(1)
#define KBC_SYS BIT(2)
#define KBC_A2 BIT(3)
#define KBC_INH BIT(4)
#define KBC_AUX BIT(5)
#define KBC_TIMEOUT BIT(6)
#define KBC_PARITY BIT(7)

#define KBC_MAKE_OR_BREAK BIT(7)
#define KBC_2_BYTE_IDENTIFIER 0xE0
#define KBC_ESC_CODE 0x81

#define KBC_CMD_REG 0x64

#define KBC_READ_CMD 0x20
#define KBC_WRITE_CMD 0x60

#define KBC_ENABLE_INTERRUPTS_KBD BIT(0)
#define KBC_ENABLE_INTERRUPTS_MOUSE BIT(1)
#define KBC_DISABLE_INTERFACE_KBD BIT(4)
#define KBC_DISABLE_INTERFACE_MOUSE BIT(5)


#define DELAY_US 20000
#define MAX_RETRIES 10

int(get_scancode_ready)();

uint8_t(get_scancode)();


int(kbd_subscribe_int)(uint8_t *bit_no);

int(kbd_unsubscribe_int)();

void(kbc_ih)();


int(kbc_read_cmd_response)(uint8_t *cmd);

int(kbc_read_cmd_byte)(uint8_t *cmd);

int(kbc_write_cmd)(uint8_t bit, bool value);

#endif /* _KBD_H_ */
