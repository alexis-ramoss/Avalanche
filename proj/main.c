#include <lcom/lcf.h>

#include "../lab5/graphics_card.h"
#include "include/main_menu.h"

int main(int argc, char *argv[]) {
    // sets the language of LCF messages (can be either EN-US or PT-PT)
    lcf_set_language("EN-US");

    // enables to log function invocations that are being "wrapped" by LCF
    // [comment this out if you don't want/need it]
    lcf_trace_calls("/home/lcom/labs/proj/trace.txt");

    // enables to save the output of printf function calls on a file
    // [comment this out if you don't want/need it]
    lcf_log_output("/home/lcom/labs/proj/output.txt");

    // handles control over to LCF
    // [LCF handles command line arguments and invokes the right function]
    if (lcf_start(argc, argv))
        return 1;

    // LCF clean up tasks
    // [must be the last statement before return]
    lcf_cleanup();

    return 0;
}

int(proj_main_loop)(int argc, char *argv[]) {
    if (access_vram_buffer(VBE_MODE_INDEXED) != OK) {
        printf("accessing vram buffer failed\n");
        return 1;
    }

    if (set_video_mode(VBE_MODE_INDEXED) != OK) {
        printf("setting to desired mode failed\n");
        return 1;
    }

    draw_bg();

    sleep(5);

    if (vg_exit() != OK) {
        printf("returning to text mode failed\n");
        return 1;
    }

    return 0;
}
