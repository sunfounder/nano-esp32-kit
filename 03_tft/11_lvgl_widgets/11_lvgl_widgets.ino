/*
  11 LVGL Widgets
  A control panel that drives real parts: the light sensor feeds the chart, the slider sets
  the LED's brightness, and the switch turns it on and off.

  Wiring
    LED             : D2 -> 220 ohm -> anode, cathode -> GND
    phototransistor : short leg -> 3V3, long leg -> A2 and to the 5.1 kohm resistor -> GND
                      (A0 and A1 belong to the panel, so the sensor sits on A2)

  The panel has no touchscreen, so the widgets are driven by the board's own BOOT button: a
  short press steps the slider by 20, a long press flips the switch. The slider and the switch
  have LVGL event callbacks of their own, and those callbacks are what touch the LED - the
  same handler would run if the panel ever gained touch.

  The panel itself is part of the expansion board: nothing is wired to it, and the board
  support library brings it up.

  Libraries
    SunFounder_NanoESP32_Extension  (Library Manager) - the panel, camera and card slot
    lvgl 9.x                        (Library Manager) - the widget toolkit
    lv_conf.h: copy lv_conf_template.h from the lvgl library into the lvgl library folder as
    lv_conf.h, change its first #if 0 to #if 1, and keep LV_COLOR_DEPTH 16.

  Memory: the draw buffer is 320 x 60 pixels of RGB565, about 38 KB, allocated in PSRAM. It is
  a strip of the screen rather than a whole frame: LVGL renders the widgets that changed and
  flushes them rectangle by rectangle.

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/
#include <lvgl.h>
#include <SunFounder_NanoESP32_Extension.h>

SNE_Ext ext;

#define LV_BUF_LINES 60
static uint8_t *lvBuf = nullptr;

const uint8_t LED_PIN   = D2;       // the LED and its 220 ohm resistor
const uint8_t LIGHT_PIN = A2;       // the phototransistor divider

static lv_obj_t *label = nullptr;
static lv_obj_t *slider = nullptr;
static lv_obj_t *sw = nullptr;
static lv_obj_t *bar = nullptr;
static lv_obj_t *chart = nullptr;
static lv_chart_series_t *series = nullptr;
static lv_obj_t *btn = nullptr;

void flushScreen(lv_display_t *disp, const lv_area_t *area, uint8_t *pixels) {
  const int w = area->x2 - area->x1 + 1;
  const int h = area->y2 - area->y1 + 1;
  ext.display.drawRgb565(reinterpret_cast<const uint16_t *>(pixels), w, h, area->x1, area->y1);
  lv_display_flush_ready(disp);
}

int lightPercent() {
  return constrain(map(analogRead(LIGHT_PIN), 0, 4095, 0, 100), 0, 100);
}

void applyLed() {                    // the LED is on only while the switch says so
  const bool on = lv_obj_has_state(sw, LV_STATE_CHECKED);
  const int32_t v = lv_slider_get_value(slider);
  analogWrite(LED_PIN, on ? (int)(v * 255 / 100) : 0);
}

void onSlider(lv_event_t *e) {       // the slider moved: the bar mirrors it and the LED follows
  lv_bar_set_value(bar, lv_slider_get_value(slider), LV_ANIM_ON);
  applyLed();
}

void onSwitch(lv_event_t *e) {
  applyLed();
}

void onButton(lv_event_t *e) {       // needs a touchscreen; kept so the handler is in place
  if (lv_obj_has_state(sw, LV_STATE_CHECKED)) lv_obj_remove_state(sw, LV_STATE_CHECKED);
  else lv_obj_add_state(sw, LV_STATE_CHECKED);
  applyLed();
}

void toggleSwitch() {
  if (lv_obj_has_state(sw, LV_STATE_CHECKED)) lv_obj_remove_state(sw, LV_STATE_CHECKED);
  else lv_obj_add_state(sw, LV_STATE_CHECKED);
  applyLed();
  Serial.printf("switch %s\n", lv_obj_has_state(sw, LV_STATE_CHECKED) ? "on" : "off");
}

void stepSlider() {
  int32_t v = lv_slider_get_value(slider) + 20;
  if (v > 100) v = 0;
  lv_slider_set_value(slider, v, LV_ANIM_ON);
  lv_bar_set_value(bar, v, LV_ANIM_ON);   // a value set by code sends no event of its own
  applyLed();
  Serial.printf("slider %ld\n", (long)v);
}

void onChartTick(lv_timer_t *t) {
  const int percent = lightPercent();
  lv_chart_set_next_value(chart, series, percent);
  lv_label_set_text_fmt(label, "Light %d %%   slider %d", percent, (int)lv_slider_get_value(slider));
}

void buildScreen() {
  lv_obj_set_style_bg_color(lv_screen_active(), lv_color_hex(0x101820), 0);
  lv_obj_set_style_text_color(lv_screen_active(), lv_color_white(), 0);

  label = lv_label_create(lv_screen_active());
  lv_label_set_text(label, "Light -- %   slider 0");
  lv_obj_align(label, LV_ALIGN_TOP_MID, 0, 4);

  btn = lv_button_create(lv_screen_active());
  lv_obj_set_size(btn, 100, 34);
  lv_obj_align(btn, LV_ALIGN_TOP_LEFT, 10, 34);
  lv_obj_t *btnLabel = lv_label_create(btn);
  lv_label_set_text(btnLabel, "Button");
  lv_obj_center(btnLabel);
  lv_obj_add_event_cb(btn, onButton, LV_EVENT_CLICKED, nullptr);

  slider = lv_slider_create(lv_screen_active());
  lv_obj_set_width(slider, 150);
  lv_slider_set_range(slider, 0, 100);
  lv_obj_align(slider, LV_ALIGN_TOP_RIGHT, -12, 44);
  lv_obj_add_event_cb(slider, onSlider, LV_EVENT_VALUE_CHANGED, nullptr);

  sw = lv_switch_create(lv_screen_active());
  lv_obj_align(sw, LV_ALIGN_TOP_LEFT, 12, 78);
  lv_obj_add_event_cb(sw, onSwitch, LV_EVENT_VALUE_CHANGED, nullptr);

  bar = lv_bar_create(lv_screen_active());
  lv_obj_set_size(bar, 150, 14);
  lv_obj_align(bar, LV_ALIGN_TOP_RIGHT, -12, 82);

  chart = lv_chart_create(lv_screen_active());
  lv_obj_set_size(chart, 300, 118);
  lv_obj_align(chart, LV_ALIGN_BOTTOM_MID, 0, -6);
  lv_chart_set_type(chart, LV_CHART_TYPE_LINE);
  lv_chart_set_range(chart, LV_CHART_AXIS_PRIMARY_Y, 0, 100);
  lv_chart_set_point_count(chart, 24);
  series = lv_chart_add_series(chart, lv_palette_main(LV_PALETTE_CYAN), LV_CHART_AXIS_PRIMARY_Y);

  lv_timer_create(onChartTick, 400, nullptr);
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("LVGL Widgets");
  ext.display.begin(1);            // landscape, 320 x 240; the library sets bus, speed, colours

  pinMode(LED_PIN, OUTPUT);
  pinMode(LIGHT_PIN, INPUT);
  analogWrite(LED_PIN, 0);

  lv_init();
  lv_tick_set_cb([]() -> uint32_t { return millis(); });

  const size_t px = ext.display.width() * LV_BUF_LINES;
  lvBuf = (uint8_t *)ps_malloc(px * 2);
  if (!lvBuf) {
    Serial.println("LVGL buffer alloc failed");
    return;
  }

  lv_display_t *disp = lv_display_create(ext.display.width(), ext.display.height());
  lv_display_set_color_format(disp, LV_COLOR_FORMAT_RGB565);
  lv_display_set_buffers(disp, lvBuf, nullptr, px * 2, LV_DISPLAY_RENDER_MODE_PARTIAL);
  lv_display_set_flush_cb(disp, flushScreen);

  buildScreen();

  pinMode(SNE_BUTTON_BOOT, INPUT_PULLUP);
  Serial.println("widgets ready");
}

void loop() {
  static bool last = false;
  static uint32_t downAt = 0;
  const bool pressed = (digitalRead(SNE_BUTTON_BOOT) == LOW);

  if (pressed && !last) downAt = millis();
  if (!pressed && last) {
    if (millis() - downAt > 600) toggleSwitch();   // a long press flips the switch
    else                         stepSlider();     // a tap steps the slider
  }
  last = pressed;

  lv_timer_handler();
  delay(5);
}
