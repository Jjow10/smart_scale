#include "ui.h"

static lv_obj_t *weight_label;

static void update_weight_cb(lv_timer_t *timer)
{
    (void)timer;
    lv_label_set_text_fmt(weight_label, "%.1f g", stateGetWeight());
}

void SmartScale_BootAnim(void)
{
    lv_obj_t *scr = lv_scr_act();
    lv_obj_set_style_bg_color(scr, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);
    lv_obj_clear_flag(scr, LV_OBJ_FLAG_SCROLLABLE);

    /* Weight readout, centered */
    weight_label = lv_label_create(scr);
    lv_label_set_text_fmt(weight_label, "%.1f g", stateGetWeight());
    lv_obj_set_style_text_color(weight_label, lv_color_white(), 0);
    lv_obj_set_style_text_font(weight_label, &lv_font_montserrat_48, 0);
    lv_obj_set_style_text_align(weight_label, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_align(weight_label, LV_ALIGN_CENTER, 0, 0);

    lv_timer_create(update_weight_cb, 100, NULL);
}