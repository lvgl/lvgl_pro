/**
 * @file content_area_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "content_area_gen.h"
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

lv_obj_t * content_area_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if TUTORIAL_CHECK_COMPILE_TARGET(TUTORIAL_TARGET_ALL)
    if (tutorial_check_target(TUTORIAL_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "content_area_#");
        lv_obj_set_flex_grow(lv_obj_0, 1);
        lv_obj_set_scrollbar_mode(lv_obj_0, LV_SCROLLBAR_MODE_ACTIVE);
        lv_obj_set_height(lv_obj_0, lv_pct(100));
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_style_bg_color(lv_obj_0, COLOR_BG, 0);
        lv_obj_set_style_radius(lv_obj_0, 0, 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_0, PAGE_PAD, 0);

        page_welcome_create(lv_obj_0, 0);

        page_hello_create(lv_obj_0, 1);

        page_binding_create(lv_obj_0, 2);

        page_styles_create(lv_obj_0, 3);

        page_layouts_create(lv_obj_0, 4);

        page_animations_create(lv_obj_0, 5);

        page_language_create(lv_obj_0, 6);

        page_c_create(lv_obj_0, 7);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

