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

int(access_vram_buffer)(uint16_t mode){
    int r;
    struct minix_mem_range mem_range;
    unsigned int vram_base_addr;
    unsigned int vram_size;

    vbe_get_mode_info(mode, &vbe_mode_info);

    vram_base_addr = (unsigned int) vbe_mode_info.PhysBasePtr;

    bytes_per_pixel = (mode_info.BitsPerPixel + 7) / 8;
    vram_size = mode_info.XResolution * mode_info.YResolution * bytes_per_pixel;

    /* Grant memory mapping permissions */
    mem_range.mr_base = (phys_bytes)vram_base_addr;
    mem_range.mr_limit = mem_range.mr_base + vram_size;

    if (OK != (r = sys_privctl(SELF, SYS_PRIV_ADD_MEM, &mem_range)))
        panic("sys_privctl (ADD_MEM) failed: %d\n", r);

    /* Map memory */
    video_mem = vm_map_phys(SELF, (void *)mem_range.mr_base, vram_size);

    if (video_mem == MAP_FAILED)
        panic("couldn't map video memory");

    return 0;
}

int(vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color){
    if (x >= mode_info.XResolution || y >= mode_info.YResolution) {
        printf("out of bounds\n");
        return 1;
    }

    uint8_t *pixel_ptr = (uint8_t *)video_mem + (y * mode_info.BytesPerScanLine) + (x * bytes_per_pixel);

    switch (mode_info.BitsPerPixel) {
    case 32:
        *((uint32_t *)pixel_ptr) = color;
        break;
    case 24:
        pixel_ptr[0] = color & 0xFF;
        pixel_ptr[1] = (color >> 8) & 0xFF;
        pixel_ptr[2] = (color >> 16) & 0xFF;
        break;
    case 16:
    case 15:
        *((uint16_t *)pixel_ptr) = (uint16_t)color;
        break;
    case 8:
        *pixel_ptr = (uint8_t)color;
        break;
    default:
        printf("bad number of bits per pixel\n");
        return 1;
    }

    return 0;
}
