#include <lcom/lcf.h>

#include <stdint.h>

int(util_get_LSB)(uint16_t val, uint8_t *lsb)
{
    *lsb = (val << 8) >> 8;

    return 0;
}

int(util_get_MSB)(uint16_t val, uint8_t *msb)
{
    *msb = val << 8;

    return 0;
}

int(util_sys_inb)(int port, uint8_t *value)
{
    uint32_t buffer;

    if (sys_inb(port, &buffer))
        return 1;

    *value = buffer;

    return 0;
}
