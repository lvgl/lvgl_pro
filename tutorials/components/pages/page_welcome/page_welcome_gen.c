/**
 * @file page_welcome_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "page_welcome_gen.h"
#include "../../../tutorial.h"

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

lv_obj_t * page_welcome_create(lv_obj_t * parent, int32_t index)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if TUTORIAL_CHECK_COMPILE_TARGET(TUTORIAL_TARGET_ALL)
    if (tutorial_check_target(TUTORIAL_TARGET_ALL)) {
        lv_obj_t * page_0 = page_create(parent, index, "Welcome", "An eight page tour of LVGL Pro XML. Use the sidebar, or the up and down buttons of the device.");
        lv_obj_set_name_static(page_0, "page_welcome_#");

        lv_obj_t * lv_obj_0 = lv_obj_create(page_0);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_style_bg_color(lv_obj_0, COLOR_ALERT_SOFT, 0);
        lv_obj_set_style_bg_opa(lv_obj_0, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_0, 1, 0);
        lv_obj_set_style_border_color(lv_obj_0, COLOR_ALERT, 0);
        lv_obj_set_style_radius(lv_obj_0, RADIUS_MD, 0);
        lv_obj_set_style_pad_all(lv_obj_0, SPACE_MD, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_obj_set_width(lv_label_0, lv_pct(100));
        lv_label_set_long_mode(lv_label_0, LV_LABEL_LONG_MODE_WRAP);
        lv_label_set_text(lv_label_0, "Press Ctrl+B first to recompile the project. Without it, the custom C code of this tour does not run in the preview.");
        lv_obj_set_style_text_color(lv_label_0, COLOR_ALERT, 0);
        lv_obj_add_style(lv_label_0, &style_body, 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(page_0);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW_WRAP);
        lv_obj_set_style_bg_opa(lv_obj_1, 0, 0);
        lv_obj_set_style_border_width(lv_obj_1, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_1, 0, 0);
        lv_obj_set_style_pad_row(lv_obj_1, SPACE_MD, 0);
        lv_obj_set_style_flex_main_place(lv_obj_1, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_t * card_0 = card_create(lv_obj_1, "Components");
        lv_obj_set_width(card_0, lv_pct(47));
        lv_obj_t * lv_label_1 = lv_label_create(card_0);
        lv_obj_set_width(lv_label_1, lv_pct(100));
        lv_label_set_long_mode(lv_label_1, LV_LABEL_LONG_MODE_WRAP);
        lv_label_set_text(lv_label_1, "Build the UI from reusable components, like the cards on this page.");
        lv_obj_add_style(lv_label_1, &style_body, 0);

        lv_obj_t * card_1 = card_create(lv_obj_1, "Many features");
        lv_obj_set_width(card_1, lv_pct(47));
        lv_obj_t * lv_label_2 = lv_label_create(card_1);
        lv_obj_set_width(lv_label_2, lv_pct(100));
        lv_label_set_long_mode(lv_label_2, LV_LABEL_LONG_MODE_WRAP);
        lv_label_set_text(lv_label_2, "Data binding, styles, animations, translations and multiple targets.");
        lv_obj_add_style(lv_label_2, &style_body, 0);

        lv_obj_t * card_2 = card_create(lv_obj_1, "C code");
        lv_obj_set_width(card_2, lv_pct(47));
        lv_obj_t * lv_label_3 = lv_label_create(card_2);
        lv_obj_set_width(lv_label_3, lv_pct(100));
        lv_label_set_long_mode(lv_label_3, LV_LABEL_LONG_MODE_WRAP);
        lv_label_set_text(lv_label_3, "Export readable C code that compiles for any MCU or MPU.");
        lv_obj_add_style(lv_label_3, &style_body, 0);

        lv_obj_t * card_3 = card_create(lv_obj_1, "XML at runtime");
        lv_obj_set_width(card_3, lv_pct(47));
        lv_obj_t * lv_label_4 = lv_label_create(card_3);
        lv_obj_set_width(lv_label_4, lv_pct(100));
        lv_label_set_long_mode(lv_label_4, LV_LABEL_LONG_MODE_WRAP);
        lv_label_set_text(lv_label_4, "Load the XML on the device and update the UI without a firmware update.");
        lv_obj_add_style(lv_label_4, &style_body, 0);

        the_root = page_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

