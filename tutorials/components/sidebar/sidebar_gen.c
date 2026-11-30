/**
 * @file sidebar_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "sidebar_gen.h"
#include "../../tutorial.h"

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

lv_obj_t * sidebar_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if TUTORIAL_CHECK_COMPILE_TARGET(TUTORIAL_TARGET_ALL)
    if (tutorial_check_target(TUTORIAL_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "sidebar_#");
        lv_obj_set_width(lv_obj_0, SIDEBAR_WIDTH);
        lv_obj_set_height(lv_obj_0, lv_pct(100));
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_bg_color(lv_obj_0, COLOR_SIDEBAR, 0);
        lv_obj_set_style_radius(lv_obj_0, 0, 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 12, 0);
        lv_obj_set_style_pad_row(lv_obj_0, 4, 0);

        lv_obj_t * lv_image_0 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_0, logo);
        lv_obj_set_style_pad_left(lv_image_0, 6, 0);
        lv_obj_set_style_pad_top(lv_image_0, 4, 0);
        lv_obj_set_style_pad_bottom(lv_image_0, 12, 0);

        lv_obj_t * nav_welcome = nav_item_create(lv_obj_0, 0, icon_home, "Welcome");
        lv_obj_set_name(nav_welcome, "nav_welcome");

        lv_obj_t * nav_hello = nav_item_create(lv_obj_0, 1, icon_code, "Hello world");
        lv_obj_set_name(nav_hello, "nav_hello");

        lv_obj_t * nav_binding = nav_item_create(lv_obj_0, 2, icon_volume, "Data binding");
        lv_obj_set_name(nav_binding, "nav_binding");

        lv_obj_t * nav_styles = nav_item_create(lv_obj_0, 3, icon_star, "Styles");
        lv_obj_set_name(nav_styles, "nav_styles");

        lv_obj_t * nav_layouts = nav_item_create(lv_obj_0, 4, icon_layout, "Layouts");
        lv_obj_set_name(nav_layouts, "nav_layouts");

        lv_obj_t * nav_animations = nav_item_create(lv_obj_0, 5, icon_play, "Animations");
        lv_obj_set_name(nav_animations, "nav_animations");

        lv_obj_t * nav_language = nav_item_create(lv_obj_0, 6, icon_globe, "Language");
        lv_obj_set_name(nav_language, "nav_language");

        lv_obj_t * nav_c = nav_item_create(lv_obj_0, 7, icon_settings, "C integration");
        lv_obj_set_name(nav_c, "nav_c");

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

