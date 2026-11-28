#include "ui_manager.h"

static lv_obj_t *tileview;
static lv_obj_t *shift_lights[9];
static lv_obj_t *gear_label;
static lv_obj_t *speed_label;
static lv_obj_t *tc_val, *abs_val, *bb_val;
static lv_obj_t *p2_pos;
static lv_obj_t *p2_laps;
static lv_obj_t *map_marker;
static lv_obj_t *map_area;
static lv_obj_t *p3_fuel_bar;
static lv_obj_t *p3_eng_temp_bar;
static lv_obj_t *p3_tires[4];

static void make_data_box(lv_obj_t* parent, const char* title, lv_color_t border_clr, int x_ofs, lv_obj_t** val_label) {
    lv_obj_t *card = lv_obj_create(parent);
    lv_obj_set_size(card, 100, 75);
    lv_obj_align(card, LV_ALIGN_BOTTOM_MID, x_ofs, -15);
    lv_obj_set_style_bg_opa(card, 0, 0);
    lv_obj_set_style_border_color(card, border_clr, 0);
    lv_obj_set_style_border_width(card, 2, 0);
    lv_obj_set_style_radius(card, 8, 0);
    lv_obj_clear_flag(card, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *lbl_title = lv_label_create(card);
    lv_label_set_text(lbl_title, title);
    lv_obj_set_style_text_font(lbl_title, &lv_font_montserrat_14, 0);
    lv_obj_align(lbl_title, LV_ALIGN_TOP_MID, 0, -5);
    
    *val_label = lv_label_create(card);
    lv_label_set_text(*val_label, "0");
    lv_obj_set_style_text_font(*val_label, &lv_font_montserrat_24, 0);
    lv_obj_align(*val_label, LV_ALIGN_BOTTOM_MID, 0, 5);
}

void setup_ui() {
    tileview = lv_tileview_create(lv_scr_act());
    lv_obj_set_style_bg_color(tileview, lv_color_hex(0x000000), 0);

    lv_obj_t *page1 = lv_tileview_add_tile(tileview, 0, 0, LV_DIR_HOR);
    lv_obj_t *page2 = lv_tileview_add_tile(tileview, 1, 0, LV_DIR_HOR);
    lv_obj_t *page3 = lv_tileview_add_tile(tileview, 2, 0, LV_DIR_HOR);

    for(int i = 0; i < 9; i++) {
        shift_lights[i] = lv_obj_create(page1);
        lv_obj_set_size(shift_lights[i], 32, 32);
        lv_obj_align(shift_lights[i], LV_ALIGN_TOP_MID, (i * 42) - 168, 25);
        lv_obj_set_style_radius(shift_lights[i], LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_bg_color(shift_lights[i], lv_color_hex(0x222222), 0);
        lv_obj_set_style_border_width(shift_lights[i], 2, 0);
        lv_obj_set_style_border_color(shift_lights[i], lv_color_hex(0x444444), 0);
    }

    gear_label = lv_label_create(page1);
    lv_obj_set_style_text_font(gear_label, &lv_font_montserrat_48, 0);
    lv_obj_align(gear_label, LV_ALIGN_CENTER, 0, -10);
    lv_label_set_text(gear_label, "N");

    speed_label = lv_label_create(page1);
    lv_obj_set_style_text_font(speed_label, &lv_font_montserrat_32, 0);
    lv_obj_align(speed_label, LV_ALIGN_CENTER, 0, 50);
    lv_label_set_text(speed_label, "0 KM/H");

    make_data_box(page1, "TC", lv_color_hex(0x00FFFF), -120, &tc_val);
    make_data_box(page1, "ABS", lv_color_hex(0xFFFF00), 0, &abs_val);
    make_data_box(page1, "BB", lv_color_hex(0xFF4500), 120, &bb_val);

    map_area = lv_obj_create(page2);
    lv_obj_set_size(map_area, 300, 200);
    lv_obj_align(map_area, LV_ALIGN_CENTER, 0, 10);
    lv_obj_set_style_bg_color(map_area, lv_color_hex(0x111111), 0);
    lv_obj_set_style_border_width(map_area, 1, 0);
    lv_obj_clear_flag(map_area, LV_OBJ_FLAG_SCROLLABLE);

    map_marker = lv_obj_create(map_area);
    lv_obj_set_size(map_marker, 12, 12);
    lv_obj_set_style_radius(map_marker, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(map_marker, lv_color_hex(0xFF0000), 0);

    p2_pos = lv_label_create(page2);
    lv_obj_set_style_text_font(p2_pos, &lv_font_montserrat_32, 0);
    lv_obj_align(p2_pos, LV_ALIGN_TOP_LEFT, 20, 20);
    lv_label_set_text(p2_pos, "P--");

    p2_laps = lv_label_create(page2);
    lv_obj_set_style_text_font(p2_laps, &lv_font_montserrat_32, 0);
    lv_obj_align(p2_laps, LV_ALIGN_TOP_RIGHT, -20, 20);
    lv_label_set_text(p2_laps, "L--");

    p3_fuel_bar = lv_bar_create(page3);
    lv_obj_set_size(p3_fuel_bar, 35, 180);
    lv_obj_align(p3_fuel_bar, LV_ALIGN_LEFT_MID, 40, 0);
    lv_obj_set_style_bg_color(p3_fuel_bar, lv_palette_main(LV_PALETTE_GREEN), LV_PART_INDICATOR);

    p3_eng_temp_bar = lv_bar_create(page3);
    lv_obj_set_size(p3_eng_temp_bar, 35, 180);
    lv_obj_align(p3_eng_temp_bar, LV_ALIGN_RIGHT_MID, -40, 0);
    lv_obj_set_style_bg_color(p3_eng_temp_bar, lv_palette_main(LV_PALETTE_RED), LV_PART_INDICATOR);

    int tire_x[] = {-65, 65, -65, 65};
    int tire_y[] = {-55, -55, 55, 55};
    for(int i = 0; i < 4; i++) {
        lv_obj_t *tire_rect = lv_obj_create(page3);
        lv_obj_set_size(tire_rect, 85, 65);
        lv_obj_align(tire_rect, LV_ALIGN_CENTER, tire_x[i], tire_y[i]);
        lv_obj_set_style_bg_color(tire_rect, lv_color_hex(0x222222), 0);
        lv_obj_clear_flag(tire_rect, LV_OBJ_FLAG_SCROLLABLE);
        p3_tires[i] = lv_label_create(tire_rect);
        lv_obj_center(p3_tires[i]);
        lv_label_set_text(p3_tires[i], "-- C");
    }
}

void ui_update_page1(int speed, int rpm, int max_rpm, const String &gear, const String &tc, const String &abs, const String &bb) {
    if (max_rpm > 0) {
        float pct = (float)rpm / (float)max_rpm;
        for(int i = 0; i < 9; i++) {
            if (pct >= ((i + 1) * 0.11)) {
                lv_color_t c = (i < 3) ? lv_palette_main(LV_PALETTE_GREEN) : 
                               (i < 6) ? lv_palette_main(LV_PALETTE_YELLOW) : 
                                         lv_palette_main(LV_PALETTE_RED);
                lv_obj_set_style_bg_color(shift_lights[i], c, 0);
                lv_obj_set_style_bg_opa(shift_lights[i], 255, 0);
            } else {
                lv_obj_set_style_bg_color(shift_lights[i], lv_color_hex(0x222222), 0);
                lv_obj_set_style_bg_opa(shift_lights[i], 150, 0);
            }
        }
    }
    lv_label_set_text(gear_label, gear.c_str());
    lv_label_set_text_fmt(speed_label, "%d KM/H", speed);
    lv_label_set_text(tc_val, tc.c_str());
    lv_label_set_text(abs_val, abs.c_str());
    lv_label_set_text(bb_val, bb.c_str());
}

void ui_update_page2(const String &pos, const String &laps, float carX, float carY) {
    lv_label_set_text_fmt(p2_pos, "P%s", pos.c_str());
    lv_label_set_text_fmt(p2_laps, "L%s", laps.c_str());
    lv_obj_set_pos(map_marker, (int)(carX * 280), (int)(carY * 180));
}

void ui_update_page3(int eng_temp, int fuel, int fl, int fr, int rl, int rr) {
    lv_bar_set_value(p3_fuel_bar, fuel, LV_ANIM_OFF);
    lv_bar_set_value(p3_eng_temp_bar, eng_temp, LV_ANIM_OFF);
    lv_label_set_text_fmt(p3_tires[0], "%d C", fl);
    lv_label_set_text_fmt(p3_tires[1], "%d C", fr);
    lv_label_set_text_fmt(p3_tires[2], "%d C", rl);
    lv_label_set_text_fmt(p3_tires[3], "%d C", rr);
}

#ifdef LVGL_SIMULATOR
void ui_sim_select_page(uint8_t page) {
    if (page > 2) page = 2;
    lv_obj_set_tile_id(tileview, page, 0, LV_ANIM_OFF);
    lv_refr_now(NULL);
}
#endif
