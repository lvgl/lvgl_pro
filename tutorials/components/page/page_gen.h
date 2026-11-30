/**
 * @file page_gen.h
 */

#ifndef LVGL_PRO_PAGE_GEN_H
#define LVGL_PRO_PAGE_GEN_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

#if defined(LV_USE_XML) && LV_USE_XML
    #include "lv_xml/lv_xml.h"
#endif

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef enum {
    PAGE_TIMELINE_TIMELINE_SHOW = 0,
    _PAGE_TIMELINE_CNT = 1
}page_timeline_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

lv_obj_t * page_create(lv_obj_t * parent, int32_t index, const char * title, const char * subtitle);

/**
 * Get a timeline of a page
 * @param obj          pointer to a page component
 * @param timeline_id  ID of the timeline
 * @return             pointer to the timeline or NULL if not found
 */
lv_anim_timeline_t * page_get_timeline(lv_obj_t * obj, page_timeline_t timeline_id);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_PAGE_GEN_H*/