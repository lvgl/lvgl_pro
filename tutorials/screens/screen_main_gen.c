/**
 * @file screen_main_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_main_gen.h"
#include "../tutorial.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_main_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`screen_main` is already initialized as a permanent screen. Returning with no change.");
        return screen_main;
    }


    lv_obj_t * the_root = NULL;

    #if TUTORIAL_CHECK_COMPILE_TARGET(TUTORIAL_TARGET_ALL)
    if (tutorial_check_target(TUTORIAL_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = screen_main;
        lv_obj_set_name_static(lv_obj_0, "screen_main_#");
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_bg_color(lv_obj_0, COLOR_BG, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);

        sidebar_create(lv_obj_0);

        content_area_create(lv_obj_0);

        the_root = lv_obj_0;
    }
    #endif

    if (the_root) screen_created = true;

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

