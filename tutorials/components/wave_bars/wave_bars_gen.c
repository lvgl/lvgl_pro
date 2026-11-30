/**
 * @file wave_bars_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "wave_bars_gen.h"
#include "../../tutorial.h"

/*********************
 *      DEFINES
 *********************/

#define BAR_LOW (24)
#define BAR_HIGH (120)
#define DELAY (120)


/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* Index is the <COMP>_TIMELINE_* enum. Kept here rather than the root's
     * user_data, which stays free for the user. */
    lv_anim_timeline_t ** timelines;
} wave_bars_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static lv_anim_timeline_t * timeline_timeline_wave_create(lv_obj_t * obj);

static uint32_t wave_bars_get_instance_event;
static void wave_bars_get_instance_cb(lv_event_t * e);
static wave_bars_t * wave_bars_get_instance(lv_obj_t * obj);
static void wave_bars_destroy_instance(wave_bars_t * inst);
static void wave_bars_delete_cb(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * wave_bars_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_bar;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_bar);

        lv_style_set_bg_color(&style_bar, COLOR_ACCENT);
        lv_style_set_bg_opa(&style_bar, (255 * 100 / 100));
        lv_style_set_radius(&style_bar, 6);
        lv_style_set_border_width(&style_bar, 0);
        lv_style_set_pad_all(&style_bar, 0);
        lv_style_set_width(&style_bar, 28);
        lv_style_set_height(&style_bar, BAR_LOW);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    if(wave_bars_get_instance_event == 0) wave_bars_get_instance_event = lv_event_register_id();
    wave_bars_t * inst = lv_malloc(sizeof(wave_bars_t));
    lv_memzero(inst, sizeof(wave_bars_t));

    #if TUTORIAL_CHECK_COMPILE_TARGET(TUTORIAL_TARGET_ALL)
    if (tutorial_check_target(TUTORIAL_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "wave_bars_#");
        lv_obj_add_event_cb(lv_obj_0, wave_bars_get_instance_cb, wave_bars_get_instance_event, inst);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, BAR_HIGH);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_bg_opa(lv_obj_0, 0, 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_column(lv_obj_0, SPACE_MD, 0);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_END, 0);
        lv_obj_set_style_flex_track_place(lv_obj_0, LV_FLEX_ALIGN_END, 0);
        lv_obj_set_overflow_visible(lv_obj_0, true);
        lv_obj_set_ext_draw_size(lv_obj_0, 24);

        lv_obj_t * bar_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_name(bar_1, "bar_1");
        lv_obj_add_style(bar_1, &style_bar, 0);

        lv_obj_t * bar_2 = lv_obj_create(lv_obj_0);
        lv_obj_set_name(bar_2, "bar_2");
        lv_obj_add_style(bar_2, &style_bar, 0);

        lv_obj_t * bar_3 = lv_obj_create(lv_obj_0);
        lv_obj_set_name(bar_3, "bar_3");
        lv_obj_add_style(bar_3, &style_bar, 0);

        lv_obj_t * bar_4 = lv_obj_create(lv_obj_0);
        lv_obj_set_name(bar_4, "bar_4");
        lv_obj_add_style(bar_4, &style_bar, 0);

        lv_obj_t * bar_5 = lv_obj_create(lv_obj_0);
        lv_obj_set_name(bar_5, "bar_5");
        lv_obj_add_style(bar_5, &style_bar, 0);


        /* create animation timeline(s) */
        lv_anim_timeline_t ** at_array = lv_malloc(sizeof(lv_anim_timeline_t *) * _WAVE_BARS_TIMELINE_CNT);
        at_array[WAVE_BARS_TIMELINE_TIMELINE_WAVE] = timeline_timeline_wave_create(lv_obj_0);
        inst->timelines = at_array;

        the_root = lv_obj_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, wave_bars_delete_cb, LV_EVENT_DELETE, inst);
    else wave_bars_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

lv_anim_timeline_t * wave_bars_get_timeline(lv_obj_t * obj, wave_bars_timeline_t timeline_id)
{
    if ((uint32_t)timeline_id >= _WAVE_BARS_TIMELINE_CNT) {
        LV_LOG_WARN("wave_bars has no timeline with %d ID", timeline_id);
        return NULL;
    }

    wave_bars_t * inst = wave_bars_get_instance(obj);
    return inst ? inst->timelines[timeline_id] : NULL;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

/* Helper function to execute animations */
static void int_anim_exec_cb(lv_anim_t * a, int32_t v)
{
    uint32_t data = (lv_uintptr_t)lv_anim_get_user_data(a);
    lv_style_prop_t prop = data >> 24;
    lv_style_selector_t selector = data & 0x00ffffff;

    lv_style_value_t style_value;
    style_value.num = v;
    lv_obj_set_local_style_prop(a->var, prop, style_value, selector);
}

static lv_anim_timeline_t * timeline_timeline_wave_create(lv_obj_t * obj)
{
    lv_anim_timeline_t * at = lv_anim_timeline_create();
    lv_anim_timeline_t * at_to_merge = NULL;

    lv_anim_t a;
    uint32_t selector_and_prop;

    selector_and_prop = ((LV_STYLE_HEIGHT & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "bar_1"));
    lv_anim_set_values(&a, BAR_LOW, BAR_HIGH);
    lv_anim_set_duration(&a, 400);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_overshoot);
    lv_anim_timeline_add(at, 0, &a);

    selector_and_prop = ((LV_STYLE_HEIGHT & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "bar_2"));
    lv_anim_set_values(&a, BAR_LOW, BAR_HIGH);
    lv_anim_set_duration(&a, 400);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_overshoot);
    lv_anim_timeline_add(at, DELAY * 1, &a);

    selector_and_prop = ((LV_STYLE_HEIGHT & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "bar_3"));
    lv_anim_set_values(&a, BAR_LOW, BAR_HIGH);
    lv_anim_set_duration(&a, 400);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_overshoot);
    lv_anim_timeline_add(at, DELAY * 2, &a);

    selector_and_prop = ((LV_STYLE_HEIGHT & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "bar_4"));
    lv_anim_set_values(&a, BAR_LOW, BAR_HIGH);
    lv_anim_set_duration(&a, 400);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_overshoot);
    lv_anim_timeline_add(at, DELAY * 3, &a);

    selector_and_prop = ((LV_STYLE_HEIGHT & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "bar_5"));
    lv_anim_set_values(&a, BAR_LOW, BAR_HIGH);
    lv_anim_set_duration(&a, 400);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_overshoot);
    lv_anim_timeline_add(at, DELAY * 4, &a);

    return at;
}

static void wave_bars_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static wave_bars_t * wave_bars_get_instance(lv_obj_t * obj)
{
    wave_bars_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, wave_bars_get_instance_event, &inst);
    }
    return inst;
}

static void wave_bars_destroy_instance(wave_bars_t * inst)
{
    if(inst->timelines) {
        for(uint32_t i = 0; i < 1; i++) lv_anim_timeline_delete(inst->timelines[i]);
        lv_free(inst->timelines);
    }
    lv_free(inst);
}

static void wave_bars_delete_cb(lv_event_t * e)
{
    wave_bars_destroy_instance(lv_event_get_user_data(e));
}

