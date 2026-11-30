/*
  Motion-Triggered Camera
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  A PIR sensor decides when a photo is worth taking: three photos per event, then a
  cool-down so one visitor is not fifty photos.

  Wiring: PIR VCC to 5V, GND to GND, OUT to D5.
  Upload tip: switch the expansion board OFF before uploading and ON again afterwards.

  Board package : arduino:esp32 (2.0.18) + esp_new_jpeg library
  Libraries     : esp_new_jpeg (the camera and card support is in camera_setup.h)
*/
#include "camera_setup.h"

const uint8_t PIR_PIN = D5;               // Arduino pin name, as printed on the board
const uint8_t SHOTS_PER_EVENT = 3;
const unsigned long GAP_MS = 1500;
const unsigned long COOLDOWN_MS = 30000;

unsigned long lastShot = 0;
unsigned long lastEvent = 0;
uint8_t shotsLeft = 0;
uint16_t photoNumber = 1;

void takeOne() {
  camera_fb_t *frame = nullptr;
  if (!cameraGrab(&frame)) {
    return;
  }
  char path[48];
  snprintf(path, sizeof(path), "/sdcard/motion_%04u.jpg", photoNumber);
  if (cameraSaveJpeg(frame, path)) {
    photoNumber++;
  }
  esp_camera_fb_return(frame);
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Motion-Triggered Camera");

  pinMode(PIR_PIN, INPUT);

  if (!cardBegin()) {
    Serial.println("no card - photos cannot be saved");
  }
  if (!cameraBegin()) {
    Serial.println("no camera - nothing to capture");
  }
  Serial.println("waiting for movement (the PIR needs about a minute to settle)");
}

void loop() {
  unsigned long now = millis();

  static bool wasHigh = false;
  bool motion = digitalRead(PIR_PIN) == HIGH;
  if (motion && !wasHigh && shotsLeft == 0 && now - lastEvent > COOLDOWN_MS) {
    Serial.println("movement - taking three photos");
    shotsLeft = SHOTS_PER_EVENT;
    lastEvent = now;
    lastShot = 0;
  }
  wasHigh = motion;

  if (shotsLeft > 0 && (lastShot == 0 || now - lastShot >= GAP_MS)) {
    lastShot = now;
    takeOne();
    shotsLeft--;
    if (shotsLeft == 0) {
      Serial.printf("event done, next one in %lu s\n", COOLDOWN_MS / 1000);
    }
  }
  delay(20);
}
