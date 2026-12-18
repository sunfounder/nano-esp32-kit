/*
  Time-Lapse Camera
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  One photo every ten seconds, on its own, with a numbered file name and a stop after
  a hundred photos so the card cannot silently fill up.

  Upload tip: switch the expansion board OFF before uploading and ON again afterwards.
  Library : SunFounder Nano ESP32 Extension (Library Manager - it brings
            Adafruit GFX Library, Adafruit ST7735/ST7789 and esp_new_jpeg
            with it)
  Board   : Arduino Nano ESP32 (package arduino:esp32 2.0.18)
  Serial  : 115200 baud
*/

#include <SunFounder_NanoESP32_Extension.h>

SNE_Ext ext;

const unsigned long INTERVAL = 10000;    // one photo every 10 seconds
const uint16_t MAX_SHOTS = 100;

unsigned long lastShot = 0;
uint16_t shots = 0;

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
  Serial.println("Time-Lapse Camera");

  if (!ext.sd.begin()) {
    Serial.println("no card - nothing will be recorded");
  }
  if (!ext.camera.begin()) {
    Serial.printf("camera init failed: %d\n", ext.camera.lastError());
    Serial.println("no camera - nothing to record");
  }
  Serial.printf("one photo every %lu s, up to %u photos\n", INTERVAL / 1000, MAX_SHOTS);
}

void loop() {
  if (!ext.sd.mounted() || shots >= MAX_SHOTS) {
    delay(1000);
    return;
  }
  if (shots > 0 && millis() - lastShot < INTERVAL) {
    return;
  }
  lastShot = millis();

  char path[48];
  snprintf(path, sizeof(path), "/sdcard/lapse_%04u.jpg", (unsigned)shots + 1);
  if (saveJpeg(path)) {
    shots++;
    Serial.printf("(%u of %u)\n", shots, MAX_SHOTS);
  }
  delay(20);
}
