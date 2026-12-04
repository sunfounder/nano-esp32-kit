/*
  Time-Lapse Camera
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  One photo every ten seconds, on its own, with a numbered file name and a stop after
  a hundred photos so the card cannot silently fill up.

  Upload tip: switch the expansion board OFF before uploading and ON again afterwards.

  Board package : arduino:esp32 (2.0.18) + esp_new_jpeg library
  Libraries     : esp_new_jpeg (the camera and card support is in camera_setup.h)
*/
#include "camera_setup.h"

const unsigned long INTERVAL = 10000;    // one photo every 10 seconds
const uint16_t MAX_SHOTS = 100;

unsigned long lastShot = 0;
uint16_t shots = 0;

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Time-Lapse Camera");

  if (!cardBegin()) {
    Serial.println("no card - nothing will be recorded");
  }
  if (!cameraBegin()) {
    Serial.println("no camera - nothing to record");
  }
  Serial.printf("one photo every %lu s, up to %u photos\n", INTERVAL / 1000, MAX_SHOTS);
}

void loop() {
  if (!cardReady || shots >= MAX_SHOTS) {
    delay(60000);
    return;
  }
  if (shots > 0 && millis() - lastShot < INTERVAL) {
    return;
  }
  lastShot = millis();

  camera_fb_t *frame = nullptr;
  if (!cameraGrab(&frame)) {
    delay(1000);
    return;
  }

  char path[48];
  snprintf(path, sizeof(path), "/sdcard/lapse_%04u.jpg", (unsigned)shots + 1);
  if (cameraSaveJpeg(frame, path)) {
    shots++;
    Serial.printf("(%u of %u)\n", shots, MAX_SHOTS);
  }
  esp_camera_fb_return(frame);
}
