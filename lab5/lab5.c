#include <lcom/lcf.h>

#include <lcom/lab5.h>

#include <stdint.h>
#include <stdio.h>

#include "graphics_card.h"
#include "../lab3/kbd.h"

int main(int argc, char *argv[]) {
    // sets the language of LCF messages (can be either EN-US or PT-PT)
    lcf_set_language("EN-US");

    // enables to log function invocations that are being "wrapped" by LCF
    // [comment this out if you don't want/need it]
    lcf_trace_calls("/home/lcom/labs/lab5/trace.txt");

    // enables to save the output of printf function calls on a file
    // [comment this out if you don't want/need it]
    lcf_log_output("/home/lcom/labs/lab5/output.txt");

    // handles control over to LCF
    // [LCF handles command line arguments and invokes the right function]
    if (lcf_start(argc, argv))
        return 1;

    // LCF clean up tasks
    // [must be the last statement before return]
    lcf_cleanup();

    return 0;
}

int(video_test_init)(uint16_t mode, uint8_t delay) {
    if (set_video_mode(mode) != 0){
        printf("setting to desired mode failed\n");
        return 1;
    }

    sleep(delay);
    
    if (vg_exit() != 0){
        printf("returning to text mode failed\n");
        return 1;
    }

    return 0;
}

int(video_test_rectangle)(uint16_t mode, uint16_t x, uint16_t y, uint16_t width,
                          uint16_t height, uint32_t color) {
    if (access_vram_buffer(mode) != OK){
        printf("accessing vram buffer failed\n");
        return 1;
    }

    if (set_video_mode(mode) != OK){
        printf("setting to desired mode failed\n");
        return 1;
    }

    for (int i = 0; i < height; i++){
        if (vg_draw_hline(x, y + i, width, color) != OK){
            printf("drawing line failed\n");
            return 1;
        }   
    }

    uint8_t bit_no;
    int ipc_status;
    message msg;
    int r;
    bool esc_pressed = false;

    if ((r = kbd_subscribe_int(&bit_no)) != 0) {
        printf("kbd_subscribe_int failed with: %d\n", r);
        return 1;
    }

    while (!esc_pressed) {
        /* Get a request message. */
        if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
            printf("driver_receive failed with: %d", r);
            continue;
        }
        if (is_ipc_notify(ipc_status)) { /* received notification */
            switch (_ENDPOINT_P(msg.m_source)) {
            case HARDWARE: /* hardware interrupt notification */
                if (msg.m_notify.interrupts &
                    BIT(bit_no)) { /* subscribed interrupt */
                    /* process it */
                    kbc_ih();

                    if (get_scancode_ready() &&
                        get_scancode() == KBC_ESC_CODE) {
                        esc_pressed = true;
                        break;
                    }
                }
                break;
            default:
                break; /* no other notifications expected: do nothing */
            }
        } else { /* received a standard message, not a notification */
                 /* no standard messages expected: do nothing */
        }
    }

    if ((r = kbd_unsubscribe_int()) != 0) {
        printf("kbd_unsubscribe_int failed with: %d\n", r);
        return 1;
    }

    if (vg_exit() != OK) {
        printf("returning to text mode failed\n");
        return 1;
    }

    return 0;
}

int(video_test_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y) {
    if (access_vram_buffer(VBE_MODE_INDEXED) != OK) {
        printf("accessing vram buffer failed\n");
        return 1;
    }

    if (set_video_mode(VBE_MODE_INDEXED) != OK) {
        printf("setting to desired mode failed\n");
        return 1;
    }

    xpm_image_t pixmap;

    xpm_load(xpm, XPM_INDEXED, &pixmap);

    for(int i = 0; i < pixmap.height; i++){
        for(int j = 0; j < pixmap.width; j++){
            uint32_t color = pixmap.bytes[i*pixmap.width + j];
            if (vg_draw_pixel(x + j, y + i, color) != OK) {
                printf("drawing pixel failed\n");
                return 1;
            }
        }
    }

    uint8_t bit_no;
    int ipc_status;
    message msg;
    int r;
    bool esc_pressed = false;

    if ((r = kbd_subscribe_int(&bit_no)) != 0) {
        printf("kbd_subscribe_int failed with: %d\n", r);
        return 1;
    }

    while (!esc_pressed) {
        /* Get a request message. */
        if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
            printf("driver_receive failed with: %d", r);
            continue;
        }
        if (is_ipc_notify(ipc_status)) { /* received notification */
            switch (_ENDPOINT_P(msg.m_source)) {
            case HARDWARE: /* hardware interrupt notification */
                if (msg.m_notify.interrupts &
                    BIT(bit_no)) { /* subscribed interrupt */
                    /* process it */
                    kbc_ih();

                    if (get_scancode_ready() &&
                        get_scancode() == KBC_ESC_CODE) {
                        esc_pressed = true;
                        break;
                    }
                }
                break;
            default:
                break; /* no other notifications expected: do nothing */
            }
        } else { /* received a standard message, not a notification */
                 /* no standard messages expected: do nothing */
        }
    }

    if ((r = kbd_unsubscribe_int()) != 0) {
        printf("kbd_unsubscribe_int failed with: %d\n", r);
        return 1;
    }

    if (vg_exit() != OK) {
        printf("returning to text mode failed\n");
        return 1;
    }

    return 0;
}
