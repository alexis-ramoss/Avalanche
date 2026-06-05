#include <lcom/lcf.h>
#include "button_model.h"
#include "settings_ui.h"
#include "setting_model.h"
#include "text_button_model.h"
#include "prefs.h"

static setting settings[SETTINGS_BUTTON_COUNT];

static size_t btn_count = 0;

static text_button back_button;

static const char *fps_options[] = {
    "30",
    "60"
};

static const char *difficulty_options[] = {
    "EASY",
    "MEDIUM",
    "HARD"
};

static const char *sound_options[] = {
    "SMALL",
    "LARGE"
};

int add_setting(const char* title, const char** options, uint8_t count, uint8_t selected, position pos, uint16_t width, uint16_t height, ButtonAction action) {
    return init_setting(&settings[btn_count++], title, options, count, selected, pos, width, height, action);
}

int init_settings_ui() {
    btn_count = 0;
    int r = 0;
    r |= init_text_button(&back_button, "BACK", 0x2F4A6D, (position) {400, 420}, 32, ACTION_BACK);

    r |= add_setting("FRAMERATE", fps_options, 2, get_fps() == 30 ? 0 : 1, (position) {200, 250}, 300, 16, ACTION_FPS);
    r |= add_setting("DIFFICULTY", difficulty_options, 3, get_difficulty(),(position) {200, 300}, 300, 16, ACTION_DIFFICULTY);
    r |= add_setting("CURSOR", sound_options, 2, is_cursor_small() ? 0 : 1, (position) {200, 350}, 300, 16, ACTION_CURSOR);
    return r;
}

int on_setting_press(uint16_t x, uint16_t y, bool is_pressed) {
    int action = -1;

    for (size_t i = 0; i < btn_count; i++) {
        setting *ptr = &settings[i];
        bool colliding = is_setting_collision(ptr, x, y);

        if (is_pressed) {
            if (colliding) {
                press_setting(ptr);
            }
        } else if (release_setting(ptr) && colliding) {
                action = ptr->action;
        }
    }

    bool colliding = is_text_button_collision(&back_button, x, y);
    if (is_pressed) {
        if (colliding) {
            press_text_button(&back_button);
        }
    } else if (release_text_button(&back_button) && colliding) {
        action = back_button.action;
    }

    return action;
}

setting* get_setting_buttons() { return settings; }

size_t get_setting_count() { return btn_count; }

text_button* get_back_button() { return &back_button; }
