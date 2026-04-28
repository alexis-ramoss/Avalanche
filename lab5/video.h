#include <lcom/lcf.h>

#ifndef _LCOM_VIDEO_H_
#define _LCOM_VIDEO_H_

int video_set_vbe_mode(uint16_t mode);

int video_access_vram(uint16_t mode);

void *(vg_init)(uint16_t mode);

int (vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color);

int (vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color);

int (vg_draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color);

int vg_draw_xpm(xpm_map_t xmap, uint16_t x, uint16_t y);

#endif


