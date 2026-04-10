#ifndef _LAB3_UTILS_H_
#define _LAB3_UTILS_H_

#include <stdint.h>

int(util_get_LSB)(uint16_t val, uint8_t *lsb);
int(util_get_MSB)(uint16_t val, uint8_t *msb);
int (util_sys_inb)(int port, uint8_t *value);
void (util_reset_sys_inb_counter)();
uint32_t (util_get_sys_inb_counter)();

#endif