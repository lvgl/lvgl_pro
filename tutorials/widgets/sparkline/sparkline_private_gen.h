/**
 * @file sparkline_private_gen.h
 *
 */

#ifndef LVGL_PRO_SPARKLINE_PRIVATE_GEN_H
#define LVGL_PRO_SPARKLINE_PRIVATE_GEN_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl_private.h"
#else
    #include "lvgl_private/lvgl_private.h"
#endif
#include "sparkline.h"

/*********************
 *      DEFINES
 *********************/

#ifndef SPARKLINE_USER_DATA
#define SPARKLINE_USER_DATA
#endif

/**********************
 *      TYPEDEFS
 **********************/
typedef struct {
    lv_obj_t obj;  /* Base widget to extend */
    lv_subject_t * bind_value;
    int32_t min_value;
    int32_t max_value;
    int32_t period;
    SPARKLINE_USER_DATA
} sparkline_t;

extern const lv_obj_class_t sparkline_class;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

#if defined(LV_USE_XML) && LV_USE_XML
    void sparkline_register(void);
#endif

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_SPARKLINE_PRIVATE_GEN_H*/