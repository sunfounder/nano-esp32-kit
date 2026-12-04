/*
  Read It Back
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  The recordings are on the card, one CSV per take. This sketch reads them back and turns
  each three second recording into four numbers - a feature row - then prints the rows as a
  table.

  Why four numbers and not 150? Because a classifier works on what distinguishes the takes,
  not on every sample. The mean says how bright the take was, the minimum says how far a hand
  got in front of the sensor, and max minus min says how much movement there was. Four
  numbers per take is a summary you can look at, and it is small enough to reason about.

  The label is in the file name: still_0001.csv is a "still" take.

  Libraries : none beyond the board package
*/
#include "card_setup.h"

const uint8_t MAX_TAKES = 60;          // how many recordings this sketch will read

struct Features {
  char     label[12];
  uint16_t samples;
  float    mean;
  int      rawMin;
  int      rawMax;
  float    swing;                      // max - min, the movement in one number
};

Features takes[MAX_TAKES];
uint8_t  takeCount = 0;

// "still_0001.csv" -> "still"
void labelOf(const char *fileName, char *out, size_t outSize) {
  size_t i = 0;
  while (fileName[i] != 0 && fileName[i] != '_' && i < outSize - 1) {
    out[i] = fileName[i];
    i++;
  }
  out[i] = 0;
}

bool readTake(const char *fileName, Features *out) {
  char path[64];
  snprintf(path, sizeof(path), "/sdcard/%s", fileName);

  FILE *file = fopen(path, "r");
  if (file == nullptr) return false;

  char line[64];
  if (fgets(line, sizeof(line), file) == nullptr) {     // the header line
    fclose(file);
    return false;
  }

  long sum = 0;
  int  count = 0;
  int  rawMin = 4095;
  int  rawMax = 0;

  while (fgets(line, sizeof(line), file) != nullptr) {
    unsigned sample;
    unsigned long ms;
    int raw;
    if (sscanf(line, "%u,%lu,%d", &sample, &ms, &raw) != 3) continue;

    sum += raw;
    if (raw < rawMin) rawMin = raw;
    if (raw > rawMax) rawMax = raw;
    count++;
  }
  fclose(file);

  if (count == 0) return false;

  labelOf(fileName, out->label, sizeof(out->label));
  out->samples = (uint16_t)count;
  out->mean    = (float)sum / count;
  out->rawMin  = rawMin;
  out->rawMax  = rawMax;
  out->swing   = (float)(rawMax - rawMin);
  return true;
}

void listTakes() {
  File root = SD_MMC.open("/");
  if (!root) {
    Serial.println("cannot list the card");
    return;
  }
  File entry = root.openNextFile();
  while (entry && takeCount < MAX_TAKES) {
    const char *name = entry.name();
    size_t len = strlen(name);
    if (len > 4 && strcasecmp(name + len - 4, ".csv") == 0) {
      if (readTake(name, &takes[takeCount])) {
        takeCount++;
      }
    }
    entry.close();
    entry = root.openNextFile();
  }
  root.close();
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Read It Back");

  if (!cardBegin()) {
    while (true) delay(1000);
  }

  listTakes();
  Serial.printf("%u recordings\n\n", takeCount);

  if (takeCount == 0) {
    Serial.println("no CSV files - record some with the previous lesson first");
    return;
  }

  Serial.println("label      n    mean    min    max  swing");
  for (uint8_t i = 0; i < takeCount; i++) {
    Serial.printf("%-8s %3u  %5.0f  %4d   %4d  %5.0f\n",
                  takes[i].label, takes[i].samples, takes[i].mean,
                  takes[i].rawMin, takes[i].rawMax, takes[i].swing);
  }

  Serial.println();
  Serial.println("Look at the swing column: that is the movement, one number per take.");
}

void loop() { }
