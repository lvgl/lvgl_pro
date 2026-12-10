/**
 * @file sparkline_gen.h
 *
 */

#ifndef LVGL_PRO_SPARKLINE_GEN_H
#define LVGL_PRO_SPARKLINE_GEN_H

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

#include "../../tutorial_gen.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Create a sparkline object
 * @param parent pointer to an object, it will be the parent of the new sparkline
 * @return pointer to the created sparkline
 */
lv_obj_t * sparkline_create(lv_obj_t * parent);
/**
 * Int subject sampled into the line
 * @param sparkline   pointer to a sparkline
 * @param bind_value  Int subject sampled into the line
 */
void sparkline_bind_value(lv_obj_t * sparkline, lv_subject_t * bind_value);

/**
 * Value at the bottom
 * @param sparkline   pointer to a sparkline
 * @param min_value  Value at the bottom
 */
void sparkline_set_min_value(lv_obj_t * sparkline, int32_t min_value);

/**
 * Value at the top
 * @param sparkline   pointer to a sparkline
 * @param max_value  Value at the top
 */
void sparkline_set_max_value(lv_obj_t * sparkline, int32_t max_value);

/**
 * Sampling period in ms
 * @param sparkline   pointer to a sparkline
 * @param period  Sampling period in ms
 */
void sparkline_set_period(lv_obj_t * sparkline, int32_t period);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_SPARKLINE_GEN_H*/