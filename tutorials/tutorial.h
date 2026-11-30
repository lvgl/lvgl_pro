/**
 * @file tutorial.h
 */

#ifndef LVGL_PRO_TUTORIAL_H
#define LVGL_PRO_TUTORIAL_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      DEFINES
 *********************/

/* Target(s) selected at startup: one or more TUTORIAL_TARGET_* values OR-ed together. */
#ifndef TUTORIAL_COMPILE_TARGET
#define TUTORIAL_COMPILE_TARGET TUTORIAL_TARGET_ALL
#endif

/*********************
 *      INCLUDES
 *********************/

#include "tutorial_gen.h"

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL VARIABLES
 **********************/

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Initialize the component library
 */
void tutorial_init(const char * asset_path);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_TUTORIAL_H*/