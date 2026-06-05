#include <lcom/lcf.h>

#include <stdlib.h>
#include "main_menu.h"
#include "graphics_card.h"
#include "button_model.h"
#include "button_view.h"
#include "main_menu_ui.h"
#include "assets/settings_bg.xpm"
#include "display_text.h"
#include "game.h"
#include "display_text.h"
#include "setting_model.h"
#include "settings_ui.h"
#include "setting_view.h"
#include "text_button_view.h"


static xpm_image_t bg_img;

int load_settings(){
    uint8_t *pixmap = xpm_load((xpm_map_t)settings_bg_xpm, XPM_8_8_8, &bg_img);

    if (pixmap == NULL) {
        return 1;
    }

    return 0;
}

void unload_settings() {
    if (bg_img.bytes) {
        free(bg_img.bytes);
        bg_img.bytes = NULL;
    }
}
    
int draw_settings_bg(){
    if (draw_main_menu_bg() != OK) {
        return 1;
    }

    if(vg_draw_img(H_RES / 2 - bg_img.width / 2, V_RES / 2 - bg_img.height / 2, bg_img) != OK) {
        return 1;
    }

    return 0;
}

int draw_settings_ui() {
    uint16_t margin = 30;

    if(draw_text_centered("SETTINGS", H_RES / 2, V_RES / 2 - bg_img.height / 2 + margin, LARGE_FONT_W, 0x0000ff00)) {
        return 1;
    }

    setting* settings = get_setting_buttons();
    size_t count = get_setting_count();

    for(size_t i = 0; i < count; i++) {
        setting* ptr = &settings[i];

        if(draw_setting(ptr) != OK) 
            return 1;
    }

    text_button* back_button = get_back_button();
    if(draw_text_button(back_button) != OK)
        return 1;


    return 0;
}
