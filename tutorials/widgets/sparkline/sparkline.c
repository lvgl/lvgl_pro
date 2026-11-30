/**
 * @file sparkline.c
 * A line chart of the recent values of a subject.
 * It keeps a history buffer and draws itself, so it can't be a component.
 */

#include "sparkline_private_gen.h"
#include "../../tutorial.h"

static void sample_timer_cb(lv_timer_t * timer);
static void draw_line(lv_event_t * e);

void sparkline_constructor_hook(lv_obj_t * obj)
{
    sparkline_t * widget = (sparkline_t *)obj;
    widget->min_value = 0;
    widget->max_value = 100;
    widget->period = 100;
    widget->timer = lv_timer_create(sample_timer_cb, widget->period, obj);
}

void sparkline_destructor_hook(lv_obj_t * obj)
{
    sparkline_t * widget = (sparkline_t *)obj;
    lv_timer_delete(widget->timer);
}

void sparkline_event_hook(lv_event_t * e)
{
    if(lv_event_get_code(e) == LV_EVENT_DRAW_MAIN) draw_line(e);
}

void sparkline_bind_value(lv_obj_t * sparkline, lv_subject_t * bind_value)
{
    sparkline_t * widget = (sparkline_t *)sparkline;
    widget->bind_value = bind_value;

    /* Start with a flat line at the current value */
    int32_t v = lv_subject_get_int(bind_value);
    for(uint32_t i = 0; i < SPARKLINE_POINT_COUNT; i++) widget->samples[i] = v;
    lv_obj_invalidate(sparkline);
}

void sparkline_set_min_value(lv_obj_t * sparkline, int32_t min_value)
{
    ((sparkline_t *)sparkline)->min_value = min_value;
    lv_obj_invalidate(sparkline);
}

void sparkline_set_max_value(lv_obj_t * sparkline, int32_t max_value)
{
    ((sparkline_t *)sparkline)->max_value = max_value;
    lv_obj_invalidate(sparkline);
}

void sparkline_set_period(lv_obj_t * sparkline, int32_t period)
{
    sparkline_t * widget = (sparkline_t *)sparkline;
    widget->period = period;
    lv_timer_set_period(widget->timer, period);
}

static void sample_timer_cb(lv_timer_t * timer)
{
    lv_obj_t * obj = lv_timer_get_user_data(timer);
    sparkline_t * widget = (sparkline_t *)obj;
    if(widget->bind_value == NULL) return;

    widget->samples[widget->head] = lv_subject_get_int(widget->bind_value);
    widget->head = (widget->head + 1) % SPARKLINE_POINT_COUNT;
    lv_obj_invalidate(obj);
}

static void draw_line(lv_event_t * e)
{
    lv_obj_t * obj = lv_event_get_current_target(e);
    sparkline_t * widget = (sparkline_t *)obj;
    int32_t range = LV_MAX(widget->max_value - widget->min_value, 1);

    lv_area_t a;
    lv_obj_get_content_coords(obj, &a);
    int32_t w = lv_area_get_width(&a);
    int32_t h = lv_area_get_height(&a);

    lv_draw_line_dsc_t dsc;
    lv_draw_line_dsc_init(&dsc);
    lv_obj_init_draw_line_dsc(obj, LV_PART_MAIN, &dsc);

    /* The oldest sample is at head, so walk the ring buffer from there */
    for(uint32_t i = 0; i < SPARKLINE_POINT_COUNT - 1; i++) {
        int32_t v1 = widget->samples[(widget->head + i) % SPARKLINE_POINT_COUNT];
        int32_t v2 = widget->samples[(widget->head + i + 1) % SPARKLINE_POINT_COUNT];
        dsc.p1.x = a.x1 + (w * i) / (SPARKLINE_POINT_COUNT - 1);
        dsc.p1.y = a.y2 - (h * (v1 - widget->min_value)) / range;
        dsc.p2.x = a.x1 + (w * (i + 1)) / (SPARKLINE_POINT_COUNT - 1);
        dsc.p2.y = a.y2 - (h * (v2 - widget->min_value)) / range;
        lv_draw_line(lv_event_get_layer(e), &dsc);
    }
}
