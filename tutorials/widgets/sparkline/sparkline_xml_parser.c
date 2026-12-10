/**
 * @file sparkline_xml_parser.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "sparkline_gen.h"

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

#if defined(LV_USE_XML) && LV_USE_XML
    #include "lv_xml/lv_xml.h"
#endif

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl_private.h"
#else
    #include "lvgl_private/lvgl_private.h"
#endif

#if defined(LV_USE_XML) && LV_USE_XML

#include "lv_xml_private/lv_xml_private.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void * sparkline_xml_create(lv_xml_parser_state_t * state, const char ** attrs)
{
    LV_UNUSED(attrs);
    void * item = sparkline_create(lv_xml_state_get_parent(state));

    if(item == NULL) {
        LV_LOG_ERROR("Failed to create sparkline");
        return NULL;
    }

    lv_xml_state_mark_as_widget(state);

    return item;
}

void sparkline_xml_apply(lv_xml_parser_state_t * state, const char ** attrs)
{
    void * item = lv_xml_state_get_item(state);

    lv_xml_obj_apply(state, attrs);

    for(int i = 0; attrs[i]; i += 2) {
        const char * name = attrs[i];
        const char * value = attrs[i + 1];

        if(lv_streq("bind_value", name)) {
            lv_subject_t * subject = lv_xml_get_subject(&state->scope, value);
            if(subject) sparkline_bind_value(item, subject);
            else LV_LOG_WARN("sparkline: subject `%s` not found", value);
        }
        else if(lv_streq("min_value", name)) sparkline_set_min_value(item, lv_xml_atoi(value));
        else if(lv_streq("max_value", name)) sparkline_set_max_value(item, lv_xml_atoi(value));
        else if(lv_streq("period", name)) sparkline_set_period(item, lv_xml_atoi(value));
    }
}

void sparkline_register(void)
{
    lv_xml_register_widget("sparkline", sparkline_xml_create, sparkline_xml_apply);
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

#endif /* LV_USE_XML */