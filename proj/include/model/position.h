#ifndef _POSITION_H_
#define _POSITION_H_

#include <stdint.h>

typedef struct position {
    uint16_t x;
    uint16_t y;
    // z-index may be required
    // uint16_t z;
} position;


#endif /* _POSITION_H_ */
