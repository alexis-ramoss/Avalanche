#include <lcom/lcf.h>

#include "graphics_card.h"

static char *video_mem;
static vbe_mode_info_t vbe_mode_info;
static unsigned bytes_per_pixel;

int(set_video_mode)(uint16_t mode){
    reg86_t reg;
    memset(&reg, 0, sizeof(reg)); // set reg86_t reg to zeros

    reg.intno = VIDEO_CARD_SERV;
    reg.ah = AH_VBE;
    reg.al = AL_SET_VBE_MODE;
    reg.bx = mode | BIT(14);

    if (sys_int86(&reg) != 0){
        printf("sys_int86() failed\n");

        return 1;
    }
    return 0;
}