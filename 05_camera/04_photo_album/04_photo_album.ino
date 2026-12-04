/*
  Photo Album
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  The card already holds photos; the panel becomes a way to look at them. BOOT turns
  the page. A JPEG on the card is decoded by the same code that decodes a live frame.

Upload tip: switch the expansion board OFF before uploading and ON again afterwards,
otherwise the transfer dies with LIBUSB_ERROR_PIPE.

  Board package : arduino:esp32 (2.0.18) + esp_new_jpeg library
  Libraries     : Adafruit GFX, Adafruit ST7735 and ST7789, esp_new_jpeg
*/
#include "camera_setup.h"
#include "panel.h"

#include <dirent.h>

#define BUTTON   15      // BOOT, Arduino pin 15

#define MAX_FILES 40


char files[MAX_FILES][40];
int fileCount = 0;
int shown = 0;

// List the directory once, so paging does not walk the card every time.
void collectFiles() {
  fileCount = 0;
  DIR *dir = opendir("/sdcard");
  if (dir == nullptr) {
    Serial.println("could not open the card directory");
    return;
  }
  struct dirent *entry;
  while ((entry = readdir(dir)) != nullptr && fileCount < MAX_FILES) {
    const char *name = entry->d_name;
    size_t len = strlen(name);
    if (len < 4) continue;
    bool jpg = (name[len - 4] == '.') &&
               (name[len - 3] == 'j' || name[len - 3] == 'J') &&
               (name[len - 2] == 'p' || name[len - 2] == 'P') &&
               (name[len - 1] == 'g' || name[len - 1] == 'G');
    if (!jpg) continue;
    snprintf(files[fileCount], sizeof(files[0]), "%s", name);
    fileCount++;
  }
  closedir(dir);
  Serial.printf("%d photos on the card\n", fileCount);
}

void showHeader() {
  tft.fillRect(0, 0, 320, 36, ST77XX_BLUE);
  tft.setTextSize(2);
  tft.setTextColor(ST77XX_WHITE, ST77XX_BLUE);
  tft.setCursor(8, 8);
  if (fileCount == 0) {
    tft.print("no photos");
  } else {
    tft.printf("%d of %d", shown + 1, fileCount);
  }
}

// A file from the card goes through the same decoder as a live JPEG frame.
bool showFile(const char *name) {
  char path[64];
  snprintf(path, sizeof(path), "/sdcard/%s", name);
  FILE *file = fopen(path, "rb");
  if (file == nullptr) return false;

  fseek(file, 0, SEEK_END);
  long size = ftell(file);
  fseek(file, 0, SEEK_SET);
  if (size <= 0 || size > 300000) {
    fclose(file);
    return false;
  }

  camera_fb_t fake = {};
  fake.buf = (uint8_t *)malloc(size);
  if (fake.buf == nullptr) {
    fclose(file);
    return false;
  }
  size_t got = fread(fake.buf, 1, size, file);
  fclose(file);
  fake.len = got;
  fake.format = PIXFORMAT_JPEG;

  bool ok = false;
  if (got == (size_t)size) {
    ok = cameraShow(&fake, [](uint16_t *pixels, int w, int h) {
      tft.drawRGBBitmap((tft.width() - w) / 2, 40 + (200 - h) / 2, pixels, w, h);
      return true;
    });
  }
  free(fake.buf);
  return ok;
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Photo Album");

  panelBegin();
  pinMode(BUTTON, INPUT_PULLUP);

  if (!cardBegin()) {
    tft.setTextSize(2);
    tft.setTextColor(ST77XX_RED, ST77XX_BLACK);
    tft.setCursor(10, 60);
    tft.print("no card");
    return;
  }

  collectFiles();
  showHeader();
  if (fileCount > 0) {
    showFile(files[0]);
  }
}

void loop() {
  if (fileCount == 0) {
    delay(500);
    return;
  }
  static bool lastPressed = false;
  bool pressed = digitalRead(BUTTON) == LOW;
  if (pressed && !lastPressed) {
    shown = (shown + 1) % fileCount;      // wrap around at the last photo
    tft.fillRect(0, 36, 320, 204, ST77XX_BLACK);
    showHeader();
    if (!showFile(files[shown])) {
      tft.setTextSize(2);
      tft.setTextColor(ST77XX_RED, ST77XX_BLACK);
      tft.setCursor(10, 90);
      tft.print("cannot read this file");
    }
  }
  lastPressed = pressed;
  delay(30);
}
