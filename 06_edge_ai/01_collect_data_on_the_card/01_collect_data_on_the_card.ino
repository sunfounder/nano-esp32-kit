/*
  Collect Data on the Card
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Press BOOT and the board records the light sensor for three seconds, fifty times a second,
  and writes the result to the card as a CSV file. The file name is the label.

  This is the first step of every machine learning project and the least glamorous one:
  without a labelled recording there is nothing to train on.

  Recording a gesture:
    1. change LABEL below to "still", "wave" or "cover"
    2. upload, switch the expansion board on, press RESET
    3. hold the board where you will hold it, then press BOOT
    4. repeat ten times per label, moving your hand the same way every time

  Wiring: light sensor short leg to 3V3, long leg to A2, and 5.1 kohm from that leg to GND.
  Card  : mounted by card_setup.h - SDMMC, the same way as the camera chapter.

  Libraries : none beyond the board package
*/
#include "card_setup.h"

// ---- what you are recording -------------------------------------------------
const char *LABEL = "still";      // still / wave / cover - the label goes into the name
const uint16_t RECORD_MS = 3000;  // how long one take lasts
const uint16_t SAMPLE_MS = 20;    // 20 ms = 50 samples per second

const uint8_t LIGHT_PIN = A2;
const uint8_t BUTTON_PIN = 15;    // BOOT on this board

uint16_t fileNumber = 1;

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Collect Data on the Card");

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  if (!cardBegin()) {
    while (true) delay(1000);
  }
  Serial.printf("label = %s, press BOOT to record %u ms at %u Hz\n",
                LABEL, RECORD_MS, 1000 / SAMPLE_MS);
}

void loop() {
  if (digitalRead(BUTTON_PIN) != LOW) {
    delay(20);
    return;
  }

  // find a name that does not exist yet, so nothing is overwritten
  char name[48];
  char full[64];
  while (true) {
    snprintf(name, sizeof(name), "%s_%04u.csv", LABEL, fileNumber);
    snprintf(full, sizeof(full), "/sdcard/%s", name);
    FILE *probe = fopen(full, "r");
    if (probe == nullptr) break;          // the name is free
    fclose(probe);
    fileNumber++;
  }

  FILE *file = fopen(full, "w");
  if (file == nullptr) {
    Serial.printf("cannot create %s\n", full);
    return;
  }

  fprintf(file, "sample,ms,raw\n");
  Serial.printf("recording %s\n", name);

  uint32_t start = millis();
  uint16_t sample = 0;
  while (millis() - start < RECORD_MS) {
    uint32_t now = millis() - start;
    int raw = analogRead(LIGHT_PIN);

    fprintf(file, "%u,%lu,%d\n", sample, (unsigned long)now, raw);
    if (sample % 10 == 0) Serial.print('.');
    sample++;

    while (millis() - start - now < SAMPLE_MS) delay(1);
  }

  fclose(file);
  Serial.printf("\n%s: %u samples\n", name, sample);
  fileNumber++;

  while (digitalRead(BUTTON_PIN) == LOW) delay(20);
}
