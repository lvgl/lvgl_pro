/**
 * @file tutorial.c
 */

/*********************
 *      INCLUDES
 *********************/

#include "tutorial.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void keypad_event_cb(lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void tutorial_init(const char * asset_path)
{
    LV_LOG("Initializing custom C code using LVGL v%d.%d.%d", LVGL_VERSION_MAJOR, LVGL_VERSION_MINOR, LVGL_VERSION_PATCH);

    tutorial_init_gen(asset_path);

    /* Up and down on any keypad (e.g. the buttons of the hardware overlay) change the page */
    lv_indev_t * indev = NULL;
    while((indev = lv_indev_get_next(indev)) != NULL) {
        if(lv_indev_get_type(indev) == LV_INDEV_TYPE_KEYPAD) {
            lv_indev_add_event_cb(indev, keypad_event_cb, LV_EVENT_KEY, NULL);
        }
    }

    /* Add your own custom code here if needed */
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

void on_call_c_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    static uint32_t cnt = 0;
    cnt++;
    lv_subject_snprintf(subject_c_message, "Hello from C #%" LV_PRIu32, cnt);
}

void on_message_created(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_copy_string(subject_c_message, "Ready. Press the button.");
}

void on_language_clicked(lv_event_t * e)
{
    /* user_data is the language code from XML, e.g. "de" */
    lv_translation_set_language(lv_event_get_user_data(e));
}

static void keypad_event_cb(lv_event_t * e)
{
    lv_indev_t * indev = lv_event_get_target(e);
    if(lv_indev_get_state(indev) != LV_INDEV_STATE_PRESSED) return;

    /* subject_page has min_value and max_value, so it never runs out of range */
    int32_t page = lv_subject_get_int(subject_page);
    uint32_t key = lv_indev_get_key(indev);
    if(key == LV_KEY_UP) lv_subject_set_int(subject_page, page - 1);
    else if(key == LV_KEY_DOWN) lv_subject_set_int(subject_page, page + 1);
}