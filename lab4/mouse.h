#ifndef _MOUSE_H_
#define _MOUSE_H_

#include <lcom/lcf.h>

#define MOUSE_IRQ 12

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

#define KBC_CMD_REG 0x64

#define KBC_READ_CMD 0x20
#define KBC_WRITE_CMD 0x60

#define KBC_ENABLE_INTERRUPTS_KBD BIT(0)
#define KBC_ENABLE_INTERRUPTS_MOUSE BIT(1)
#define KBC_DISABLE_INTERFACE_KBD BIT(4)
#define KBC_DISABLE_INTERFACE_MOUSE BIT(5)

int(mouse_subscribe_int)(uint8_t *bit_no);
int(mouse_unsubscribe_int)();

void(mouse_ih)();

#endif /* _MOUSE_H_ */
