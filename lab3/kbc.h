#include <lcom/lcf.h>

#ifndef _LCOM_KBC_H_
#define _LCOM_KBC_H_

#define KBC_IRQ 1

#define KBC_ST_CMD 0x64
#define KBC_OUT_BUF 0x60
#define KBC_IN_BUF 0x60
#define KBC_ST_REG 0x64
#define KBC_CMD_REG 0x64


#define KBC_PARITY_ERR BIT(7)
#define KBC_TIMEOUT_ERR BIT(6)
#define KBC_IBF BIT(1)
#define KBC_OBF BIT(0)

#define KBC_ST_IBF BIT(1)

#define DELAY_US    20000

#define KBC_READ_CMD 0x20
#define KBC_WRITE_CMD 0x60

int kbc_read_cmd_response();

int kbc_issue_cmd(uint8_t cmd);

int kbc_unsubscribe_int();

int get_kbc_status();

uint8_t get_scancode_byte();

int kbc_subscribe_int(uint8_t *bit_no);

int kbc_poll(uint8_t *byte);

#endif


