/**
 * @file tutorial_gen.c
 */

/*********************
 *      INCLUDES
 *********************/

#include "tutorial.h"

#if defined(LV_USE_XML) && LV_USE_XML
#include "widgets/sparkline/sparkline_private_gen.h"
#endif /* LV_USE_XML */

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void check_font(lv_font_t ** font, const char * name);

/**********************
 *  STATIC VARIABLES
 **********************/

static uint32_t tutorial_target = TUTORIAL_COMPILE_TARGET;

/*----------------
 * Translations
 *----------------*/

#ifndef LV_EDITOR_PREVIEW
    static const char * translation_languages[] = {"en", "de", "zh", "ar", NULL};
    static const char * translation_tags[] = {"greeting", "sentence", "weather", "only_in_english", NULL};
    static const char * translation_texts[] = {
        "Hello!", "Hallo!", "你好！", "مرحبا!", /* greeting */
        "This text follows the selected language.", "Dieser Text folgt der gewählten Sprache.", "这段文字跟随所选语言。", "هذا النص يتبع اللغة المختارة.", /* sentence */
        "Sunny, 24 degrees", "Sonnig, 24 Grad", "晴天，24 度", "مشمس، 24 درجة", /* weather */
        "Only English has this text.\nOther languages show its tag.", NULL, NULL, NULL, /* only_in_english */
    };
#endif

/**********************
 *  GLOBAL VARIABLES
 **********************/

/*--------------------
 *  Permanent screens
 *-------------------*/

lv_obj_t * screen_main = NULL;

/*----------------
 * Fonts
 *----------------*/

lv_font_t * font_code;
extern lv_font_t font_code_square_data;
lv_font_t * font_small;
extern lv_font_t font_small_square_data;
lv_font_t * font_body;
extern lv_font_t font_body_square_data;
lv_font_t * font_title;
extern lv_font_t font_title_square_data;
lv_font_t * font_big;
extern lv_font_t font_big_square_data;
extern lv_font_t font_code_landscape_data;
extern lv_font_t font_small_landscape_data;
extern lv_font_t font_body_landscape_data;
extern lv_font_t font_title_landscape_data;
extern lv_font_t font_big_landscape_data;
lv_font_t * font_body_ar;
extern lv_font_t font_body_ar_data;
lv_font_t * font_title_ar;
extern lv_font_t font_title_ar_data;
lv_font_t * font_body_zh;
extern lv_font_t font_body_zh_data;
lv_font_t * font_title_zh;
extern lv_font_t font_title_zh_data;

/*----------------
 * Images
 *----------------*/

/* Targets: landscape */
const void * logo = NULL;
extern const void * logo_landscape_data;
/* Targets: any */
extern const void * logo_data;
/* Targets: any */
const void * icon_home = NULL;
extern const void * icon_home_data;
const void * icon_volume = NULL;
extern const void * icon_volume_data;
const void * icon_star = NULL;
extern const void * icon_star_data;
const void * icon_play = NULL;
extern const void * icon_play_data;
const void * icon_layout = NULL;
extern const void * icon_layout_data;
const void * icon_globe = NULL;
extern const void * icon_globe_data;
const void * icon_code = NULL;
extern const void * icon_code_data;
const void * icon_settings = NULL;
extern const void * icon_settings_data;

/*----------------
 * Global styles
 *----------------*/

lv_style_t style_card;
lv_style_t style_title;
lv_style_t style_body;
lv_style_t style_muted;
lv_style_t style_subtitle;
lv_style_t style_big;
lv_style_t style_button;
lv_style_t style_button_pressed;
lv_style_t style_outline;
lv_style_t style_outline_checked;
lv_style_t style_accent;

/*----------------
 * Subjects
 *----------------*/

