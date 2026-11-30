/**
 * @file sparkline_gen.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "sparkline_private_gen.h"
#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

#if defined(LV_USE_XML) && LV_USE_XML
    #include "lv_xml/lv_xml.h"
#endif
#include "../../tutorial.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  GLOBAL PROTOTYPES
 **********************/

void sparkline_constructor_hook(lv_obj_t * obj);
void sparkline_destructor_hook(lv_obj_t * obj);
void sparkline_event_hook(lv_event_t * e);

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void sparkline_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void sparkline_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void sparkline_event(const lv_obj_class_t * class_p, lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/

const lv_obj_class_t sparkline_class = {
    .base_class = &lv_obj_class,
    .constructor_cb = sparkline_constructor,
    .destructor_cb = sparkline_destructor,
    .event_cb = sparkline_event,
    .instance_size = sizeof(sparkline_t),
    .editable = 1,
    .name = "sparkline"
};

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * sparkline_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(&sparkline_class, parent);
    lv_obj_class_init_obj(obj);

    return obj;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void sparkline_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    LV_TRACE_OBJ_CREATE("begin");

    sparkline_t * widget = (sparkline_t *)obj;
    static lv_style_t style_sparkline;
    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_sparkline);

        lv_style_set_bg_opa(&style_sparkline, 0);
        lv_style_set_border_width(&style_sparkline, 0);
        lv_style_set_pad_all(&style_sparkline, 0);
        lv_style_set_line_width(&style_sparkline, 3);
        lv_style_set_line_color(&style_sparkline, COLOR_ACCENT);
        lv_style_set_line_rounded(&style_sparkline, true);

        style_inited = true;
    }

    lv_obj_t * the_root = NULL;
    #if TUTORIAL_CHECK_COMPILE_TARGET(TUTORIAL_TARGET_ALL)
    if (tutorial_check_target(TUTORIAL_TARGET_ALL)) {
        lv_obj_set_width(obj, lv_pct(100));
        lv_obj_set_height(obj, 100);

        lv_obj_add_style(obj, &style_sparkline, 0);

        the_root = obj;
    }
    #endif
    sparkline_constructor_hook(obj);

    LV_TRACE_OBJ_CREATE("finished");
}

static void sparkline_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);

    sparkline_destructor_hook(obj);
}

static void sparkline_event(const lv_obj_class_t * class_p, lv_event_t * e)
{
    LV_UNUSED(class_p);

    lv_result_t res;

    /* Call the ancestor's event handler */
    res = lv_obj_event_base(&sparkline_class, e);
    if(res != LV_RESULT_OK) return;

    sparkline_event_hook(e);
}

