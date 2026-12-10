/**
 * @file page_animations_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "page_animations_gen.h"
#include "../../../tutorial.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* A plain <prop> a binding froze. The runtime inlines it, because it
     * re-parses the view per instance; the generator compiles once, so the value
     * is kept here and read back in the callback. A plain field, not a subject:
     * nothing ever notifies on it. */
    int32_t index_snapshot;

    /* One bit per `{…}` trigger, so only a false-to-true edge fires */
    uint8_t play_timeline_event_page_0_prev : 1;
} page_animations_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static void page_animations_destroy_instance(page_animations_t * inst);
static void page_animations_delete_cb(lv_event_t * e);
/* Private event code for a condition trigger. One per XML element, never per
 * instance, so it cannot run away. */
static lv_event_code_t page_animations_play_timeline_event_trigger_code;
static void page_animations_page_0_play_timeline_event_cond_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * page_animations_create(lv_obj_t * parent, int32_t index)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    page_animations_t * inst = lv_malloc(sizeof(page_animations_t));
    lv_memzero(inst, sizeof(page_animations_t));
    inst->index_snapshot = index;

    #if TUTORIAL_CHECK_COMPILE_TARGET(TUTORIAL_TARGET_ALL)
    if (tutorial_check_target(TUTORIAL_TARGET_ALL)) {
        lv_obj_t * page_0 = page_create(parent, index, "Animations", "A timeline animates several widgets. Events play it forward or backward.");
        lv_obj_set_name_static(page_0, "page_animations_#");

        if(page_animations_play_timeline_event_trigger_code == 0) page_animations_play_timeline_event_trigger_code = lv_event_register_id();
        lv_obj_t * card_0 = card_create(page_0, "Timeline");
        lv_obj_t * bars = wave_bars_create(card_0);
        lv_obj_set_name(bars, "bars");

        lv_obj_t * lv_obj_0 = lv_obj_create(page_0);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_bg_opa(lv_obj_0, 0, 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_column(lv_obj_0, SPACE_SM, 0);
        lv_obj_set_overflow_visible(lv_obj_0, true);
        lv_obj_set_ext_draw_size(lv_obj_0, 8);
        lv_obj_t * btn_play = lv_button_create(lv_obj_0);
        lv_obj_set_name(btn_play, "btn_play");
        lv_obj_set_flex_grow(btn_play, 1);
        lv_obj_add_style(btn_play, &style_button, 0);
        lv_obj_add_style(btn_play, &style_button_pressed, LV_STATE_PRESSED);
        lv_obj_t * lv_label_0 = lv_label_create(btn_play);
        lv_label_set_text(lv_label_0, "Play");
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);

        lv_obj_t * btn_reverse = lv_button_create(lv_obj_0);
        lv_obj_set_name(btn_reverse, "btn_reverse");
        lv_obj_set_flex_grow(btn_reverse, 1);
        lv_obj_add_style(btn_reverse, &style_button, 0);
        lv_obj_add_style(btn_reverse, &style_button_pressed, LV_STATE_PRESSED);
        lv_obj_t * lv_label_1 = lv_label_create(btn_reverse);
        lv_label_set_text(lv_label_1, "Reverse");
        lv_obj_set_align(lv_label_1, LV_ALIGN_CENTER);

        lv_obj_add_play_timeline_event(page_0, page_animations_play_timeline_event_trigger_code, wave_bars_get_timeline(bars, WAVE_BARS_TIMELINE_TIMELINE_WAVE), 0, false);
        lv_subject_add_observer_obj(subject_page, page_animations_page_0_play_timeline_event_cond_cb, page_0, inst);
        lv_obj_add_play_timeline_event(btn_play, LV_EVENT_CLICKED, wave_bars_get_timeline(bars, WAVE_BARS_TIMELINE_TIMELINE_WAVE), 0, false);
        lv_obj_add_play_timeline_event(btn_reverse, LV_EVENT_CLICKED, wave_bars_get_timeline(bars, WAVE_BARS_TIMELINE_TIMELINE_WAVE), 0, true);

        the_root = page_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, page_animations_delete_cb, LV_EVENT_DELETE, inst);
    else page_animations_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void page_animations_destroy_instance(page_animations_t * inst)
{
    lv_free(inst);
}

static void page_animations_delete_cb(lv_event_t * e)
{
    page_animations_destroy_instance(lv_event_get_user_data(e));
}

static void page_animations_page_0_play_timeline_event_cond_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    page_animations_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    bool now = (lv_subject_get_int(subject_page) == inst->index_snapshot);
    if(now && !inst->play_timeline_event_page_0_prev) lv_obj_send_event(obj, page_animations_play_timeline_event_trigger_code, NULL);
    inst->play_timeline_event_page_0_prev = now;
}

