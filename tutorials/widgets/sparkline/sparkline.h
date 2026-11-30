/**
 * @file sparkline.h
 *
 */

#ifndef LVGL_PRO_SPARKLINE_H
#define LVGL_PRO_SPARKLINE_H

#ifdef __cplusplus
extern "C" {
#endif

#include "sparkline_gen.h"

#define SPARKLINE_POINT_COUNT 40

/* Expanded into sparkline_t by sparkline_private_gen.h */
#define SPARKLINE_USER_DATA                        \
    int32_t samples[SPARKLINE_POINT_COUNT];        \
    uint32_t head;                                 \
    lv_timer_t * timer;

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_SPARKLINE_H*/
