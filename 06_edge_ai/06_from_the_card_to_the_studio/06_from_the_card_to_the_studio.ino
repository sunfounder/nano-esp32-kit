/*
  From the Card to the Studio
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Press BOOT and the board takes one picture with the camera and saves it to the card. The file
  name is the label: cup.0001.jpg is a picture of the "cup" class.

  Edge Impulse Studio reads a label from a file name up to the first character that is not a
  letter, a digit, a space, a dash or an underscore, so the name is written with a dot.

  Taking pictures of one thing:
    1. change LABEL below to the thing you are photographing: "cup", "phone" or "none"
    2. switch the expansion board off, upload, switch it on, press RESET
    3. point the camera at the thing, press BOOT; take about fifty, varying angle and distance
    4. repeat for the other two labels

  Upload tip: expansion board OFF while uploading and ON again afterwards, otherwise the
  transfer dies with LIBUSB_ERROR_PIPE.

  Camera : sits on the expansion board, no wiring - the extension library starts it
  Card   : mounted through the library, before the camera starts

  Library : SunFounder Nano ESP32 Extension (Library Manager; it brings esp_new_jpeg,
            Adafruit GFX Library and the ST7789 library with it)
*/
#include <SunFounder_NanoESP32_Extension.h>

// ---- what you are photographing ---------------------------------------------
#define LABEL "cup"          // cup / phone / none - the label goes into the name

const uint8_t BUTTON_PIN = 15;    // BOOT on this board

SNE_Ext ext;
uint16_t photoNumber = 1;

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("From the Card to the Studio");

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // The card first: the other order makes the mount fail on this board.
  if (!ext.sd.begin()) {
    Serial.println("card not mounted - FAT32? seated? expansion board switched on?");
    while (true) delay(1000);
  }
  if (!ext.camera.begin()) {
    Serial.println("no camera - is it seated?");
    while (true) delay(1000);
  }
  Serial.printf("label = %s, press BOOT to take one picture\n", LABEL);
}

void loop() {
  if (digitalRead(BUTTON_PIN) != LOW) {
    delay(20);
    return;
  }

  // find a name that does not exist yet, so nothing is overwritten
  char name[48];
  char path[64];
  while (true) {
    snprintf(name, sizeof(name), "%s.%04u.jpg", LABEL, photoNumber);
    snprintf(path, sizeof(path), "/sdcard/%s", name);
    FILE *probe = ext.sd.open(path, "r");
    if (probe == nullptr) break;          // the name is free
    ext.sd.close(probe);
    photoNumber++;
  }

  size_t len = 0;
  uint8_t *jpg = ext.camera.captureJpeg(&len, 85);
  bool ok = false;
  if (jpg) {
    FILE *file = ext.sd.open(path, "wb");
    if (file) {
      ok = (fwrite(jpg, 1, len, file) == len);
      ext.sd.close(file);
    }
    free(jpg);
  }

  if (ok) {
    Serial.printf("%s  %u bytes\n", path, (unsigned)len);
    photoNumber++;
  } else {
    Serial.printf("%s was not saved\n", name);
  }

  while (digitalRead(BUTTON_PIN) == LOW) delay(20);   // one picture per press
}
