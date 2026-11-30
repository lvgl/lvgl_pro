/**
 * @file page_hello_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "page_hello_gen.h"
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

lv_obj_t * page_hello_create(lv_obj_t * parent, int32_t index)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_code;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_code);

        lv_style_set_bg_color(&style_code, COLOR_SIDEBAR);
        lv_style_set_bg_opa(&style_code, (255 * 100 / 100));
        lv_style_set_radius(&style_code, RADIUS_MD);
        lv_style_set_pad_all(&style_code, 12);
        lv_style_set_text_font(&style_code, font_code);
        lv_style_set_text_color(&style_code, lv_color_hex(0xC7D2FE));
        lv_style_set_text_line_space(&style_code, 4);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if TUTORIAL_CHECK_COMPILE_TARGET(TUTORIAL_TARGET_ALL)
    if (tutorial_check_target(TUTORIAL_TARGET_ALL)) {
        lv_obj_t * page_0 = page_create(parent, index, "Hello world", "The UI is written in standard XML. If you know HTML, you already know the basics.");
        lv_obj_set_name_static(page_0, "page_hello_#");

        lv_obj_t * card_0 = card_create(page_0, "The XML and what it creates");
        lv_obj_t * lv_obj_0 = lv_obj_create(card_0);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_bg_opa(lv_obj_0, 0, 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_column(lv_obj_0, SPACE_MD, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_overflow_visible(lv_obj_0, true);
        lv_obj_set_ext_draw_size(lv_obj_0, 8);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_obj_set_flex_grow(lv_label_0, 1);
        lv_label_set_text(lv_label_0, "<lv_button>\n  <lv_label text=\"Hello!\"/>\n</lv_button>");
        lv_obj_add_style(lv_label_0, &style_code, 0);

        lv_obj_t * btn_hello = lv_button_create(lv_obj_0);
        lv_obj_set_name(btn_hello, "btn_hello");
        lv_obj_add_style(btn_hello, &style_button, 0);
        lv_obj_add_style(btn_hello, &style_button_pressed, LV_STATE_PRESSED);
        lv_obj_t * lv_label_1 = lv_label_create(btn_hello);
        lv_label_set_text(lv_label_1, "Hello!");

        lv_obj_t * card_1 = card_create(page_0, "Why XML");
        lv_obj_t * lv_label_2 = lv_label_create(card_1);
        lv_obj_set_width(lv_label_2, lv_pct(100));
        lv_label_set_long_mode(lv_label_2, LV_LABEL_LONG_MODE_WRAP);
        lv_label_set_text(lv_label_2, "Tags, attributes and nesting, just like in HTML.");
        lv_obj_add_style(lv_label_2, &style_body, 0);

        lv_obj_t * lv_label_3 = lv_label_create(card_1);
        lv_obj_set_width(lv_label_3, lv_pct(100));
        lv_label_set_long_mode(lv_label_3, LV_LABEL_LONG_MODE_WRAP);
        lv_label_set_text(lv_label_3, "Easy to read, easy to learn, and easy for AI to write.");
        lv_obj_add_style(lv_label_3, &style_body, 0);

        lv_obj_t * lv_label_4 = lv_label_create(card_1);
        lv_obj_set_width(lv_label_4, lv_pct(100));
        lv_label_set_long_mode(lv_label_4, LV_LABEL_LONG_MODE_WRAP);
        lv_label_set_text(lv_label_4, "Exported to plain C, or loaded by LVGL at runtime.");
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

