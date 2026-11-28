#pragma once
#include <Arduino.h>
#include <lvgl.h>

void setup_ui();

// Updated signatures to match the implementation in ui_manager.cpp
void ui_update_page1(int speed, int rpm, int max_rpm, const String &gear, const String &tc, const String &abs, const String &bb);
void ui_update_page2(const String &pos, const String &laps, float carX, float carY);
void ui_update_page3(int eng_temp, int fuel, int fl, int fr, int rl, int rr);

#ifdef LVGL_SIMULATOR
void ui_sim_select_page(uint8_t page);
#endif