lv_subject_t * subject_page;
lv_subject_t * subject_language;
lv_subject_t * subject_volume;
lv_subject_t * subject_alert;
lv_subject_t * subject_c_message;

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void tutorial_init_gen(const char * asset_path)
{

    /*----------------
     * Fonts
     *----------------*/

    /* Targets: square */

    #if TUTORIAL_CHECK_COMPILE_TARGET(TUTORIAL_TARGET_SQUARE)
    if (tutorial_check_target(TUTORIAL_TARGET_SQUARE)) {
        if (!font_code) {
            /* font_code */
            /* get font 'font_code' from a C array */
            font_code = &font_code_square_data;

        }
        if (!font_small) {
            /* font_small */
            /* get font 'font_small' from a C array */
            font_small = &font_small_square_data;

        }
        if (!font_body) {
            /* font_body */
            /* get font 'font_body' from a C array */
            font_body = &font_body_square_data;

        }
        if (!font_title) {
            /* font_title */
            /* get font 'font_title' from a C array */
            font_title = &font_title_square_data;

        }
        if (!font_big) {
            /* font_big */
            /* get font 'font_big' from a C array */
            font_big = &font_big_square_data;

        }
    }
    #endif
    /* Targets: landscape */

    #if TUTORIAL_CHECK_COMPILE_TARGET(TUTORIAL_TARGET_LANDSCAPE)
    if (tutorial_check_target(TUTORIAL_TARGET_LANDSCAPE)) {
        if (!font_code) {
            /* font_code */
            /* get font 'font_code' from a C array */
            font_code = &font_code_landscape_data;

        }
        if (!font_small) {
            /* font_small */
            /* get font 'font_small' from a C array */
            font_small = &font_small_landscape_data;

        }
        if (!font_body) {
            /* font_body */
            /* get font 'font_body' from a C array */
            font_body = &font_body_landscape_data;

        }
        if (!font_title) {
            /* font_title */
            /* get font 'font_title' from a C array */
            font_title = &font_title_landscape_data;

        }
        if (!font_big) {
            /* font_big */
            /* get font 'font_big' from a C array */
            font_big = &font_big_landscape_data;

        }
    }
    #endif
    /* Targets: any */

    #if TUTORIAL_CHECK_COMPILE_TARGET(TUTORIAL_TARGET_ALL)
    if (tutorial_check_target(TUTORIAL_TARGET_ALL)) {
        if (!font_body_ar) {
            /* font_body_ar */
            /* get font 'font_body_ar' from a C array */
            font_body_ar = &font_body_ar_data;

        }
        if (!font_title_ar) {
            /* font_title_ar */
            /* get font 'font_title_ar' from a C array */
            font_title_ar = &font_title_ar_data;

        }
        if (!font_body_zh) {
            /* font_body_zh */
            /* get font 'font_body_zh' from a C array */
            font_body_zh = &font_body_zh_data;

        }
        if (!font_title_zh) {
            /* font_title_zh */
            /* get font 'font_title_zh' from a C array */
            font_title_zh = &font_title_zh_data;

        }
    }
    #endif

    /*----------------
     * Images
     *----------------*/

    /* Targets: landscape */
    #if TUTORIAL_CHECK_COMPILE_TARGET(TUTORIAL_TARGET_LANDSCAPE)
    if (tutorial_check_target(TUTORIAL_TARGET_LANDSCAPE)) {
        /* logo */
        if (!logo) {
            logo = &logo_landscape_data;
        }
    }
    #endif
    /* Targets: any */
    #if TUTORIAL_CHECK_COMPILE_TARGET(TUTORIAL_TARGET_ALL)
    if (tutorial_check_target(TUTORIAL_TARGET_ALL)) {
        /* logo */
        if (!logo) {
            logo = &logo_data;
        }
    }
    #endif
    /* Targets: any */
    #if TUTORIAL_CHECK_COMPILE_TARGET(TUTORIAL_TARGET_ALL)
    if (tutorial_check_target(TUTORIAL_TARGET_ALL)) {
        /* icon_home */
        if (!icon_home) {
            icon_home = &icon_home_data;
        }
        /* icon_volume */
        if (!icon_volume) {
            icon_volume = &icon_volume_data;
        }
        /* icon_star */
        if (!icon_star) {
            icon_star = &icon_star_data;
        }
        /* icon_play */
        if (!icon_play) {
            icon_play = &icon_play_data;
        }
        /* icon_layout */
        if (!icon_layout) {
            icon_layout = &icon_layout_data;
        }
        /* icon_globe */
        if (!icon_globe) {
            icon_globe = &icon_globe_data;
        }
        /* icon_code */
        if (!icon_code) {
            icon_code = &icon_code_data;
        }
        /* icon_settings */
        if (!icon_settings) {
            icon_settings = &icon_settings_data;
        }
    }
    #endif

    /*----------------
     * Global styles
     *----------------*/

    static bool style_inited = false;

    if (!style_inited) {
        static const lv_style_prop_t style_outline_trans_props[] = {LV_STYLE_BG_OPA, LV_STYLE_BG_COLOR, LV_STYLE_TEXT_COLOR, 0};
        static lv_style_transition_dsc_t style_outline_trans_dsc;
        static const lv_style_prop_t style_outline_checked_trans_props[] = {LV_STYLE_BG_OPA, LV_STYLE_BG_COLOR, LV_STYLE_TEXT_COLOR, 0};
        static lv_style_transition_dsc_t style_outline_checked_trans_dsc;


        /*Init all styles*/
        lv_style_init(&style_card);
        lv_style_init(&style_title);
        lv_style_init(&style_body);
        lv_style_init(&style_muted);
        lv_style_init(&style_subtitle);
        lv_style_init(&style_big);
        lv_style_init(&style_button);
        lv_style_init(&style_button_pressed);
        lv_style_init(&style_outline);
        lv_style_init(&style_outline_checked);
        lv_style_init(&style_accent);

        lv_style_set_bg_color(&style_card, COLOR_SURFACE);
        lv_style_set_bg_opa(&style_card, (255 * 100 / 100));
        lv_style_set_radius(&style_card, RADIUS_LG);
        lv_style_set_border_width(&style_card, 1);
        lv_style_set_border_color(&style_card, COLOR_BORDER);
        lv_style_set_pad_all(&style_card, SPACE_MD);
        lv_style_set_pad_row(&style_card, SPACE_SM);
        lv_style_set_pad_column(&style_card, SPACE_MD);
        lv_style_set_shadow_width(&style_card, 0);
        lv_style_set_text_font(&style_title, font_title);
        lv_style_set_text_color(&style_title, COLOR_TEXT);
        lv_style_set_text_font(&style_body, font_body);
        lv_style_set_text_color(&style_body, COLOR_TEXT);
        lv_style_set_text_line_space(&style_body, 3);
        lv_style_set_text_font(&style_muted, font_small);
        lv_style_set_text_color(&style_muted, COLOR_TEXT_MUTED);
        lv_style_set_text_font(&style_subtitle, font_body);
        lv_style_set_text_color(&style_subtitle, COLOR_TEXT_MUTED);
        lv_style_set_text_line_space(&style_subtitle, 2);
        lv_style_set_text_font(&style_big, font_big);
        lv_style_set_text_color(&style_big, COLOR_TEXT);
        lv_style_set_bg_color(&style_button, COLOR_ACCENT);
        lv_style_set_bg_opa(&style_button, (255 * 100 / 100));
        lv_style_set_radius(&style_button, RADIUS_MD);
        lv_style_set_shadow_width(&style_button, 0);
        lv_style_set_text_font(&style_button, font_body);
        lv_style_set_text_color(&style_button, lv_color_hex(0xffffff));
        lv_style_set_pad_hor(&style_button, SPACE_MD);
        lv_style_set_pad_ver(&style_button, 10);
        lv_style_set_bg_color(&style_button_pressed, lv_color_hex(0x4338CA));
        lv_style_set_bg_opa(&style_outline, 0);
        lv_style_set_border_width(&style_outline, 2);
        lv_style_set_border_color(&style_outline, COLOR_ACCENT);
        lv_style_set_text_color(&style_outline, COLOR_ACCENT);
        lv_style_transition_dsc_init(&style_outline_trans_dsc, style_outline_trans_props, lv_anim_path_linear, 0, 0, NULL);
        lv_style_set_transition(&style_outline, &style_outline_trans_dsc);
        lv_style_set_bg_color(&style_outline_checked, COLOR_ACCENT);
        lv_style_set_bg_opa(&style_outline_checked, (255 * 100 / 100));
        lv_style_set_text_color(&style_outline_checked, lv_color_hex(0xffffff));
        lv_style_transition_dsc_init(&style_outline_checked_trans_dsc, style_outline_checked_trans_props, lv_anim_path_linear, 0, 0, NULL);
        lv_style_set_transition(&style_outline_checked, &style_outline_checked_trans_dsc);
        lv_style_set_bg_color(&style_accent, COLOR_ACCENT);
        lv_style_set_arc_color(&style_accent, COLOR_ACCENT);

        style_inited = true;
    }

    /*----------------
     * Subjects
     *----------------*/
    subject_page = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_page, 0);
    lv_subject_set_max_value_int(subject_page, 7);
    lv_subject_set_int(subject_page, 0);
    subject_language = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(subject_language, 0);
    subject_volume = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_volume, 0);
    lv_subject_set_max_value_int(subject_volume, 100);
    lv_subject_set_int(subject_volume, 40);
    subject_alert = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_alert, 0);
    lv_subject_set_max_value_int(subject_alert, 1);
    lv_subject_set_int(subject_alert, 0);
    static char subject_c_message_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_c_message_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_c_message = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_c_message, subject_c_message_buf, subject_c_message_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_c_message, "Not called yet");

    /*----------------
     * Translations
     *----------------*/

    #ifndef LV_EDITOR_PREVIEW
        lv_translation_add_static(translation_languages, translation_tags, translation_texts);
        lv_translation_set_language(translation_languages[0]);
    #endif

