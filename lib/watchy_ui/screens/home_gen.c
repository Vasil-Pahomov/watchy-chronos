/**
 * @file home_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "home_gen.h"
#include "../watchy_ui.h"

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

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * home_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_main;
    static lv_style_t style_cont;

    static bool style_inited = false;

    if (!style_inited) {
        lv_style_init(&style_main);
        lv_style_set_bg_color(&style_main, lv_color_hex(0xffffff));
        lv_style_set_text_color(&style_main, lv_color_hex(0x000000));
        lv_style_set_text_font(&style_main, NS_Regular_16);
        lv_style_set_pad_all(&style_main, 5);

        lv_style_init(&style_cont);
        lv_style_set_width(&style_cont, LV_SIZE_CONTENT);
        lv_style_set_pad_all(&style_cont, 0);
        lv_style_set_pad_column(&style_cont, 5);
        lv_style_set_height(&style_cont, LV_SIZE_CONTENT);
        lv_style_set_border_width(&style_cont, 0);
        lv_style_set_bg_opa(&style_cont, 0);
        lv_style_set_radius(&style_cont, 0);
        lv_style_set_layout(&style_cont, LV_LAYOUT_FLEX);
        lv_style_set_text_align(&style_cont, LV_TEXT_ALIGN_CENTER);
        lv_style_set_flex_main_place(&style_cont, LV_FLEX_ALIGN_CENTER);
        lv_style_set_flex_cross_place(&style_cont, LV_FLEX_ALIGN_CENTER);

        style_inited = true;
    }

    lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
    lv_obj_set_name_static(lv_obj_0, "home_#");

    lv_obj_add_style(lv_obj_0, &style_main, 0);

    /* Bluetooth indicator - top left */
    lv_obj_t * bluetooth_0 = bluetooth_create(lv_obj_0);
    lv_obj_set_align(bluetooth_0, LV_ALIGN_TOP_LEFT);

    /* Battery - top right: percentage + bottom-up fill indicator.
     * The bar value is updated from DisplayModule::update() by its name. */
    lv_obj_t * cont_batt = lv_obj_create(lv_obj_0);
    lv_obj_remove_style_all(cont_batt);
    lv_obj_set_size(cont_batt, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_align(cont_batt, LV_ALIGN_TOP_RIGHT);
    lv_obj_set_flex_flow(cont_batt, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(cont_batt, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(cont_batt, 4, 0);

    lv_obj_t * lbl_batt = lv_label_create(cont_batt);
    lv_label_bind_text(lbl_batt, &subject_battery, "%d%%");
    lv_obj_set_style_text_font(lbl_batt, NS_Regular_16, 0);

    lv_obj_t * batt_wrap = lv_obj_create(cont_batt);
    lv_obj_remove_style_all(batt_wrap);
    lv_obj_set_size(batt_wrap, 15, 25);

    lv_obj_t * batt_nub = lv_obj_create(batt_wrap);
    lv_obj_remove_style_all(batt_nub);
    lv_obj_set_size(batt_nub, 7, 3);
    lv_obj_set_align(batt_nub, LV_ALIGN_TOP_MID);
    lv_obj_set_style_bg_color(batt_nub, lv_color_hex(0x000000), 0);
    lv_obj_set_style_bg_opa(batt_nub, LV_OPA_COVER, 0);

    lv_obj_t * batt_bar = lv_bar_create(batt_wrap);
    lv_obj_set_name(batt_bar, "batt_bar");
    lv_obj_set_size(batt_bar, 15, 22);
    lv_obj_set_align(batt_bar, LV_ALIGN_BOTTOM_MID);
    lv_bar_set_range(batt_bar, 0, 100);
    lv_bar_set_value(batt_bar, 50, LV_ANIM_OFF);
    lv_obj_set_style_border_width(batt_bar, 2, LV_PART_MAIN);
    lv_obj_set_style_border_color(batt_bar, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_radius(batt_bar, 2, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(batt_bar, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_pad_all(batt_bar, 2, LV_PART_MAIN);
    lv_obj_set_style_bg_color(batt_bar, lv_color_hex(0x000000), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(batt_bar, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_obj_set_style_radius(batt_bar, 0, LV_PART_INDICATOR);

    /* Navigation arrow - only visible while navigating */
    lv_obj_t * lv_image_0 = lv_image_create(lv_obj_0);
    lv_image_set_src(lv_image_0, ic_nav);
    lv_obj_set_align(lv_image_0, LV_ALIGN_TOP_MID);
    lv_obj_bind_flag_if_not_eq(lv_image_0, &subject_navigation, LV_OBJ_FLAG_HIDDEN, 1);

    /* Date (weekday - day - month) - above the time */
    lv_obj_t * lv_label_date = lv_label_create(lv_obj_0);
    lv_label_bind_text(lv_label_date, &subject_date, NULL);
    lv_obj_set_style_text_font(lv_label_date, NS_Bold_30, 0);
    lv_obj_set_align(lv_label_date, LV_ALIGN_TOP_MID);
    lv_obj_set_y(lv_label_date, 40);

    /* Time - large, centered between the date and the bottom row */
    lv_obj_t * lv_label_time = lv_label_create(lv_obj_0);
    lv_label_bind_text(lv_label_time, &subject_time, NULL);
    lv_obj_set_style_text_font(lv_label_time, NS_Bold_72, 0);
    lv_obj_set_align(lv_label_time, LV_ALIGN_CENTER);
    lv_obj_set_y(lv_label_time, 17);

    /* Steps - bottom left (number only) */
    lv_obj_t * lbl_steps = lv_label_create(lv_obj_0);
    lv_label_bind_text(lbl_steps, &subject_steps, "%d");
    lv_obj_set_style_text_font(lbl_steps, NS_Regular_30, 0);
    lv_obj_set_align(lbl_steps, LV_ALIGN_BOTTOM_LEFT);

    /* Weather - bottom right: icon left of temperature, aligned with steps */
    lv_obj_t * cont_weather = lv_obj_create(lv_obj_0);
    lv_obj_remove_style_all(cont_weather);
    lv_obj_set_size(cont_weather, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_align(cont_weather, LV_ALIGN_BOTTOM_RIGHT);
    lv_obj_set_flex_flow(cont_weather, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(cont_weather, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(cont_weather, 4, 0);
    lv_obj_t * h_icon = lv_image_create(cont_weather);
    lv_obj_set_name(h_icon, "h_icon");
    lv_image_set_src(h_icon, ic_sun_cloud);
    lv_obj_t * lbl_temp = lv_label_create(cont_weather);
    lv_label_bind_text(lbl_temp, &subject_temperature, "%d\xc2\xb0");
    lv_obj_set_style_text_font(lbl_temp, NS_Regular_30, 0);

    LV_TRACE_OBJ_CREATE("finished");

    return lv_obj_0;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

