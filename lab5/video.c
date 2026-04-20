#include <stdlib.h>
#include "video.h"

int video_set_vbe_mode(uint16_t mode) {

    reg86_t reg;

    memset(&reg, 0, sizeof(reg86_t));

    reg.intno = 0x10;
    reg.ah = 0x4f;
    reg.al = 0x02;

    // set bit 14 to 1
    reg.bx = mode | BIT(14);

    if( sys_int86(&reg) != OK ) {
        printf("\tvg_exit(): sys_int86() failed \n");
        return 1;
    }

    return 0;
}
