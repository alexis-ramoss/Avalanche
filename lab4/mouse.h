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

#define KBC_WRITE_TO_AUX 0xD4

#define KBC_ACKNOWLEDGE_SUCCESS 0xFA
#define KBC_ACKNOWLEDGE_FAILURE 0xFE
#define KBC_ACKNOWLEDGE_ERROR 0xFC

#define KBC_ENABLE_DATA_REPORTING 0xF4
#define KBC_DISABLE_DATA_REPORTING 0xF5

#define MOUSE_LB BIT(0)
#define MOUSE_RB BIT(1)
#define MOUSE_MB BIT(2)
#define MOUSE_SYNC_BIT BIT(3)
#define MOUSE_X_SIGN BIT(4)
#define MOUSE_Y_SIGN BIT(5)
#define MOUSE_X_OVF BIT(6)
#define MOUSE_Y_OVF BIT(7)

#define MAX_TRIES 20
#define DELAY_US 10000

uint8_t(get_mouse_packet)();
bool(is_valid_data)();

int(mouse_subscribe_int)(uint8_t *bit_no);
int(mouse_unsubscribe_int)();

int(mouse_enable_data_reporting_mine)();
int(mouse_disable_data_reporting)();

void(mouse_ih)();

void(parse_mouse_packet)(uint8_t raw_bytes[3], struct packet *pp);

#endif /* _MOUSE_H_ */
