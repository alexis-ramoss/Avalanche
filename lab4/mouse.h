#ifndef _LCOM_MOUSE_H_
#define _LCOM_MOUSE_H_

#include <lcom/lcf.h>


#define MOUSE_IRQ 12


#define MOUSE_OUT_BUF 0x60
#define MOUSE_IN_BUF 0x60
#define MOUSE_ST_REG 0x64
#define MOUSE_CMD_REG 0x64

#define MOUSE_EN_REP 0xF4
#define MOUSE_DIS_REP 0xF5

#define MOUSE_CMD_SUCCESS 0xFA
#define MOUSE_CMD_ERROR 0xFE
#define MOUSE_CMD 0xD4

#define MOUSE_PARITY_ERR BIT(7)
#define MOUSE_TIMEOUT_ERR BIT(6)
#define MOUSE_IBF BIT(1)
#define MOUSE_OBF BIT(0)

#define DELAY_US 20000

#define MOUSE_ST_IBF BIT(1)

int get_mouse_status();

uint8_t get_mouse_received_byte();

int mouse_unsubscribe_int();

int mouse_subscribe_int(uint8_t *bit_no);

int mouse_disable_data_reporting();

int mouse_issue_cmd(uint8_t cmd);

int mouse_read_cmd_response();

int mouse_write_cmd_arg(uint8_t arg);

int my_mouse_enable_data_reporting();

#endif

