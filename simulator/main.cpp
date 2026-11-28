#include <cstdlib>
#include <SDL2/SDL.h>
#include <emscripten.h>

#include "lvgl/lvgl.h"
#include "lv_drivers/display/monitor.h"
#include "lv_drivers/indev/mouse.h"

#include "UI/ui_manager.h"

static lv_disp_draw_buf_t draw_buf;
static lv_color_t *draw_pixels = nullptr;

static void browser_loop(void *) {
    lv_timer_handler();

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
#if USE_MOUSE
        mouse_handler(&event);
#endif
    }
}

int main() {
    lv_init();

    monitor_hor_res = 480;
    monitor_ver_res = 320;
    monitor_init();

    draw_pixels = static_cast<lv_color_t *>(
        std::malloc(sizeof(lv_color_t) * monitor_hor_res * monitor_ver_res)
    );
    if (!draw_pixels) return 1;

    lv_disp_draw_buf_init(
        &draw_buf,
        draw_pixels,
        nullptr,
        monitor_hor_res * monitor_ver_res
    );

    static lv_disp_drv_t display_driver;
    lv_disp_drv_init(&display_driver);
    display_driver.hor_res = monitor_hor_res;
    display_driver.ver_res = monitor_ver_res;
    display_driver.draw_buf = &draw_buf;
    display_driver.flush_cb = monitor_flush;
    lv_disp_drv_register(&display_driver);

    mouse_init();
    static lv_indev_drv_t pointer_driver;
    lv_indev_drv_init(&pointer_driver);
    pointer_driver.type = LV_INDEV_TYPE_POINTER;
    pointer_driver.read_cb = mouse_read;
    lv_indev_drv_register(&pointer_driver);

    setup_ui();

    emscripten_set_main_loop_arg(browser_loop, nullptr, -1, true);
    return 0;
}
