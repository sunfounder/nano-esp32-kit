/*
  Pocket Digital Camera
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  A viewfinder, a shutter and a card in one loop. Point, press BOOT, and the camera
  takes a still: it is encoded as JPEG and written to the card.

  The shutter is the BOOT button, Arduino pin 15.

  Upload tip: switch the expansion board OFF before uploading and ON again afterwards,
  otherwise the transfer dies with LIBUSB_ERROR_PIPE.
  Library : SunFounder Nano ESP32 Extension (Library Manager - it brings
            Adafruit GFX Library, Adafruit ST7735/ST7789 and esp_new_jpeg
            with it)
  Board   : Arduino Nano ESP32 (package arduino:esp32 2.0.18)
  Serial  : 115200 baud
*/

#include <SunFounder_NanoESP32_Extension.h>

SNE_Ext ext;

const uint8_t SHUTTER = SNE_BUTTON_BOOT;   // BOOT button, Arduino pin 15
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
  delay(3000);
  Serial.println("Pocket Digital Camera");

  // The card first: the other order makes the mount fail on this board.
  bool haveCard = ext.sd.begin();
  if (!ext.camera.begin()) {
    Serial.printf("camera init failed: %d\n", ext.camera.lastError());
    Serial.println("no camera");
    while (true) delay(1000);
  }
  ext.display.begin(1);                 // landscape 320 x 240
  pinMode(SHUTTER, INPUT_PULLUP);

  Serial.println(haveCard ? "card mounted, press BOOT to shoot" : "no card - preview only");
}

void loop() {
  camera_fb_t *frame = ext.camera.capture();
  if (frame) {
    ext.display.drawFrame(frame);      // full-screen preview
    ext.camera.release(frame);
  }

  static bool lastPressed = false;
  bool pressed = digitalRead(SHUTTER) == LOW;
  if (pressed && !lastPressed && ext.sd.mounted()) {
    char path[48];
    snprintf(path, sizeof(path), "/sdcard/photo_%04u.jpg", photoNumber);
    if (saveJpeg(path)) {
      photoNumber++;
      Serial.printf("saved #%u\n", photoNumber - 1);
      ext.display.toastf("saved #%u", photoNumber - 1);
    } else {
      Serial.println("write failed");
      ext.display.toast("write failed", ST77XX_RED);
    }
  }
  lastPressed = pressed;
}
