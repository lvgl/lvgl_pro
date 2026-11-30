/**
 * @file tutorial_gen.h
 */

#ifndef LVGL_PRO_TUTORIAL_GEN_H
#define LVGL_PRO_TUTORIAL_GEN_H

#ifndef UI_SUBJECT_STRING_LENGTH
#define UI_SUBJECT_STRING_LENGTH 256
#endif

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



/* Prototypes for target functions, needed by responsive const definitions */

void tutorial_set_target(uint32_t target);
uint32_t tutorial_get_target(void);
bool tutorial_check_target(uint32_t target);

/*********************
 *      DEFINES
 *********************/

#define TUTORIAL_TARGET_UNDEFINED  (0 << 1)
#define TUTORIAL_TARGET_LANDSCAPE  (1 << 1)
#define TUTORIAL_TARGET_SQUARE     (1 << 2)
#define TUTORIAL_TARGET_ALL        0x0FFFFFFF

/* By default compile for all targets, allowing to switch to any targets at runtime */
#ifndef TUTORIAL_COMPILE_TARGET
#define TUTORIAL_COMPILE_TARGET TUTORIAL_TARGET_ALL
#endif

#define TUTORIAL_CHECK_COMPILE_TARGET(target) (TUTORIAL_COMPILE_TARGET & (target) ? 1 : 0)

#define COLOR_BG (lv_color_hex(0xF4F5F9))
#define COLOR_SURFACE (lv_color_hex(0xFFFFFF))
#define COLOR_BORDER (lv_color_hex(0xE4E6EE))
#define COLOR_TEXT (lv_color_hex(0x1E2130))
#define COLOR_TEXT_MUTED (lv_color_hex(0x6B7085))
#define COLOR_ACCENT (lv_color_hex(0x6366F1))
#define COLOR_ACCENT_SOFT (lv_color_hex(0xE0E7FF))
#define COLOR_SIDEBAR (lv_color_hex(0x161827))
#define COLOR_SIDEBAR_TEXT (lv_color_hex(0x9AA0B4))
#define COLOR_ALERT (lv_color_hex(0xEF4444))
#define COLOR_ALERT_SOFT (lv_color_hex(0xFEE2E2))
#define COLOR_OK (lv_color_hex(0x10B981))
#define COLOR_OK_SOFT (lv_color_hex(0xD1FAE5))
#define SPACE_SM (8)
#define SPACE_MD (16)
#define SPACE_LG (24)
#define RADIUS_MD (10)
#define RADIUS_LG (16)
static inline int32_t sidebar_width() {
    if (tutorial_check_target(TUTORIAL_TARGET_SQUARE)) return 72;
    if (tutorial_check_target(TUTORIAL_TARGET_ALL)) return 200;

    return 0;
}

#define SIDEBAR_WIDTH sidebar_width()
static inline int32_t page_pad() {
    if (tutorial_check_target(TUTORIAL_TARGET_SQUARE)) return 16;
    if (tutorial_check_target(TUTORIAL_TARGET_ALL)) return 24;

    return 0;
}

#define PAGE_PAD page_pad()


#ifndef LV_XML_EVAL_STRING_BUF_SIZE
    #define LV_XML_EVAL_STRING_BUF_SIZE 256
#endif

/**
 * Animation path of a style transition with a `bezier(…)` easing. The control
 * points come from the transition descriptor's `user_data`, as a transition
 * descriptor cannot store animation parameters itself.
 */
static inline int32_t tutorial_style_transition_bezier_path_helper(const lv_anim_t * a)
{
    const lv_anim_bezier3_para_t * para = (const lv_anim_bezier3_para_t *)lv_anim_get_user_data(a);
    if(para == NULL) return lv_anim_path_linear(a);

    lv_anim_t a_tmp = *a;
    lv_anim_set_bezier3_param(&a_tmp, para->x1, para->y1, para->x2, para->y2);
    return lv_anim_path_custom_bezier3(&a_tmp);
}

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL VARIABLES
 **********************/

/*-------------------
 * Permanent screens
 *------------------*/

extern lv_obj_t * screen_main;

/*----------------
 * Global styles
 *----------------*/

extern lv_style_t style_card;
extern lv_style_t style_title;
extern lv_style_t style_body;
extern lv_style_t style_muted;
extern lv_style_t style_subtitle;
extern lv_style_t style_big;
extern lv_style_t style_button;
extern lv_style_t style_button_pressed;
extern lv_style_t style_outline;
extern lv_style_t style_outline_checked;
extern lv_style_t style_accent;

/*----------------
 * Fonts
 *----------------*/

/* Targets: square */
extern lv_font_t * font_code;
extern lv_font_t * font_small;
extern lv_font_t * font_body;
extern lv_font_t * font_title;
extern lv_font_t * font_big;
/* Targets: landscape */





/* Targets: any */
extern lv_font_t * font_body_ar;
extern lv_font_t * font_title_ar;
extern lv_font_t * font_body_zh;
extern lv_font_t * font_title_zh;


/*----------------
 * Images
 *----------------*/

/* Targets: landscape */
extern const void * logo;
/* Targets: any */
extern const void * logo;
/* Targets: any */
extern const void * icon_home;
extern const void * icon_volume;
extern const void * icon_star;
extern const void * icon_play;
extern const void * icon_layout;
extern const void * icon_globe;
extern const void * icon_code;
extern const void * icon_settings;

/*----------------
 * Subjects
 *----------------*/

extern lv_subject_t * subject_page;
extern lv_subject_t * subject_language;
extern lv_subject_t * subject_volume;
extern lv_subject_t * subject_alert;
extern lv_subject_t * subject_c_message;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/*----------------
 * Event Callbacks
 *----------------*/

void on_language_clicked(lv_event_t * e);
void on_call_c_clicked(lv_event_t * e);
void on_message_created(lv_event_t * e);

/*----------------
 * Easing Callbacks
 *----------------*/

/**
 * Initialize the component library
 */

void tutorial_init_gen(const char * asset_path);

/**********************
 *      MACROS
 **********************/

/**********************
 *   POST INCLUDES
 **********************/

/*Include all the widgets, components and screens of this library*/
#include "components/card/card_gen.h"
#include "components/content_area/content_area_gen.h"
#include "components/language_button/language_button_gen.h"
#include "components/nav_item/nav_item_gen.h"
#include "components/page/page_gen.h"
#include "components/pages/page_animations/page_animations_gen.h"
#include "components/pages/page_binding/page_binding_gen.h"
#include "components/pages/page_c/page_c_gen.h"
#include "components/pages/page_hello/page_hello_gen.h"
#include "components/pages/page_language/page_language_gen.h"
#include "components/pages/page_layouts/page_layouts_gen.h"
#include "components/pages/page_styles/page_styles_gen.h"
#include "components/pages/page_welcome/page_welcome_gen.h"
#include "components/sidebar/sidebar_gen.h"
#include "components/wave_bars/wave_bars_gen.h"
#include "screens/screen_main_gen.h"
#include "widgets/sparkline/sparkline_gen.h"

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_TUTORIAL_GEN_H*/