#ifndef _LAB3_KBC_H_
#define _LAB3_KBC_H_

#include <stdbool.h>
#include <stdint.h>

#define KBC_ST_REG 0x64
#define KBC_CMD_REG 0x64
#define KBC_OUT_BUF 0x60
#define KBC_IN_BUF 0x60

#define KBC_ST_OBF BIT(0)
#define KBC_ST_IBF BIT(1)
#define KBC_ST_AUX BIT(5)
#define KBC_ST_TIMEOUT BIT(6)
#define KBC_ST_PARITY BIT(7)

#define KBC_CMD_READ_CMD_BYTE 0x20
#define KBC_CMD_WRITE_CMD_BYTE 0x60

#define KBC_CB_INT BIT(0)

#define KBC_RETRIES 10
#define KBC_DELAY_US 20000

int (kbc_subscribe_int)(uint8_t *bit_no);
int (kbc_unsubscribe_int)();
void (kbc_ih)();
int (kbc_get_scancode_byte)(uint8_t *byte, bool *error);
void (kbc_reset_state)();
int (kbc_read_scancode_poll)(uint8_t *byte, bool *error);
int (kbc_read_cmd_byte)(uint8_t *cmd_byte);
int (kbc_write_cmd_byte)(uint8_t cmd_byte);

#endif