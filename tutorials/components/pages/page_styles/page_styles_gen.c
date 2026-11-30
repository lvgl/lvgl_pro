/**
 * @file page_styles_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "page_styles_gen.h"
#include "../../../tutorial.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static lv_style_t * page_styles_style_status_alert_ref; /* set in create(), read by a binding callback */
static void page_styles_lv_label_3_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void page_styles_lv_label_3_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * page_styles_create(lv_obj_t * parent, int32_t index)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_status_ok;
    static lv_style_t style_status_alert;
    static lv_style_t style_glow;
    static lv_style_t style_tile;
    static lv_style_t style_tile_pressed;
    static lv_style_t style_icon_light;
    static lv_style_t style_icon_accent;
    static lv_style_t style_tile_gradient;
    static lv_style_t style_tile_gradient_pressed;
    static lv_style_t style_tile_shadow;
    static lv_style_t style_tile_shadow_pressed;
    static lv_style_t style_tile_ring;
    static lv_style_t style_tile_ring_pressed;
    static lv_style_t style_tile_rotated;
    static lv_style_t style_tile_rotated_pressed;

    static bool style_inited = false;

    if (!style_inited) {
        static const lv_style_prop_t style_tile_trans_props[] = {LV_STYLE_TRANSLATE_Y, LV_STYLE_TRANSFORM_WIDTH, LV_STYLE_TRANSFORM_HEIGHT, LV_STYLE_TRANSFORM_ROTATION, LV_STYLE_OUTLINE_PAD, LV_STYLE_SHADOW_OFFSET_Y, LV_STYLE_SHADOW_WIDTH, 0};
        static lv_style_transition_dsc_t style_tile_trans_dsc;
        static const lv_style_prop_t style_tile_pressed_trans_props[] = {LV_STYLE_TRANSLATE_Y, LV_STYLE_TRANSFORM_WIDTH, LV_STYLE_TRANSFORM_HEIGHT, LV_STYLE_TRANSFORM_ROTATION, LV_STYLE_OUTLINE_PAD, LV_STYLE_SHADOW_OFFSET_Y, LV_STYLE_SHADOW_WIDTH, 0};
        static lv_style_transition_dsc_t style_tile_pressed_trans_dsc;


        /*Init all styles*/
        lv_style_init(&style_status_ok);
        lv_style_init(&style_status_alert);
        lv_style_init(&style_glow);
        lv_style_init(&style_tile);
        lv_style_init(&style_tile_pressed);
        lv_style_init(&style_icon_light);
        lv_style_init(&style_icon_accent);
        lv_style_init(&style_tile_gradient);
        lv_style_init(&style_tile_gradient_pressed);
        lv_style_init(&style_tile_shadow);
        lv_style_init(&style_tile_shadow_pressed);
        lv_style_init(&style_tile_ring);
        lv_style_init(&style_tile_ring_pressed);
        lv_style_init(&style_tile_rotated);
        lv_style_init(&style_tile_rotated_pressed);

        lv_style_set_bg_color(&style_status_ok, COLOR_OK_SOFT);
        lv_style_set_bg_opa(&style_status_ok, (255 * 100 / 100));
        lv_style_set_text_color(&style_status_ok, COLOR_OK);
        lv_style_set_radius(&style_status_ok, RADIUS_MD);
        lv_style_set_pad_all(&style_status_ok, 12);
        lv_style_set_border_width(&style_status_ok, 0);
        lv_style_set_text_font(&style_status_ok, font_body);
        lv_style_set_bg_color(&style_status_alert, COLOR_ALERT_SOFT);
        lv_style_set_text_color(&style_status_alert, COLOR_ALERT);
        lv_style_set_arc_width(&style_glow, 12);
        lv_style_set_arc_color(&style_glow, COLOR_ACCENT);
        lv_style_set_drop_shadow_radius(&style_glow, 16);
        lv_style_set_drop_shadow_color(&style_glow, lv_color_hex(0x8200ff));
        lv_style_set_drop_shadow_opa(&style_glow, (255 * 100 / 100));
        lv_style_set_width(&style_tile, 52);
        lv_style_set_height(&style_tile, 52);
        lv_style_set_radius(&style_tile, 14);
        lv_style_set_border_width(&style_tile, 0);
        lv_style_set_pad_all(&style_tile, 0);
        lv_style_set_bg_opa(&style_tile, (255 * 100 / 100));
        lv_style_set_transform_pivot_x(&style_tile, lv_pct(50));
        lv_style_set_transform_pivot_y(&style_tile, lv_pct(50));
        lv_style_transition_dsc_init(&style_tile_trans_dsc, style_tile_trans_props, lv_anim_path_overshoot, 300, 0, NULL);
        lv_style_set_transition(&style_tile, &style_tile_trans_dsc);
        lv_style_transition_dsc_init(&style_tile_pressed_trans_dsc, style_tile_pressed_trans_props, lv_anim_path_ease_out, 150, 0, NULL);
        lv_style_set_transition(&style_tile_pressed, &style_tile_pressed_trans_dsc);
        lv_style_set_image_recolor(&style_icon_light, lv_color_hex(0xffffff));
        lv_style_set_image_recolor_opa(&style_icon_light, (255 * 100 / 100));
        lv_style_set_image_recolor(&style_icon_accent, COLOR_ACCENT);
        lv_style_set_image_recolor_opa(&style_icon_accent, (255 * 100 / 100));
        lv_style_set_bg_color(&style_tile_gradient, COLOR_ACCENT);
        lv_style_set_bg_grad_color(&style_tile_gradient, lv_color_hex(0xEC4899));
        lv_style_set_bg_grad_dir(&style_tile_gradient, LV_GRAD_DIR_VER);
        lv_style_set_transform_width(&style_tile_gradient_pressed, 6);
        lv_style_set_transform_height(&style_tile_gradient_pressed, 6);
        lv_style_set_bg_color(&style_tile_shadow, lv_color_hex(0xffffff));
        lv_style_set_shadow_width(&style_tile_shadow, 20);
        lv_style_set_shadow_offset_y(&style_tile_shadow, 6);
        lv_style_set_shadow_color(&style_tile_shadow, COLOR_ACCENT);
        lv_style_set_shadow_opa(&style_tile_shadow, (255 * 50 / 100));
        lv_style_set_translate_y(&style_tile_shadow_pressed, 5);
        lv_style_set_shadow_offset_y(&style_tile_shadow_pressed, 1);
        lv_style_set_shadow_width(&style_tile_shadow_pressed, 6);
        lv_style_set_bg_color(&style_tile_ring, COLOR_ACCENT_SOFT);
        lv_style_set_radius(&style_tile_ring, 999);
        lv_style_set_outline_width(&style_tile_ring, 2);
        lv_style_set_outline_pad(&style_tile_ring, 3);
        lv_style_set_outline_color(&style_tile_ring, COLOR_ACCENT);
        lv_style_set_outline_pad(&style_tile_ring_pressed, 10);
        lv_style_set_bg_color(&style_tile_rotated, lv_color_hex(0xEC4899));
        lv_style_set_transform_rotation(&style_tile_rotated, 150);
        lv_style_set_transform_rotation(&style_tile_rotated_pressed, 600);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if TUTORIAL_CHECK_COMPILE_TARGET(TUTORIAL_TARGET_ALL)
    if (tutorial_check_target(TUTORIAL_TARGET_ALL)) {
        lv_obj_t * page_0 = page_create(parent, index, "Styles", "States, conditions, shadows and gradients.");
        lv_obj_set_name_static(page_0, "page_styles_#");

        lv_obj_t * card_0 = card_create(page_0, "States: default, pressed, checked and disabled");
        lv_obj_t * lv_obj_0 = lv_obj_create(card_0);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW_WRAP);
        lv_obj_set_style_bg_opa(lv_obj_0, 0, 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_gap(lv_obj_0, SPACE_SM, 0);
        lv_obj_set_overflow_visible(lv_obj_0, true);
        lv_obj_set_ext_draw_size(lv_obj_0, 8);
        lv_obj_t * lv_button_0 = lv_button_create(lv_obj_0);
        lv_obj_add_style(lv_button_0, &style_button, 0);
        lv_obj_add_style(lv_button_0, &style_button_pressed, LV_STATE_PRESSED);
        lv_obj_t * lv_label_0 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_0, "Press me");

        lv_obj_t * lv_button_1 = lv_button_create(lv_obj_0);
        lv_obj_set_checkable(lv_button_1, true);
        lv_obj_add_style(lv_button_1, &style_button, 0);
        lv_obj_add_style(lv_button_1, &style_outline, 0);
        lv_obj_add_style(lv_button_1, &style_outline_checked, LV_STATE_CHECKED);
        lv_obj_t * lv_label_1 = lv_label_create(lv_button_1);
        lv_label_set_text(lv_label_1, "Toggle me");

        lv_obj_t * lv_button_2 = lv_button_create(lv_obj_0);
        lv_obj_set_disabled(lv_button_2, true);
        lv_obj_add_style(lv_button_2, &style_button, 0);
        lv_obj_t * lv_label_2 = lv_label_create(lv_button_2);
        lv_label_set_text(lv_label_2, "Disabled");

        lv_obj_t * card_1 = card_create(page_0, "Conditional style");
        lv_obj_t * lv_obj_1 = lv_obj_create(card_1);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_bg_opa(lv_obj_1, 0, 0);
        lv_obj_set_style_border_width(lv_obj_1, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_1, 0, 0);
        lv_obj_set_style_pad_column(lv_obj_1, SPACE_MD, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_1, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_t * switch_alert = lv_switch_create(lv_obj_1);
        lv_obj_set_name(switch_alert, "switch_alert");
        lv_obj_bind_checked(switch_alert, subject_alert);
        lv_obj_add_style(switch_alert, &style_accent, LV_PART_INDICATOR | LV_STATE_CHECKED);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_1);
        lv_obj_set_flex_grow(lv_label_3, 1);
        lv_subject_add_observer_obj(subject_alert, page_styles_lv_label_3_text_binding_cb, lv_label_3, NULL);
        lv_obj_add_style(lv_label_3, &style_status_ok, 0);
        lv_obj_add_style(lv_label_3, &style_status_alert, 0);
        page_styles_style_status_alert_ref = &style_status_alert;
        lv_subject_add_observer_obj(subject_alert, page_styles_lv_label_3_style_enabled_cb, lv_label_3, NULL);

        lv_obj_t * card_2 = card_create(page_0, "Shadows, gradients and transforms");
        lv_obj_t * lv_obj_2 = lv_obj_create(card_2);
        lv_obj_set_width(lv_obj_2, lv_pct(100));
        lv_obj_set_height(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_bg_opa(lv_obj_2, 0, 0);
        lv_obj_set_style_border_width(lv_obj_2, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_2, 0, 0);
        lv_obj_set_style_flex_main_place(lv_obj_2, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_2, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_overflow_visible(lv_obj_2, true);
        lv_obj_set_ext_draw_size(lv_obj_2, 24);
        lv_obj_t * lv_arc_0 = lv_arc_create(lv_obj_2);
        lv_obj_set_width(lv_arc_0, 80);
        lv_obj_set_height(lv_arc_0, 80);
        lv_arc_bind_value(lv_arc_0, subject_volume);
        lv_obj_set_style_arc_width(lv_arc_0, 12, 0);
        lv_obj_set_ext_draw_size(lv_arc_0, 24);
        lv_obj_add_style(lv_arc_0, &style_glow, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_0, &style_accent, LV_PART_KNOB);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_2);
        lv_obj_add_style(lv_obj_3, &style_tile, 0);
        lv_obj_add_style(lv_obj_3, &style_tile_gradient, 0);
        lv_obj_add_style(lv_obj_3, &style_tile_pressed, LV_STATE_PRESSED);
        lv_obj_add_style(lv_obj_3, &style_tile_gradient_pressed, LV_STATE_PRESSED);
        lv_obj_t * lv_image_0 = lv_image_create(lv_obj_3);
        lv_image_set_src(lv_image_0, icon_star);
        lv_obj_set_align(lv_image_0, LV_ALIGN_CENTER);
        lv_obj_add_style(lv_image_0, &style_icon_light, 0);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_2);
        lv_obj_add_style(lv_obj_4, &style_tile, 0);
        lv_obj_add_style(lv_obj_4, &style_tile_shadow, 0);
        lv_obj_add_style(lv_obj_4, &style_tile_pressed, LV_STATE_PRESSED);
        lv_obj_add_style(lv_obj_4, &style_tile_shadow_pressed, LV_STATE_PRESSED);
        lv_obj_t * lv_image_1 = lv_image_create(lv_obj_4);
        lv_image_set_src(lv_image_1, icon_volume);
        lv_obj_set_align(lv_image_1, LV_ALIGN_CENTER);
        lv_obj_add_style(lv_image_1, &style_icon_accent, 0);

        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_2);
        lv_obj_add_style(lv_obj_5, &style_tile, 0);
        lv_obj_add_style(lv_obj_5, &style_tile_rotated, 0);
        lv_obj_add_style(lv_obj_5, &style_tile_pressed, LV_STATE_PRESSED);
        lv_obj_add_style(lv_obj_5, &style_tile_rotated_pressed, LV_STATE_PRESSED);
        lv_obj_t * lv_image_2 = lv_image_create(lv_obj_5);
        lv_image_set_src(lv_image_2, icon_play);
        lv_obj_set_align(lv_image_2, LV_ALIGN_CENTER);
        lv_obj_add_style(lv_image_2, &style_icon_light, 0);

        lv_obj_t * lv_obj_6 = lv_obj_create(lv_obj_2);
        lv_obj_add_style(lv_obj_6, &style_tile, 0);
        lv_obj_add_style(lv_obj_6, &style_tile_ring, 0);
        lv_obj_add_style(lv_obj_6, &style_tile_pressed, LV_STATE_PRESSED);
        lv_obj_add_style(lv_obj_6, &style_tile_ring_pressed, LV_STATE_PRESSED);
        lv_obj_t * lv_image_3 = lv_image_create(lv_obj_6);
        lv_image_set_src(lv_image_3, icon_globe);
        lv_obj_set_align(lv_image_3, LV_ALIGN_CENTER);
        lv_obj_add_style(lv_image_3, &style_icon_accent, 0);

        the_root = page_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void page_styles_lv_label_3_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_int(subject_alert) == 1 ? "Alarm is on" : "Everything is fine");
}

static void page_styles_lv_label_3_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, page_styles_style_status_alert_ref, 0, lv_subject_get_int(subject_alert) == 1);
}

