/**
 * @file page_layouts_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "page_layouts_gen.h"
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

static void page_layouts_lv_label_7_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void page_layouts_lv_label_9_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * page_layouts_create(lv_obj_t * parent, int32_t index)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_row;
    static lv_style_t style_chip;
    static lv_style_t style_chip_grow;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_row);
        lv_style_init(&style_chip);
        lv_style_init(&style_chip_grow);

        lv_style_set_bg_opa(&style_row, 0);
        lv_style_set_border_width(&style_row, 0);
        lv_style_set_pad_all(&style_row, 0);
        lv_style_set_pad_column(&style_row, SPACE_SM);
        lv_style_set_bg_color(&style_chip, COLOR_ACCENT_SOFT);
        lv_style_set_bg_opa(&style_chip, (255 * 100 / 100));
        lv_style_set_text_color(&style_chip, COLOR_ACCENT);
        lv_style_set_radius(&style_chip, RADIUS_MD);
        lv_style_set_pad_hor(&style_chip, 12);
        lv_style_set_pad_ver(&style_chip, 6);
        lv_style_set_text_font(&style_chip, font_body);
        lv_style_set_bg_color(&style_chip_grow, COLOR_ACCENT);
        lv_style_set_text_color(&style_chip_grow, lv_color_hex(0xffffff));
        lv_style_set_text_align(&style_chip_grow, LV_TEXT_ALIGN_CENTER);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if TUTORIAL_CHECK_COMPILE_TARGET(TUTORIAL_TARGET_ALL)
    if (tutorial_check_target(TUTORIAL_TARGET_ALL)) {
        lv_obj_t * page_0 = page_create(parent, index, "Layouts", "Flex places the children in a row or a column. Grid places them in cells.");
        lv_obj_set_name_static(page_0, "page_layouts_#");

        lv_obj_t * card_0 = card_create(page_0, "Flex with space_between");
        lv_obj_t * lv_obj_0 = lv_obj_create(card_0);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_add_style(lv_obj_0, &style_row, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, "One");
        lv_obj_add_style(lv_label_0, &style_chip, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_1, "Two");
        lv_obj_add_style(lv_label_1, &style_chip, 0);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_2, "Three");
        lv_obj_add_style(lv_label_2, &style_chip, 0);

        lv_obj_t * card_1 = card_create(page_0, "Flex with flex_grow");
        lv_obj_t * lv_obj_1 = lv_obj_create(card_1);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW);
        lv_obj_add_style(lv_obj_1, &style_row, 0);
        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_3, "Fixed");
        lv_obj_add_style(lv_label_3, &style_chip, 0);

        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_4, "flex_grow=1");
        lv_obj_set_flex_grow(lv_label_4, 1);
        lv_obj_add_style(lv_label_4, &style_chip, 0);
        lv_obj_add_style(lv_label_4, &style_chip_grow, 0);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_5, "Fixed");
        lv_obj_add_style(lv_label_5, &style_chip, 0);

        lv_obj_t * card_2 = card_create(page_0, "Grid with content, 1fr and 56 px columns");
        lv_obj_t * lv_obj_2 = lv_obj_create(card_2);
        lv_obj_set_width(lv_obj_2, lv_pct(100));
        lv_obj_set_height(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_style_layout(lv_obj_2, LV_LAYOUT_GRID, 0);
        static const int32_t lv_obj_2_style_grid_column_dsc_array_0[] = {LV_GRID_CONTENT, LV_GRID_FR(1), 56, LV_GRID_TEMPLATE_LAST};
        lv_obj_set_style_grid_column_dsc_array(lv_obj_2, lv_obj_2_style_grid_column_dsc_array_0, 0);
        static const int32_t lv_obj_2_style_grid_row_dsc_array_0[] = {LV_GRID_CONTENT, LV_GRID_CONTENT, LV_GRID_TEMPLATE_LAST};
        lv_obj_set_style_grid_row_dsc_array(lv_obj_2, lv_obj_2_style_grid_row_dsc_array_0, 0);
        lv_obj_set_style_pad_row(lv_obj_2, 12, 0);
        lv_obj_set_style_pad_column(lv_obj_2, SPACE_MD, 0);
        lv_obj_add_style(lv_obj_2, &style_row, 0);
        lv_obj_t * lv_label_6 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_6, "Volume");
        lv_obj_set_style_grid_cell_column_pos(lv_label_6, 0, 0);
        lv_obj_set_style_grid_cell_row_pos(lv_label_6, 0, 0);
        lv_obj_add_style(lv_label_6, &style_body, 0);

        lv_obj_t * lv_bar_0 = lv_bar_create(lv_obj_2);
        lv_bar_bind_value(lv_bar_0, subject_volume);
        lv_obj_set_style_grid_cell_column_pos(lv_bar_0, 1, 0);
        lv_obj_set_style_grid_cell_row_pos(lv_bar_0, 0, 0);
        lv_obj_set_style_grid_cell_x_align(lv_bar_0, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_y_align(lv_bar_0, LV_GRID_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_bar_0, &style_accent, LV_PART_INDICATOR);

        lv_obj_t * lv_label_7 = lv_label_create(lv_obj_2);
        lv_subject_add_observer_obj(subject_volume, page_layouts_lv_label_7_text_binding_cb, lv_label_7, NULL);
        lv_obj_set_style_grid_cell_column_pos(lv_label_7, 2, 0);
        lv_obj_set_style_grid_cell_row_pos(lv_label_7, 0, 0);
        lv_obj_set_style_grid_cell_x_align(lv_label_7, LV_GRID_ALIGN_END, 0);
        lv_obj_add_style(lv_label_7, &style_body, 0);

        lv_obj_t * lv_label_8 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_8, "Page");
        lv_obj_set_style_grid_cell_column_pos(lv_label_8, 0, 0);
        lv_obj_set_style_grid_cell_row_pos(lv_label_8, 1, 0);
        lv_obj_add_style(lv_label_8, &style_body, 0);

        lv_obj_t * lv_bar_1 = lv_bar_create(lv_obj_2);
        lv_bar_bind_value(lv_bar_1, subject_page);
        lv_bar_set_max_value(lv_bar_1, 7);
        lv_obj_set_style_grid_cell_column_pos(lv_bar_1, 1, 0);
        lv_obj_set_style_grid_cell_row_pos(lv_bar_1, 1, 0);
        lv_obj_set_style_grid_cell_x_align(lv_bar_1, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_y_align(lv_bar_1, LV_GRID_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_bar_1, &style_accent, LV_PART_INDICATOR);

        lv_obj_t * lv_label_9 = lv_label_create(lv_obj_2);
        lv_subject_add_observer_obj(subject_page, page_layouts_lv_label_9_text_binding_cb, lv_label_9, NULL);
        lv_obj_set_style_grid_cell_column_pos(lv_label_9, 2, 0);
        lv_obj_set_style_grid_cell_row_pos(lv_label_9, 1, 0);
        lv_obj_set_style_grid_cell_x_align(lv_label_9, LV_GRID_ALIGN_END, 0);
        lv_obj_add_style(lv_label_9, &style_body, 0);

        the_root = page_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void page_layouts_lv_label_7_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%d%s", (int)(lv_subject_get_int(subject_volume)), "%");
    lv_label_set_text(obj, eval_buf_1);
}

static void page_layouts_lv_label_9_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%d%s", (int)((lv_subject_get_int(subject_page) + 1)), " / 8");
    lv_label_set_text(obj, eval_buf_1);
}

