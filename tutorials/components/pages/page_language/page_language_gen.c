/**
 * @file page_language_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "page_language_gen.h"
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

lv_obj_t * page_language_create(lv_obj_t * parent, int32_t index)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if TUTORIAL_CHECK_COMPILE_TARGET(TUTORIAL_TARGET_ALL)
    if (tutorial_check_target(TUTORIAL_TARGET_ALL)) {
        lv_obj_t * page_0 = page_create(parent, index, "Language", "Labels with a translation_tag follow the language picked in C with lv_translation_set_language().");
        lv_obj_set_name_static(page_0, "page_language_#");

        lv_obj_t * card_0 = card_create(page_0, "Language");
        lv_obj_t * lv_obj_0 = lv_obj_create(card_0);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_bg_opa(lv_obj_0, 0, 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_column(lv_obj_0, SPACE_SM, 0);
        lv_obj_set_overflow_visible(lv_obj_0, true);
        lv_obj_set_ext_draw_size(lv_obj_0, 8);
        lv_obj_t * lang_en = language_button_create(lv_obj_0, 0, "en", "English");
        lv_obj_set_name(lang_en, "lang_en");

        lv_obj_t * lang_de = language_button_create(lv_obj_0, 1, "de", "Deutsch");
        lv_obj_set_name(lang_de, "lang_de");

        lv_obj_t * lang_zh = language_button_create(lv_obj_0, 2, "zh", "中文");
        lv_obj_set_name(lang_zh, "lang_zh");

        lv_obj_t * lang_ar = language_button_create(lv_obj_0, 3, "ar", "العربية");
        lv_obj_set_name(lang_ar, "lang_ar");

        lv_obj_t * card_1 = card_create(page_0, "Translated labels");
        lv_obj_set_style_base_dir(card_1, LV_BASE_DIR_AUTO, 0);
        lv_obj_t * lv_label_0 = lv_label_create(card_1);
        lv_label_set_translation_tag(lv_label_0, "greeting");
        lv_obj_set_width(lv_label_0, lv_pct(100));
        lv_obj_add_style(lv_label_0, &style_title, 0);

        lv_obj_t * lv_label_1 = lv_label_create(card_1);
        lv_label_set_translation_tag(lv_label_1, "sentence");
        lv_obj_set_width(lv_label_1, lv_pct(100));
        lv_label_set_long_mode(lv_label_1, LV_LABEL_LONG_MODE_WRAP);
        lv_obj_add_style(lv_label_1, &style_body, 0);

        lv_obj_t * lv_label_2 = lv_label_create(card_1);
        lv_label_set_translation_tag(lv_label_2, "weather");
        lv_obj_set_width(lv_label_2, lv_pct(100));
        lv_obj_add_style(lv_label_2, &style_body, 0);

        lv_obj_t * lv_label_3 = lv_label_create(card_1);
        lv_label_set_translation_tag(lv_label_3, "only_in_english");
        lv_label_set_long_mode(lv_label_3, LV_LABEL_LONG_MODE_WRAP);
        lv_obj_add_style(lv_label_3, &style_muted, 0);

        the_root = page_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