#if defined(LV_USE_XML) && LV_USE_XML
    /* Register widgets */
    sparkline_register();

    /* Check all fonts / default if needed. This prevents fonts that are used in one target but
       defined in another from causing assertion failures during rendering of the Preview. */
    check_font(&font_code, "font_code");
    check_font(&font_small, "font_small");
    check_font(&font_body, "font_body");
    check_font(&font_title, "font_title");
    check_font(&font_big, "font_big");
    check_font(&font_body_ar, "font_body_ar");
    check_font(&font_title_ar, "font_title_ar");
    check_font(&font_body_zh, "font_body_zh");
    check_font(&font_title_zh, "font_title_zh");

    /* Register fonts */
    lv_xml_register_font(NULL, "font_code", font_code);
    lv_xml_register_font(NULL, "font_small", font_small);
    lv_xml_register_font(NULL, "font_body", font_body);
    lv_xml_register_font(NULL, "font_title", font_title);
    lv_xml_register_font(NULL, "font_big", font_big);
    lv_xml_register_font(NULL, "font_body_ar", font_body_ar);
    lv_xml_register_font(NULL, "font_title_ar", font_title_ar);
    lv_xml_register_font(NULL, "font_body_zh", font_body_zh);
    lv_xml_register_font(NULL, "font_title_zh", font_title_zh);

    /* Register subjects */
    lv_xml_register_subject(NULL, "subject_page", subject_page);
    lv_xml_register_subject(NULL, "subject_language", subject_language);
    lv_xml_register_subject(NULL, "subject_volume", subject_volume);
    lv_xml_register_subject(NULL, "subject_alert", subject_alert);
    lv_xml_register_subject(NULL, "subject_c_message", subject_c_message);

    /* Register callbacks */
    lv_xml_register_event_cb(NULL, "on_language_clicked", on_language_clicked);
    lv_xml_register_event_cb(NULL, "on_call_c_clicked", on_call_c_clicked);
    lv_xml_register_event_cb(NULL, "on_message_created", on_message_created);

    /* Register easing callbacks */
