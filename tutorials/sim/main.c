/**
 * @file main.c
 *
 * PC simulator entry point for a UI exported from LVGL Pro: opens a window,
 * initializes the exported UI library and starts the LVGL loop.
 */

/* Built only by sim/CMakeLists.txt; lets a glob-based embedded build skip it. */
#ifdef LVGL_PRO_SIMULATOR_BUILD

#include "lvgl.h"
#include "hal.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif
#include UI_HEADER   /* exported UI library: header, UI_INIT and size come from
                        project.xml via sim/CMakeLists.txt */

#ifdef __EMSCRIPTEN__
/** One frame, called by the browser. LVGL's SDL backend already installed
 *  SDL_GetTicks as the tick source, so only the handler has to run. */
static void browser_frame(void)
{
    lv_timer_handler();
}
#endif

int main(void)
{
    lv_init();

    /* Hold the LVGL mutex while building the UI: a no-op without an OS, but
     * required to stay off the Windows driver's render thread. */
    lv_lock();

    hal_init(UI_WIDTH, UI_HEIGHT);
    UI_INIT("A:");      /* "A:" = file-system drive for file-based assets */

    /* screen_main is permanent, so pro_demo_init() has already created it. */
    lv_screen_load(screen_main);

    lv_unlock();

#ifdef __EMSCRIPTEN__
    /* In the browser the page owns the event loop, so blocking here would hang
     * the tab. Hand emscripten a callback instead: fps 0 means drive it from
     * requestAnimationFrame, and simulate_infinite_loop keeps main()'s frame
     * alive (it unwinds by throwing, so nothing after this line runs). */
    emscripten_set_main_loop(browser_frame, 0, true);
#else
    while(1) {
        uint32_t idle_ms = lv_timer_handler();
        if(idle_ms == LV_NO_TIMER_READY) idle_ms = LV_DEF_REFR_PERIOD;
        lv_sleep_ms(idle_ms);
    }
#endif

    return 0;
}

#endif /*LVGL_PRO_SIMULATOR_BUILD*/
