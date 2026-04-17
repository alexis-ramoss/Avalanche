#ifndef _MOUSE_H_
#define _MOUSE_H_

#include <lcom/lcf.h>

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

#define MOUSE_IRQ 12

#define MOUSE_WRITE_BYTE 0xD4
#define MOUSE_ENABLE_DATA 0xF4
#define MOUSE_DISABLE_DATA 0xF5
#define MOUSE_ACK_BYTE 0xFA

#define MOUSE_Y_OVERFLOW BIT(7)
#define MOUSE_X_OVERFLOW BIT(6)
#define MOUSE_Y_SIGN BIT(5)
#define MOUSE_X_SIGN BIT(4)
#define MOUSE_ALWAYS_1 BIT(3)
#define MOUSE_MB BIT(2)
#define MOUSE_RB BIT(1)
#define MOUSE_LB BIT(0)

extern uint8_t mouse_byte;

int (mouse_subscribe_int)(uint8_t *bit_no);
int (mouse_unsubscribe_int)();
int (mouse_write_cmd)(uint8_t cmd);
int (mouse_enable_data_reporting_custom)();
int (mouse_disable_data_reporting)();
void (mouse_ih)();
void (mouse_parse_packet)(uint8_t *bytes, struct packet *pp);


#endif /* _MOUSE_H_ */
