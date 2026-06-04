#include <lcom/lcf.h>
#include "graphics_card.h"
#include "assets/ui/menu_btn_bg_hovered.xpm"
#include "assets/ui/menu_btn_bg_normal.xpm"
#include "assets/ui/menu_btn_bg_pressed.xpm"
#include "assets/ui/menu_btn_exit.xpm"
#include "assets/ui/menu_btn_start.xpm"
#include "assets/ui/menu_btn_settings.xpm"
#include "button_view.h"
#include "button_model.h"

static xpm_image_t img_bg_normal;
static xpm_image_t img_bg_pressed;
static xpm_image_t img_bg_hovered;

static xpm_image_t img_start;
static xpm_image_t img_exit;
static xpm_image_t img_settings;

static int load_xpm(xpm_map_t xpm, xpm_image_t *img) {
    xpm_load(xpm, XPM_8_8_8, img);
    return img->bytes == NULL ? 1 : 0;
}

static void unload_xpm(xpm_image_t *img) {
    if (img->bytes != NULL) {
        free(img->bytes);
        img->bytes = NULL;
    }
}

int load_buttons() {
    if (load_xpm((xpm_map_t)menu_btn_bg_normal_xpm, &img_bg_normal) != OK)
        return 1;

    if (load_xpm((xpm_map_t)menu_btn_bg_pressed_xpm, &img_bg_pressed) != OK)
        return 1;

    if (load_xpm((xpm_map_t)menu_btn_bg_hovered_xpm, &img_bg_hovered) != OK)
        return 1;

    if (load_xpm((xpm_map_t)menu_btn_start_xpm, &img_start) != OK)
        return 1;

    if (load_xpm((xpm_map_t)menu_btn_exit_xpm, &img_exit) != OK)
        return 1;

    if (load_xpm((xpm_map_t)menu_btn_settings_xpm, &img_settings) != OK)
        return 1;

    return 0;
}

void unload_buttons() {
    unload_xpm(&img_bg_normal);
    unload_xpm(&img_bg_pressed);
    unload_xpm(&img_bg_hovered);

    unload_xpm(&img_start);
    unload_xpm(&img_exit);
    unload_xpm(&img_settings);
}

int draw_button(button* button) {
    xpm_image_t bg;
    position pos = get_position(button);

    if(button->isPressed) {
        bg = img_bg_pressed;
    } else if (button->isHovered) {
        bg = img_bg_hovered;
    } else {
        bg = img_bg_normal;
    }
  

    if (vg_draw_sprite(pos.x - bg.width / 2 , pos.y - bg.height / 2, bg) != OK) {
        return 1;
    }

    xpm_image_t text;
  
    switch(get_button_action(button)) {
        case ACTION_START:
            text = img_start;
            break;
        case ACTION_SETTINGS:
            text = img_settings;
            break;
        case ACTION_EXIT:
            text = img_exit;
            break;
        default:
            return 1;
    }

    if (vg_draw_sprite(pos.x - text.width / 2 , pos.y - text.height / 2, text) != OK) {
        return 1;
    }

    return 0;
}
