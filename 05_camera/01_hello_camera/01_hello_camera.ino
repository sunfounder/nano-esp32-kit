/*
  Hello Camera
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
    - the camera module sits on that board, connected by its FPC cable
    - a micro SD card, FAT32, in the board's card slot

  What this lesson teaches
    - a camera is a device you take frames from, not a file you read
    - one frame is a picture in memory: its size and format are what you print
    - every frame must be given back, or the buffer runs out after a few shots
  Library : SunFounder Nano ESP32 Extension (Library Manager - it brings
            Adafruit GFX Library, Adafruit ST7735/ST7789 and esp_new_jpeg
            with it)
  Board   : Arduino Nano ESP32 (package arduino:esp32 2.0.18)
  Serial  : 115200 baud
*/

#include <SunFounder_NanoESP32_Extension.h>

SNE_Ext ext;
uint16_t photoNumber = 1;

// Ask the camera for one still, encode it as JPEG and write it to the card.
bool saveJpeg(const char *path) {
  size_t len = 0;
  uint8_t *jpg = ext.camera.captureJpeg(&len, 85);
  if (!jpg) return false;

  bool ok = false;
  FILE *file = ext.sd.open(path, "wb");
  if (file) {
    ok = (fwrite(jpg, 1, len, file) == len);
    ext.sd.close(file);
  }
  free(jpg);
  if (ok) Serial.printf("%s  %u bytes\n", path, (unsigned)len);
  return ok;
}

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate: setup() prints at once
  Serial.println("Hello Camera");

  if (!ext.sd.begin()) {
    Serial.println("no card - the photo will not be saved");
  }

  if (!ext.camera.begin()) {
    Serial.printf("camera init failed: %d\n", ext.camera.lastError());
    Serial.println("stopping here - nothing to do without a camera");
    return;
  }
  Serial.printf("camera format %d, frame size %d\n",
                (int)ext.camera.format(), (int)ext.camera.frameSize());
}

void loop() {
  if (!ext.camera.ready()) {
    delay(1000);
    return;
  }

  camera_fb_t *frame = ext.camera.capture();
  if (frame) {
    Serial.printf("a frame: %u x %u, %u bytes, format %d\n",
                  frame->width, frame->height, (unsigned)frame->len, frame->format);
    ext.camera.release(frame);
  }

  char path[40];
  snprintf(path, sizeof(path), "/sdcard/IMG_%04u.JPG", photoNumber);
  if (saveJpeg(path)) {
    photoNumber++;
  } else {
    Serial.println("could not save - is the card mounted?");
  }
  delay(2000);
}
