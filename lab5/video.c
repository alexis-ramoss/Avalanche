#include <lcom/lcf.h>

#include <stdlib.h>
#include "video.h"
#include <string.h>

static char *video_mem;          /* Virtual address to which VRAM is mapped */

/* Other variables that might be used */
static vbe_mode_info_t vmi;      /* VBE mode info */
static unsigned bytes_per_pixel; /* Number of VRAM bytes per pixel */

static uint16_t x_res;
static uint16_t y_res;


void *(vg_init)(uint16_t mode) {

    if(video_access_vram(mode)) return NULL;

    if(video_set_vbe_mode(mode)) return NULL;

    return (void *)video_mem;
}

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

int video_access_vram(uint16_t mode) {
    int r;
    struct minix_mem_range mr;
    unsigned int vram_base;          /* VRAM's physical addresss */
    unsigned int vram_size;          /* VRAM's size, but you can use the frame-buffer size */

    int fail_count = 0;
    // retry a few times until it returns 0
    while(vbe_get_mode_info(mode, &vmi)) {
        if(fail_count++ > 2) return 1;
    }

    bytes_per_pixel = (vmi.BitsPerPixel + 7) / 8;


    vram_base = vmi.PhysBasePtr;
    x_res = vmi.XResolution;
    y_res = vmi.YResolution;
    vram_size = x_res * y_res * bytes_per_pixel;

    /* Grant memory mapping permissions */
    mr.mr_base = (phys_bytes) vram_base;
    mr.mr_limit = mr.mr_base + vram_size;  

    if( OK != (r = sys_privctl(SELF, SYS_PRIV_ADD_MEM, &mr)))
       panic("sys_privctl (ADD_MEM) failed: %d\n", r);

    /* Map memory */
    video_mem = vm_map_phys(SELF, (void *)mr.mr_base, vram_size);

    if(video_mem == MAP_FAILED)
       panic("couldn't map video memory");
    
    return 0;
}

int (vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color) {

    for(int i = 0; i < len; i++) {
        if(vg_draw_pixel(x + i, y, color)) return 1;
    }

    return 0;
}

int (vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color) {
    if(video_mem == NULL || x >= x_res || y >= y_res) {
        return 1;
    }
    // calculate position
    char *ptr = video_mem + (x + y * x_res) * bytes_per_pixel;

    memcpy(ptr, &color, bytes_per_pixel);
    
    return 0;
}


int (vg_draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color) {
    for(int i = 0; i < height; i++) {
        if(vg_draw_hline(x, y + i, width, color)) return 1;
    }
    return 0;
}

int vg_draw_xpm(xpm_map_t xmap, uint16_t x, uint16_t y) {

    xpm_image_t img;

    if(xpm_load(xmap, bytes_per_pixel == 1 ? XPM_INDEXED : XPM_8_8_8, &img) == NULL) return 1;

    uint8_t *ptr = img.bytes;

    for(int i = 0; i < img.height; i++) {
        for(int j = 0; j < img.width; j++) {
            uint32_t color = 0;
            memcpy(&color, ptr, bytes_per_pixel);
            if(vg_draw_pixel(x + j, y + i, color)) return 1;
            ptr += bytes_per_pixel;
        }
    }
    return 0;
}

