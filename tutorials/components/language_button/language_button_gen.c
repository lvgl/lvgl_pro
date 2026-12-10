/**
 * @file language_button_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "language_button_gen.h"
#include "../../tutorial.h"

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
} language_button_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static void language_button_destroy_instance(language_button_t * inst);
static void language_button_delete_cb(lv_event_t * e);
static void language_button_lv_button_0_checked_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void language_button_set_subject_cb(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * language_button_create(lv_obj_t * parent, int32_t index, const char * code, const char * text)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    language_button_t * inst = lv_malloc(sizeof(language_button_t));
    lv_memzero(inst, sizeof(language_button_t));
    inst->index_snapshot = index;

    #if TUTORIAL_CHECK_COMPILE_TARGET(TUTORIAL_TARGET_ALL)
    if (tutorial_check_target(TUTORIAL_TARGET_ALL)) {
        lv_obj_t * lv_button_0 = lv_button_create(parent);
        lv_obj_set_name_static(lv_button_0, "language_button_#");
        lv_obj_set_flex_grow(lv_button_0, 1);
        lv_subject_add_observer_obj(subject_language, language_button_lv_button_0_checked_binding_cb, lv_button_0, inst);

        lv_obj_add_style(lv_button_0, &style_button, 0);
        lv_obj_add_style(lv_button_0, &style_outline, 0);
        lv_obj_add_style(lv_button_0, &style_outline_checked, LV_STATE_CHECKED);
        lv_obj_add_event_cb(lv_button_0, language_button_set_subject_cb, LV_EVENT_CLICKED, inst);
        lv_obj_add_event_cb(lv_button_0, on_language_clicked, LV_EVENT_CLICKED, (void *)code);
        lv_obj_t * lv_label_0 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_0, text);
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);

        the_root = lv_button_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, language_button_delete_cb, LV_EVENT_DELETE, inst);
    else language_button_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void language_button_destroy_instance(language_button_t * inst)
{
    lv_free(inst);
}

static void language_button_delete_cb(lv_event_t * e)
{
    language_button_destroy_instance(lv_event_get_user_data(e));
}

static void language_button_lv_button_0_checked_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    language_button_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_checked(obj, lv_subject_get_int(subject_language) == inst->index_snapshot);
}

static void language_button_set_subject_cb(lv_event_t * e)
{
    language_button_t * inst = lv_event_get_user_data(e);
    lv_subject_set_int(subject_language, inst->index_snapshot);
}

