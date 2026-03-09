#include "bitwise.h"
#include <stdarg.h>
#include <stdint.h>

#define TODO return 255

uint8_t clear(uint8_t msk, int pos) {
    uint8_t inversor = 0b1;

    inversor = inversor << pos;

    msk &= ~inversor;

    return msk;
}

uint8_t set(uint8_t msk, int pos) {
    uint8_t inversor = 0b1;

    inversor = inversor << pos;

    msk |= inversor;

    return msk;
}

bool is_set(uint8_t msk, int pos) {
    uint8_t mask = 0b1;

    mask = mask << pos;

    return msk & mask;
}

uint8_t lsb(uint16_t wide_msk) {
    uint16_t mask = 0x00FF;

    return (uint8_t)(wide_msk & mask);
}

uint8_t msb(uint16_t wide_msk) {
    uint16_t mask = 0xFF00;

    mask = wide_msk & mask;

    mask = mask >> 8;

    return (uint8_t)(mask);
}

uint8_t mask(int pos, ...) {
    va_list args;

    uint8_t mask = 0b0;

    va_start(args, pos);

    uint16_t current = pos;

    while (current != (uint16_t)MSK_END) {
        mask = set(mask, current);

        current = va_arg(args, int);
    }

    va_end(args);

    return mask;
}
