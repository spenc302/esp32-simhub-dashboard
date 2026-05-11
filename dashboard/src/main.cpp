#include <Arduino.h>
#include <WiFi.h>
#include <lvgl.h>
#define LGFX_USE_V1
#include <LovyanGFX.hpp>
#include "UI/ui_manager.h"

// --- Network Configuration ---
const char* ssid     = "wi-force2.4";
const char* password = "Sm141793";
WiFiServer server(10001);
WiFiClient client;

bool clientConnected = false;

// --- Display Driver Configuration ---
class LGFX : public lgfx::LGFX_Device {
    lgfx::Panel_ST7796  _panel_instance;
    lgfx::Bus_Parallel8 _bus_instance;
    lgfx::Light_PWM     _light_instance;
    lgfx::Touch_FT5x06  _touch_instance;

public:
    LGFX(void) {
        auto bus_cfg = _bus_instance.config();
        bus_cfg.port = 0;
        bus_cfg.freq_write = 40000000;
        bus_cfg.pin_wr = 47;
        bus_cfg.pin_rd = -1;
        bus_cfg.pin_rs = 0;
        bus_cfg.pin_d0 = 9;
        bus_cfg.pin_d1 = 46;
        bus_cfg.pin_d2 = 3;
        bus_cfg.pin_d3 = 8;
        bus_cfg.pin_d4 = 18;
        bus_cfg.pin_d5 = 17;
        bus_cfg.pin_d6 = 16;
        bus_cfg.pin_d7 = 15;
        _bus_instance.config(bus_cfg);
        _panel_instance.setBus(&_bus_instance);

        auto panel_cfg = _panel_instance.config();
        panel_cfg.pin_cs   = -1;
        panel_cfg.pin_rst  = 4;
        panel_cfg.panel_width  = 320;
        panel_cfg.panel_height = 480;
        panel_cfg.invert = true;
        _panel_instance.config(panel_cfg);

        auto light_cfg = _light_instance.config();
        light_cfg.pin_bl = 45;
        light_cfg.freq   = 44100;
        _light_instance.config(light_cfg);
        _panel_instance.setLight(&_light_instance);

        auto touch_cfg = _touch_instance.config();
        touch_cfg.pin_sda  = 6;
        touch_cfg.pin_scl  = 5;
        touch_cfg.pin_int  = 7;
        touch_cfg.i2c_addr = 0x38;
        _touch_instance.config(touch_cfg);
        _panel_instance.setTouch(&_touch_instance);

        setPanel(&_panel_instance);
    }
};

LGFX tft;

// --- LVGL Setup ---
static const uint32_t screenWidth  = 480;
static const uint32_t screenHeight = 320;
static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf[screenWidth * 30];

void my_disp_flush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p) {
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);
    tft.pushImageDMA(area->x1, area->y1, w, h, (uint16_t *)&color_p->full);
    lv_disp_flush_ready(disp);
}

void my_touchpad_read(lv_indev_drv_t *indev_driver, lv_indev_data_t *data) {
    uint16_t touchX, touchY;
    if (!tft.getTouch(&touchX, &touchY)) {
        data->state = LV_INDEV_STATE_REL;
    } else {
        data->state  = LV_INDEV_STATE_PR;
        data->point.x = touchX;
        data->point.y = touchY;
    }
}

// --- SimHub Data Parsing ---
static void parse_simhub(String data) {
    String v[20];
    int lastPos = 0;
    for (int i = 0; i < 20; i++) {
        int nextPos = data.indexOf(';', lastPos);
        v[i] = (nextPos < 0) ? data.substring(lastPos) : data.substring(lastPos, nextPos);
        if (nextPos < 0) break;
        lastPos = nextPos + 1;
    }

    ui_update_page1(v[0].toInt(), v[1].toInt(), v[2].toInt(), v[3], v[6], v[7], v[8]);
    ui_update_page2(v[4], v[5], 0.5f, 0.5f);
    ui_update_page3(v[9].toInt(), v[10].toInt(), v[11].toInt(), v[12].toInt(), v[13].toInt(), v[14].toInt());
}

// --- Setup ---
void setup() {
    Serial.begin(115200);

    // CRITICAL: Force Backlight High immediately
    pinMode(45, OUTPUT);
    digitalWrite(45, HIGH);

    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nWiFi Connected");
    Serial.println(WiFi.localIP());

    server.begin();

    tft.begin();
    tft.setRotation(1);
    lv_init();
    lv_disp_draw_buf_init(&draw_buf, buf, NULL, screenWidth * 30);

    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res  = screenWidth;
    disp_drv.ver_res  = screenHeight;
    disp_drv.flush_cb = my_disp_flush;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register(&disp_drv);

    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    indev_drv.type    = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = my_touchpad_read;
    lv_indev_drv_register(&indev_drv);

    setup_ui();
}

// --- Main Loop ---
void loop() {
    // Accept new connection only when none is active
    if (!clientConnected || !client.connected()) {
        if (clientConnected) {
            client.stop();
            clientConnected = false;
            Serial.println("Client disconnected");
        }
        WiFiClient newClient = server.available();
        if (newClient) {
            client = newClient;
            clientConnected = true;
            Serial.println("SimHub connected");
        }
    }

    if (clientConnected && client.connected() && client.available()) {
        String incoming = client.readStringUntil('\n');
        incoming.trim();

        Serial.print("RX: ");
        Serial.println(incoming); // helpful for debugging

        if (incoming.equalsIgnoreCase("hello")) {
            // *** KEY FIX: SimHub expects exactly "Hello SimHub" with \n only ***
            client.print("Hello SimHub\n");
            Serial.println("Handshake sent: Hello SimHub");
        }
        else if (incoming.length() > 5) {
            parse_simhub(incoming);
        }
    }

    lv_timer_handler();
    delay(5);
}