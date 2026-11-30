/**
 * @file wave_bars_gen.h
 */

#ifndef LVGL_PRO_WAVE_BARS_GEN_H
#define LVGL_PRO_WAVE_BARS_GEN_H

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
    WAVE_BARS_TIMELINE_TIMELINE_WAVE = 0,
    _WAVE_BARS_TIMELINE_CNT = 1
}wave_bars_timeline_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

lv_obj_t * wave_bars_create(lv_obj_t * parent);

/**
 * Get a timeline of a wave_bars
 * @param obj          pointer to a wave_bars component
 * @param timeline_id  ID of the timeline
 * @return             pointer to the timeline or NULL if not found
 */
lv_anim_timeline_t * wave_bars_get_timeline(lv_obj_t * obj, wave_bars_timeline_t timeline_id);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_WAVE_BARS_GEN_H*/