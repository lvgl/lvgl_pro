/**
 * @file page_binding_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "page_binding_gen.h"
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

static void page_binding_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void page_binding_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void page_binding_set_subject_cb(lv_event_t * e);
static void page_binding_set_subject_cb_2(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * page_binding_create(lv_obj_t * parent, int32_t index)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if TUTORIAL_CHECK_COMPILE_TARGET(TUTORIAL_TARGET_ALL)
    if (tutorial_check_target(TUTORIAL_TARGET_ALL)) {
        lv_obj_t * page_0 = page_create(parent, index, "Data binding", "One subject, four widgets. Change any of them and the others follow.");
        lv_obj_set_name_static(page_0, "page_binding_#");

        lv_obj_t * lv_obj_0 = lv_obj_create(page_0);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW_WRAP);
        lv_obj_set_style_bg_opa(lv_obj_0, 0, 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_row(lv_obj_0, SPACE_MD, 0);
        lv_obj_set_style_pad_column(lv_obj_0, SPACE_MD, 0);
        lv_obj_t * card_0 = card_create(lv_obj_0, "Arc");
        lv_obj_set_width(card_0, LV_SIZE_CONTENT);
        lv_obj_t * lv_arc_0 = lv_arc_create(card_0);
        lv_obj_set_width(lv_arc_0, 140);
        lv_obj_set_height(lv_arc_0, 140);
        lv_arc_bind_value(lv_arc_0, subject_volume);
        lv_obj_add_style(lv_arc_0, &style_accent, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_0, &style_accent, LV_PART_KNOB);
        lv_obj_t * lv_label_0 = lv_label_create(lv_arc_0);
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);
        lv_subject_add_observer_obj(subject_volume, page_binding_lv_label_0_text_binding_cb, lv_label_0, NULL);
        lv_obj_add_style(lv_label_0, &style_title, 0);

        lv_obj_t * card_1 = card_create(lv_obj_0, "Slider and buttons");
        lv_obj_set_width(card_1, 200);
        lv_obj_set_flex_grow(card_1, 1);
        lv_obj_t * lv_label_1 = lv_label_create(card_1);
        lv_subject_add_observer_obj(subject_volume, page_binding_lv_label_1_text_binding_cb, lv_label_1, NULL);
        lv_obj_add_style(lv_label_1, &style_big, 0);

        lv_obj_t * lv_slider_0 = lv_slider_create(card_1);
        lv_obj_set_width(lv_slider_0, lv_pct(100));
        lv_slider_bind_value(lv_slider_0, subject_volume);
        lv_obj_set_style_margin_ver(lv_slider_0, 8, 0);
        lv_obj_add_style(lv_slider_0, &style_accent, LV_PART_INDICATOR);
        lv_obj_add_style(lv_slider_0, &style_accent, LV_PART_KNOB);

        lv_obj_t * lv_obj_1 = lv_obj_create(card_1);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_bg_opa(lv_obj_1, 0, 0);
        lv_obj_set_style_border_width(lv_obj_1, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_1, 0, 0);
        lv_obj_set_style_pad_column(lv_obj_1, SPACE_SM, 0);
        lv_obj_set_overflow_visible(lv_obj_1, true);
        lv_obj_set_ext_draw_size(lv_obj_1, 8);
        lv_obj_t * btn_minus = lv_button_create(lv_obj_1);
        lv_obj_set_name(btn_minus, "btn_minus");
        lv_obj_set_flex_grow(btn_minus, 1);
        lv_obj_add_style(btn_minus, &style_button, 0);
        lv_obj_add_style(btn_minus, &style_button_pressed, LV_STATE_PRESSED);
        lv_obj_add_event_cb(btn_minus, page_binding_set_subject_cb, LV_EVENT_CLICKED, NULL);
        lv_obj_t * lv_label_2 = lv_label_create(btn_minus);
        lv_label_set_text(lv_label_2, "- 10");
        lv_obj_set_align(lv_label_2, LV_ALIGN_CENTER);

        lv_obj_t * btn_plus = lv_button_create(lv_obj_1);
        lv_obj_set_name(btn_plus, "btn_plus");
        lv_obj_set_flex_grow(btn_plus, 1);
        lv_obj_add_style(btn_plus, &style_button, 0);
        lv_obj_add_style(btn_plus, &style_button_pressed, LV_STATE_PRESSED);
        lv_obj_add_event_cb(btn_plus, page_binding_set_subject_cb_2, LV_EVENT_CLICKED, NULL);
        lv_obj_t * lv_label_3 = lv_label_create(btn_plus);
        lv_label_set_text(lv_label_3, "+ 10");
        lv_obj_set_align(lv_label_3, LV_ALIGN_CENTER);

        the_root = page_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void page_binding_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%d%s", (int)(lv_subject_get_int(subject_volume)), "%");
    lv_label_set_text(obj, eval_buf_1);
}

static void page_binding_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%d%s", (int)(lv_subject_get_int(subject_volume)), "%");
    lv_label_set_text(obj, eval_buf_1);
}

static void page_binding_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_volume, lv_subject_get_int(subject_volume) - 10);
}

static void page_binding_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_volume, lv_subject_get_int(subject_volume) + 10);
}

