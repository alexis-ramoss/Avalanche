#include <lcom/lcf.h>

#define KBC_IRQ 1;

#define KBC_IN_OUT 0x60
#define KBC_ST_CMD 0x64

#define KBC_PARITY BIT(7)
#define KBC_TIMEOUT BIT(6)
#define KBC_IBF BIT(1)
#define KBC_OBF BIT(0)


