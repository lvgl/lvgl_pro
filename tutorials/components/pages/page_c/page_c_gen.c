/**
 * @file page_c_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "page_c_gen.h"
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

/* Private event code for a condition trigger. One per XML element, never per
 * instance, so it cannot run away. */
static lv_event_code_t page_c_event_cb_trigger_code;
static void page_c_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * page_c_create(lv_obj_t * parent, int32_t index)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if TUTORIAL_CHECK_COMPILE_TARGET(TUTORIAL_TARGET_ALL)
    if (tutorial_check_target(TUTORIAL_TARGET_ALL)) {
        lv_obj_t * page_0 = page_create(parent, index, "C integration", "XML calls your C functions with event_cb, and C talks back by writing subjects. A custom widget is XML for the API and C for the behavior.");
        lv_obj_set_name_static(page_0, "page_c_#");

        lv_obj_t * card_0 = card_create(page_0, "Callbacks on click and on create");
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
        lv_obj_t * btn_call_c = lv_button_create(lv_obj_0);
        lv_obj_set_name(btn_call_c, "btn_call_c");
        lv_obj_add_style(btn_call_c, &style_button, 0);
        lv_obj_add_style(btn_call_c, &style_button_pressed, LV_STATE_PRESSED);
        lv_obj_add_event_cb(btn_call_c, on_call_c_clicked, LV_EVENT_CLICKED, NULL);
        lv_obj_t * lv_label_0 = lv_label_create(btn_call_c);
        lv_label_set_text(lv_label_0, "Call C");

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_obj_set_flex_grow(lv_label_1, 1);
        lv_subject_add_observer_obj(subject_c_message, page_c_lv_label_1_text_binding_cb, lv_label_1, NULL);
        lv_obj_add_style(lv_label_1, &style_body, 0);
        if(page_c_event_cb_trigger_code == 0) page_c_event_cb_trigger_code = lv_event_register_id();
        lv_obj_add_event_cb(lv_label_1, on_message_created, page_c_event_cb_trigger_code, NULL);
        if(true) lv_obj_send_event(lv_label_1, page_c_event_cb_trigger_code, NULL);

        lv_obj_t * card_1 = card_create(page_0, "Custom widget: a sparkline of subject_volume");
        lv_obj_t * sparkline_0 = sparkline_create(card_1);
        sparkline_bind_value(sparkline_0, subject_volume);
        sparkline_set_period(sparkline_0, 100);
        lv_obj_set_height(sparkline_0, 90);

        lv_obj_t * lv_slider_0 = lv_slider_create(card_1);
        lv_obj_set_width(lv_slider_0, lv_pct(100));
        lv_slider_bind_value(lv_slider_0, subject_volume);
        lv_obj_set_style_margin_top(lv_slider_0, 8, 0);
        lv_obj_add_style(lv_slider_0, &style_accent, LV_PART_INDICATOR);
        lv_obj_add_style(lv_slider_0, &style_accent, LV_PART_KNOB);

        the_root = page_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void page_c_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_c_message));
}

