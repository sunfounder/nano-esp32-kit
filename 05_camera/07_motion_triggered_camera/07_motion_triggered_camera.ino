/*
  Motion-Triggered Camera
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  A PIR sensor decides when a photo is worth taking: three photos per event, then a
  cool-down so one visitor is not fifty photos.

  Wiring: PIR VCC to 3V3, GND to GND, OUT to D0.
  Upload tip: switch the expansion board OFF before uploading and ON again afterwards.
  Library : SunFounder Nano ESP32 Extension (Library Manager - it brings
            Adafruit GFX Library, Adafruit ST7735/ST7789 and esp_new_jpeg
            with it)
  Board   : Arduino Nano ESP32 (package arduino:esp32 2.0.18)
  Serial  : 115200 baud
*/

#include <SunFounder_NanoESP32_Extension.h>

SNE_Ext ext;

const uint8_t PIR_PIN = D0;               // Arduino pin name, as printed on the board
const uint8_t SHOTS_PER_EVENT = 3;
const unsigned long GAP_MS = 1500;
const unsigned long COOLDOWN_MS = 30000;

unsigned long lastShot = 0;
unsigned long lastEvent = 0;
uint8_t shotsLeft = 0;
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

void takeOne() {
  if (!ext.sd.mounted()) {
    Serial.println("no card - photos cannot be saved");
    return;
  }
  char path[48];
  snprintf(path, sizeof(path), "/sdcard/motion_%04u.jpg", photoNumber);
  if (saveJpeg(path)) {
    photoNumber++;
  }
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Motion-Triggered Camera");

  pinMode(PIR_PIN, INPUT);

  if (!ext.sd.begin()) {
    Serial.println("no card - photos cannot be saved");
  }
  if (!ext.camera.begin()) {
    Serial.printf("camera init failed: %d\n", ext.camera.lastError());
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