#endif

    /* Register all the global assets so that they won't be created again when globals.xml is parsed.
     * While running in the editor skip this step to update the preview when the XML changes */
#if defined(LV_USE_XML) && LV_USE_XML && !defined(LV_EDITOR_PREVIEW)
    /* Register images */
    lv_xml_register_image(NULL, "logo", logo);
    lv_xml_register_image(NULL, "icon_home", icon_home);
    lv_xml_register_image(NULL, "icon_volume", icon_volume);
    lv_xml_register_image(NULL, "icon_star", icon_star);
    lv_xml_register_image(NULL, "icon_play", icon_play);
    lv_xml_register_image(NULL, "icon_layout", icon_layout);
    lv_xml_register_image(NULL, "icon_globe", icon_globe);
    lv_xml_register_image(NULL, "icon_code", icon_code);
    lv_xml_register_image(NULL, "icon_settings", icon_settings);
#endif

#if !defined(LV_USE_XML) || LV_USE_XML == 0
    /*--------------------
     *  Permanent screens
     *-------------------*/
    /* If XML is enabled it's assumed that the permanent screens are created
     * manually from XML using lv_xml_create() */
    /* Create all the permanent screens first so that they can reference each other */
    screen_main = lv_obj_create(NULL);

    screen_main_create();
#endif
}

void tutorial_set_target(uint32_t target)
{
    tutorial_target = target;
}

uint32_t tutorial_get_target(void)
{
    return tutorial_target;
}

bool tutorial_check_target(uint32_t target)
{
    return (tutorial_target & target) ? true : false;
}

/* Callbacks */
#if defined(LV_EDITOR_PREVIEW)
void __attribute__((weak)) on_language_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("on_language_clicked was called\n");
}
void __attribute__((weak)) on_call_c_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("on_call_c_clicked was called\n");
}
void __attribute__((weak)) on_message_created(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("on_message_created was called\n");
}
#endif

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void check_font(lv_font_t ** font, const char * name)
{
    if (!(*font)) {
        *font = (lv_font_t *)LV_FONT_DEFAULT;
        LV_LOG_WARN("font `%s` was not set. Using `LV_FONT_DEFAULT` instead", name);
    }
}