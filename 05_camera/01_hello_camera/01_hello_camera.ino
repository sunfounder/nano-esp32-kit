/*
  Hello Camera
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
    - the camera module (OV3660) sits on that board, connected by its FPC cable
    - micro SD card is not needed for this lesson

  What this lesson teaches
    - a camera is a device you take frames from, not a file you read
    - one frame is a JPEG in memory: its length is the only thing you need to print
    - every frame must be given back, or the buffer runs out after a few shots

  The pin map and the initialisation live in camera_setup.h, next to this sketch.
  That file is verified against the board and is identical in every chapter 5
  folder; tools\sync_camera_header.ps1 keeps the copies in step.

  Library : esp32-camera (Library Manager: "esp32-camera")
  Serial  : 115200 baud
*/

#include "camera_setup.h"

uint16_t photoNumber = 1;

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate: setup() prints at once
  Serial.println("Hello Camera");

  if (!cameraBegin()) {
    Serial.println("stopping here - nothing to do without a camera");
  }
}

void loop() {
  camera_fb_t *frame = nullptr;
  if (!cameraGrab(&frame)) {
    delay(1000);
    return;
  }

  Serial.printf("a frame: %u x %u, %u bytes, format %d\n",
                frame->width, frame->height, frame->len, frame->format);

  // Give the frame a name and keep it. The number in the name is yours to advance.
  char path[40];
  snprintf(path, sizeof(path), "/sdcard/IMG_%04u.JPG", photoNumber);
  if (cameraSaveJpeg(frame, path)) {
    Serial.printf("saved %s", path);
    Serial.println();
    photoNumber++;
  } else {
    Serial.println("could not save - is the card mounted?");
  }

  esp_camera_fb_return(frame);     // always give the buffer back
  delay(2000);
}
