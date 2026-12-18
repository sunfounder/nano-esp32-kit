/*
  Photo Album
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  The card already holds photos; the panel becomes a way to look at them. BOOT turns
  the page.

  Upload tip: switch the expansion board OFF before uploading and ON again afterwards,
  otherwise the transfer dies with LIBUSB_ERROR_PIPE.
  Library : SunFounder Nano ESP32 Extension (Library Manager - it brings
            Adafruit GFX Library, Adafruit ST7735/ST7789 and esp_new_jpeg
            with it)
  Board   : Arduino Nano ESP32 (package arduino:esp32 2.0.18)
  Serial  : 115200 baud
*/

#include <SunFounder_NanoESP32_Extension.h>

#include <dirent.h>

SNE_Ext ext;

const uint8_t BUTTON = SNE_BUTTON_BOOT;   // BOOT, Arduino pin 15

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
  ext.display.fillRect(0, 0, 320, 36, ST77XX_BLUE);
  ext.display.setTextSize(2);
  ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLUE);
  ext.display.setCursor(8, 8);
  if (fileCount == 0) {
    ext.display.print("no photos");
  } else {
    ext.display.printf("%d of %d", shown + 1, fileCount);
  }
}

// A file from the card is decoded and fitted below the header.
bool showFile(const char *name) {
  char path[64];
  snprintf(path, sizeof(path), "/sdcard/%s", name);
  FILE *file = ext.sd.open(path, "rb");
  if (file == nullptr) return false;

  fseek(file, 0, SEEK_END);
  long size = ftell(file);
  fseek(file, 0, SEEK_SET);
  if (size <= 0 || size > 300000) {
    ext.sd.close(file);
    return false;
  }

  uint8_t *jpeg = (uint8_t *)ps_malloc(size);
  if (jpeg == nullptr) {
    ext.sd.close(file);
    return false;
  }
  size_t got = fread(jpeg, 1, size, file);
  ext.sd.close(file);

  bool ok = false;
  if (got == (size_t)size) {
    ok = ext.display.drawJpegFit(jpeg, (size_t)size, 0, 40, 320, 200);
  }
  free(jpeg);
  return ok;
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Photo Album");

  ext.display.begin(1);                 // landscape 320 x 240
  pinMode(BUTTON, INPUT_PULLUP);

  if (!ext.sd.begin()) {
    ext.display.setTextSize(2);
    ext.display.setTextColor(ST77XX_RED, ST77XX_BLACK);
    ext.display.setCursor(10, 60);
    ext.display.print("no card");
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
    ext.display.fillRect(0, 36, 320, 204, ST77XX_BLACK);
    showHeader();
    if (!showFile(files[shown])) {
      ext.display.setTextSize(2);
      ext.display.setTextColor(ST77XX_RED, ST77XX_BLACK);
      ext.display.setCursor(10, 90);
      ext.display.print("cannot read this file");
    }
  }
  lastPressed = pressed;
  delay(30);
}
