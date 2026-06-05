#include <lcom/lcf.h>

#include "graphics_card.h"

static char *video_mem;
static char *draw_mem;
static vbe_mode_info_t vbe_mode_info;
static unsigned bytes_per_pixel;
static size_t frame_buffer_size;
static uint8_t current_buffer = 0;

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

    bytes_per_pixel = (vbe_mode_info.BitsPerPixel + 7) / 8;
    frame_buffer_size = (size_t)vbe_mode_info.BytesPerScanLine * vbe_mode_info.YResolution;
    vram_size = (unsigned int)frame_buffer_size;

    /* Grant memory mapping permissions */
    mem_range.mr_base = (phys_bytes)vram_base_addr;
    mem_range.mr_limit = mem_range.mr_base + vram_size * 2;

    if (OK != (r = sys_privctl(SELF, SYS_PRIV_ADD_MEM, &mem_range)))
        panic("sys_privctl (ADD_MEM) failed: %d\n", r);

    /* Map memory */
    video_mem = vm_map_phys(SELF, (void *)mem_range.mr_base, vram_size * 2);

    if (video_mem == MAP_FAILED)
        panic("couldn't map video memory");

    current_buffer = 0;
    draw_mem = video_mem + frame_buffer_size;

    return 0;
}

int(vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color){
    if (x >= vbe_mode_info.XResolution || y >= vbe_mode_info.YResolution) {
        return 1;
    }

    memcpy((uint8_t *)draw_mem + (y * vbe_mode_info.BytesPerScanLine) +
               (x * bytes_per_pixel), 
               &color, bytes_per_pixel);

    return 0;
}

int(vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color){
    for (int i = 0; i < len; i++){
        if (vg_draw_pixel(x + i, y, color) != OK){
            return 1;
        }
    }

    return 0;
}

int(vg_flip_page)() {
    reg86_t reg;
    memset(&reg, 0, sizeof(reg));

    reg.intno = VIDEO_CARD_SERV;
    reg.ah = AH_VBE;
    reg.al = AL_SET_DISPLAY_START;
    reg.bl = BH_SET_DISPLAY_START_SUBFUNCTION; // Set Display Start
    reg.bh = BL_SET_DISPLAY_START_RESERVED; // Reserved
    reg.cx = CX_SET_DISPLAY_START_HORIZONTAL_OFFSET_ZERO;    // First Pixel In ScanLine

    if (current_buffer == 0) {
        reg.dx = vbe_mode_info.YResolution;
        current_buffer = 1;
        draw_mem = video_mem;
    } else {
        reg.dx = 0;
        current_buffer = 0;
        draw_mem = video_mem + frame_buffer_size;
    }

    if (sys_int86(&reg) != 0) {
        return 1;
    }

    return 0;
}

int(vg_draw_img_bytes)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t* bytes) {
    if(bytes == NULL || x < 0 || y < 0 || width < 0 || height < 0 || x > vbe_mode_info.XResolution || y > vbe_mode_info.YResolution) 
        return 1;
    
    // avoid drawing out of bounds    
    uint16_t length = x + width > vbe_mode_info.XResolution ? vbe_mode_info.XResolution - x : width;

    for(int i = 0; i < height && y + i < vbe_mode_info.YResolution; i++) {

        uint8_t *line_ptr = (uint8_t *)draw_mem + ((y + i) * vbe_mode_info.BytesPerScanLine) + (x * bytes_per_pixel);

        memcpy(line_ptr, bytes + (i * width * bytes_per_pixel),
               length * bytes_per_pixel);
    }
    return 0;
}

int(vg_draw_img)(uint16_t x, uint16_t y, xpm_image_t pixmap) {
    return vg_draw_img_bytes(x, y, pixmap.width, pixmap.height, pixmap.bytes);
}

int(vg_draw_sprite)(uint16_t x, uint16_t y, xpm_image_t pixmap) {
    return vg_draw_sprite_bytes(x, y, pixmap.width, pixmap.height, pixmap.bytes);
}

int(vg_draw_sprite_bytes)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t* bytes) {
    if (bytes == NULL)
        return 1;

    // get the transparency color for the xpm 8 8 8 mode
    uint32_t transparent = xpm_transparency_color(XPM_8_8_8);

    for (uint16_t i = 0; i < height; i++) {
        if (y + i >= vbe_mode_info.YResolution) break; // Vertical clipping
        for (uint16_t j = 0; j < width; j++) {
            if (x + j >= vbe_mode_info.XResolution) break; // Horizontal clipping

            uint32_t color = 0;
            memcpy(&color, bytes + (i * width + j) * bytes_per_pixel, bytes_per_pixel);

            if (color != transparent) {
                if (vg_draw_pixel(x + j, y + i, color) != OK) return 1;
            }
        }
    }
    return 0;
}

int(vg_draw_sprite_flipped)(uint16_t x, uint16_t y, xpm_image_t pixmap) {
    return vg_draw_sprite_bytes_flipped(x, y, pixmap.width, pixmap.height,
                                pixmap.bytes);
}

int(vg_draw_sprite_bytes_flipped)(uint16_t x, uint16_t y, uint16_t width,
                          uint16_t height, uint8_t *bytes) {
    if (bytes == NULL)
        return 1;

    // get the transparency color for the xpm 8 8 8 mode
    uint32_t transparent = xpm_transparency_color(XPM_8_8_8);

    uint32_t color = 0;

    for (uint16_t i = 0; i < height; i++) {
        if (y + i >= vbe_mode_info.YResolution)
            break; // Vertical clipping
        for (uint16_t j = 0; j < width; j++) {
            if (x + j >= vbe_mode_info.XResolution)
                break; // Horizontal clipping

            color = 0;
            memcpy(&color, bytes + (i * width + (width - 1 - j)) * bytes_per_pixel,
                   bytes_per_pixel);

            if (color != transparent) {
                if (vg_draw_pixel(x + j, y + i, color) != OK)
                    return 1;
            }
        }
    }
    return 0;
}
