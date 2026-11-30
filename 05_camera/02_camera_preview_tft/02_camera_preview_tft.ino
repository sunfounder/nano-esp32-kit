/*
  Camera Preview on TFT
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  You will see yourself on the little screen, moving, a fraction of a second behind.


Upload tip: switch the expansion board OFF before uploading and ON again afterwards,
otherwise the transfer dies with LIBUSB_ERROR_PIPE.

  Board package : arduino:esp32 (2.0.18) + esp_new_jpeg library
  Libraries     : Adafruit GFX, Adafruit ST7735 and ST7789, esp_new_jpeg
*/
#include "camera_setup.h"
#include "panel.h"



void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Camera Preview on TFT");

  if (!cameraBegin()) {
    Serial.println("no camera - nothing to preview");
    while (true) delay(1000);
  }
  panelBegin();

  tft.setTextSize(2);
  tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
  tft.setCursor(10, 10);
  tft.print("starting...");
}

void loop() {
  camera_fb_t *frame = nullptr;
  if (!cameraGrab(&frame)) {
    delay(200);
    return;
  }

  // The frame is decoded or converted inside the header, then handed to this lambda,
  // which paints it in the middle of the panel.
  cameraShow(frame, [](uint16_t *pixels, int w, int h) {
    tft.drawRGBBitmap((tft.width() - w) / 2, (tft.height() - h) / 2, pixels, w, h);
    return true;
  });

  static unsigned long frames = 0, last = 0;
  frames++;
  if (millis() - last > 1000) {
    Serial.printf("%lu fps, frame %u bytes, %dx%d\n",
                  frames, (unsigned)frame->len, frame->width, frame->height);
    frames = 0;
    last = millis();
  }
  esp_camera_fb_return(frame);
}
