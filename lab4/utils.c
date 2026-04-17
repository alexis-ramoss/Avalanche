#include <lcom/lcf.h>
#include <stdint.h>

int(util_get_LSB)(uint16_t val, uint8_t *lsb) {
    *lsb = (val << 8) >> 8;
    return 0;
}

int(util_get_MSB)(uint16_t val, uint8_t *msb) {
    *msb = val << 8;
    return 0;
}

int (util_sys_inb)(int port, uint8_t *byte) {
  uint32_t temp;

  if (byte == NULL) {return 1;}
  if (sys_inb(port, &temp) != 0) {return 1;}

  *byte = (uint8_t) temp;

  return 0;
}
