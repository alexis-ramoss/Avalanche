#ifndef _GRAPHICS_CARD_H_
#define _GRAPHICS_CARD_H_

#include <lcom/lcf.h>

#define AH_VBE 0x4F
#define AH_BIOS 0x00

#define AL_SET_VBE_MODE 0x02
#define AL_GET_VBE_MODE 0x01
#define AL_GET_VBE_CONTROLLER 0x00
#define AL_SET_TEXT_MODE 0x03

#define AL_SET_DISPLAY_START 0x07
#define BH_SET_DISPLAY_START_SUBFUNCTION 0x00
#define BL_SET_DISPLAY_START_RESERVED 0x00
#define CX_SET_DISPLAY_START_HORIZONTAL_OFFSET_ZERO 0x00

#define VIDEO_CARD_SERV 0x10

#define VBE_MODE_INDEXED 0x105
#define VBE_MODE_8_8_8 0x115

int(set_video_mode)(uint16_t mode);

int(access_vram_buffer)(uint16_t mode);

int(vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color);

int(vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color);

int(vg_flip_page)();

int(vg_draw_img)(uint16_t x, uint16_t y, xpm_image_t pixmap);

int(vg_draw_img_bytes)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t* bytes);

int(vg_draw_sprite)(uint16_t x, uint16_t y, xpm_image_t pixmap);

int(vg_draw_sprite_bytes)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t* bytes);

int(vg_draw_sprite_flipped)(uint16_t x, uint16_t y, xpm_image_t pixmap);

int(vg_draw_sprite_bytes_flipped)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t* bytes);

#endif /* _GRAPHICS_CARD_H_ */
