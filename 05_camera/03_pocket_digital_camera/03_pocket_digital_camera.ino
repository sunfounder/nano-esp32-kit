/*
  Pocket Digital Camera
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  A viewfinder, a shutter and a card in one loop. Point, press BOOT, and the frame you
  were looking at is the file on the card.

  The shutter is the BOOT button, Arduino pin 15.

Upload tip: switch the expansion board OFF before uploading and ON again afterwards,
otherwise the transfer dies with LIBUSB_ERROR_PIPE.

  Board package : arduino:esp32 (2.0.18) + esp_new_jpeg library
  Libraries     : Adafruit GFX, Adafruit ST7735 and ST7789, esp_new_jpeg
*/
#include "camera_setup.h"
#include "panel.h"


#define SHUTTER  15      // BOOT button, Arduino pin 15


uint16_t photoNumber = 1;

void toast(const char *text, uint16_t colour) {
  tft.fillRect(0, 0, 320, 40, ST77XX_BLACK);
  tft.setTextSize(2);
  tft.setTextColor(colour, ST77XX_BLACK);
  tft.setCursor(10, 10);
  tft.print(text);
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Pocket Digital Camera");

  // The card first: the other order makes the mount fail on this board.
  bool haveCard = cardBegin();
  if (!cameraBegin()) {
    Serial.println("no camera");
    while (true) delay(1000);
  }
  panelBegin();
  pinMode(SHUTTER, INPUT_PULLUP);

  toast(haveCard ? "press BOOT to shoot" : "no card - preview only",
        haveCard ? ST77XX_WHITE : ST77XX_YELLOW);
  Serial.println("preview running");
}

void loop() {
  static bool lastPressed = false;

  camera_fb_t *frame = nullptr;
  if (!cameraGrab(&frame)) {
    delay(100);
    return;
  }

  // One frame serves both jobs: the screen now, and the card if the shutter is pressed.
  cameraShow(frame, [](uint16_t *pixels, int w, int h) {
    tft.drawRGBBitmap((tft.width() - w) / 2, 60 + (180 - h) / 2, pixels, w, h);
    return true;
  });

  bool pressed = digitalRead(SHUTTER) == LOW;
  if (pressed && !lastPressed && cardReady) {
    char path[48];
    snprintf(path, sizeof(path), "/sdcard/photo_%04u.jpg", photoNumber);
    size_t written = cameraSaveJpeg(frame, path);
  if (written > 0) {
      char message[40];
      snprintf(message, sizeof(message), "saved #%u, %u bytes", photoNumber, (unsigned)written);
      photoNumber++;
      toast(message, ST77XX_GREEN);
    } else {
      toast("write failed", ST77XX_RED);
    }
  }
  lastPressed = pressed;

  esp_camera_fb_return(frame);
}
