/**
 * @file nav_item_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "nav_item_gen.h"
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
} nav_item_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static void nav_item_destroy_instance(nav_item_t * inst);
static void nav_item_delete_cb(lv_event_t * e);
static void nav_item_lv_button_0_checked_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void nav_item_set_subject_cb(lv_event_t * e);
static void nav_item_lv_image_0_style_image_recolor_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void nav_item_lv_button_0_checked_binding_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void nav_item_set_subject_cb_2(lv_event_t * e);
static void nav_item_lv_image_0_style_image_recolor_binding_cb_2(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * nav_item_create(lv_obj_t * parent, int32_t index, const void * icon, const char * text)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_nav_item;
    static lv_style_t style_nav_item_pressed;
    static lv_style_t style_nav_item_checked;

    static bool style_inited = false;

    if (!style_inited) {
        static const lv_style_prop_t style_nav_item_trans_props[] = {LV_STYLE_BG_OPA, LV_STYLE_BG_COLOR, 0};
        static lv_style_transition_dsc_t style_nav_item_trans_dsc;


        /*Init all styles*/
        lv_style_init(&style_nav_item);
        lv_style_init(&style_nav_item_pressed);
        lv_style_init(&style_nav_item_checked);

        lv_style_set_bg_opa(&style_nav_item, 0);
        lv_style_set_radius(&style_nav_item, RADIUS_MD);
        lv_style_set_shadow_width(&style_nav_item, 0);
        lv_style_set_pad_all(&style_nav_item, 10);
        lv_style_set_pad_column(&style_nav_item, 12);
        lv_style_set_text_font(&style_nav_item, font_body);
        lv_style_set_text_color(&style_nav_item, COLOR_SIDEBAR_TEXT);
        lv_style_transition_dsc_init(&style_nav_item_trans_dsc, style_nav_item_trans_props, lv_anim_path_linear, 150, 0, NULL);
        lv_style_set_transition(&style_nav_item, &style_nav_item_trans_dsc);
        lv_style_set_bg_color(&style_nav_item_pressed, lv_color_hex(0xffffff));
        lv_style_set_bg_opa(&style_nav_item_pressed, (255 * 10 / 100));
        lv_style_set_bg_color(&style_nav_item_checked, COLOR_ACCENT);
        lv_style_set_bg_grad_color(&style_nav_item_checked, lv_color_hex(0x8B5CF6));
        lv_style_set_bg_grad_dir(&style_nav_item_checked, LV_GRAD_DIR_HOR);
        lv_style_set_bg_opa(&style_nav_item_checked, (255 * 100 / 100));
        lv_style_set_text_color(&style_nav_item_checked, lv_color_hex(0xffffff));

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    nav_item_t * inst = lv_malloc(sizeof(nav_item_t));
    lv_memzero(inst, sizeof(nav_item_t));
    inst->index_snapshot = index;

    #if TUTORIAL_CHECK_COMPILE_TARGET(TUTORIAL_TARGET_SQUARE)
    if (the_root == NULL && tutorial_check_target(TUTORIAL_TARGET_SQUARE)) {
        lv_obj_t * lv_button_0 = lv_button_create(parent);
        lv_obj_set_name_static(lv_button_0, "nav_item_#");
        lv_obj_set_width(lv_button_0, lv_pct(100));
        lv_obj_set_height(lv_button_0, 44);
        lv_subject_add_observer_obj(subject_page, nav_item_lv_button_0_checked_binding_cb, lv_button_0, inst);

        lv_obj_add_style(lv_button_0, &style_nav_item, 0);
        lv_obj_add_style(lv_button_0, &style_nav_item_pressed, LV_STATE_PRESSED);
        lv_obj_add_style(lv_button_0, &style_nav_item_checked, LV_STATE_CHECKED);
        lv_obj_add_event_cb(lv_button_0, nav_item_set_subject_cb, LV_EVENT_CLICKED, inst);
        lv_obj_t * lv_image_0 = lv_image_create(lv_button_0);
        lv_image_set_src(lv_image_0, icon);
        lv_obj_set_style_image_recolor_opa(lv_image_0, (255 * 100 / 100), 0);
        lv_obj_set_align(lv_image_0, LV_ALIGN_CENTER);
        lv_subject_add_observer_obj(subject_page, nav_item_lv_image_0_style_image_recolor_binding_cb, lv_image_0, inst);

        the_root = lv_button_0;
    }
    #endif
    #if TUTORIAL_CHECK_COMPILE_TARGET(TUTORIAL_TARGET_ALL)
    if (the_root == NULL && tutorial_check_target(TUTORIAL_TARGET_ALL)) {
        lv_obj_t * lv_button_0 = lv_button_create(parent);
        lv_obj_set_name_static(lv_button_0, "nav_item_#");
        lv_obj_set_width(lv_button_0, lv_pct(100));
        lv_obj_set_height(lv_button_0, 44);
        lv_obj_set_flex_flow(lv_button_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_button_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_subject_add_observer_obj(subject_page, nav_item_lv_button_0_checked_binding_cb_2, lv_button_0, inst);

        lv_obj_add_style(lv_button_0, &style_nav_item, 0);
        lv_obj_add_style(lv_button_0, &style_nav_item_pressed, LV_STATE_PRESSED);
        lv_obj_add_style(lv_button_0, &style_nav_item_checked, LV_STATE_CHECKED);
        lv_obj_add_event_cb(lv_button_0, nav_item_set_subject_cb_2, LV_EVENT_CLICKED, inst);
        lv_obj_t * lv_image_0 = lv_image_create(lv_button_0);
        lv_image_set_src(lv_image_0, icon);
        lv_obj_set_style_image_recolor_opa(lv_image_0, (255 * 100 / 100), 0);
        lv_subject_add_observer_obj(subject_page, nav_item_lv_image_0_style_image_recolor_binding_cb_2, lv_image_0, inst);

        lv_obj_t * lv_label_0 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_0, text);

        the_root = lv_button_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, nav_item_delete_cb, LV_EVENT_DELETE, inst);
    else nav_item_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void nav_item_destroy_instance(nav_item_t * inst)
{
    lv_free(inst);
}

static void nav_item_delete_cb(lv_event_t * e)
{
    nav_item_destroy_instance(lv_event_get_user_data(e));
}

static void nav_item_lv_button_0_checked_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    nav_item_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_checked(obj, lv_subject_get_int(subject_page) == inst->index_snapshot);
}

static void nav_item_set_subject_cb(lv_event_t * e)
{
    nav_item_t * inst = lv_event_get_user_data(e);
    lv_subject_set_int(subject_page, inst->index_snapshot);
}

static void nav_item_lv_image_0_style_image_recolor_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    nav_item_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_image_recolor(obj, lv_subject_get_int(subject_page) == inst->index_snapshot ? lv_color_hex(0xffffff) : COLOR_SIDEBAR_TEXT, 0);
}

static void nav_item_lv_button_0_checked_binding_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    nav_item_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_checked(obj, lv_subject_get_int(subject_page) == inst->index_snapshot);
}

static void nav_item_set_subject_cb_2(lv_event_t * e)
{
    nav_item_t * inst = lv_event_get_user_data(e);
    lv_subject_set_int(subject_page, inst->index_snapshot);
}

static void nav_item_lv_image_0_style_image_recolor_binding_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    nav_item_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_image_recolor(obj, lv_subject_get_int(subject_page) == inst->index_snapshot ? lv_color_hex(0xffffff) : COLOR_SIDEBAR_TEXT, 0);
}

