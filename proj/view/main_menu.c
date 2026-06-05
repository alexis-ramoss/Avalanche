#include <lcom/lcf.h>

#include <stdlib.h>
#include "main_menu.h"
#include "graphics_card.h"
#include "button_model.h"
#include "button_view.h"
#include "main_menu_ui.h"
#include "assets/snowy_mountains.xpm"
#include "assets/snowstorm_logo.xpm"
#include "display_text.h"

#define LOGO_X 400
#define LOGO_Y 120

static xpm_image_t logo_img;
static xpm_image_t img;

int load_main_menu(){
    uint8_t *pixmap = xpm_load((xpm_map_t)snowy_mountains_xpm, XPM_8_8_8, &img);

    if (pixmap == NULL) {
        return 1;
    }

    pixmap = xpm_load((xpm_map_t)snowstorm_logo_xpm, XPM_8_8_8, &logo_img);

    if (pixmap == NULL) {
        return 1;
    }

    return 0;
}

void unload_main_menu() {
    if (img.bytes) {
        free(img.bytes);
        img.bytes = NULL;
    }

    if (logo_img.bytes) {
        free(logo_img.bytes);
        logo_img.bytes = NULL;
    }
}
    
int draw_main_menu_bg(){
    if (vg_draw_img(0, 0, img) != OK) {
        return 1;
    }

    return 0;
}

int draw_main_menu_ui() {
    if(vg_draw_sprite(LOGO_X - logo_img.width / 2, LOGO_Y - logo_img.height / 2, logo_img) != OK) 
        return 1;

    button* buttons = get_main_menu_buttons();
    size_t count = get_main_menu_button_count();

    for(size_t i = 0; i < count; i++) {
        button* ptr = &buttons[i];

        if(draw_button(ptr) != OK) 
            return 1;
    }

    return 0;
}
