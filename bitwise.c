#include "bitwise.h"
#include <stdarg.h>

#define TODO return 255

uint8_t clear(uint8_t msk, int pos) {
    return msk & ~(0x1 << pos);
  }

uint8_t set(uint8_t msk, int pos) {
    return msk | (0x1 << pos);
  }

bool is_set(uint8_t msk, int pos) {
    return msk & (0x1 << pos);
 }

uint8_t lsb(uint16_t wide_msk) {
    return wide_msk & 0xFF;
 }

uint8_t msb(uint16_t wide_msk) {
    return wide_msk >> 8;
 }

uint8_t mask(int pos, ...) {
    uint8_t msk = 0x0;

    va_list list;

    va_start(list, pos);

    int p = pos;
    while(p != MSK_END){
        msk = set(msk, p);
        p = va_arg(list, int);
    }
    
    va_end(list);

    return msk;
 }
