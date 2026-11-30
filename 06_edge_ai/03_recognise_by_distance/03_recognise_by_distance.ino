/*
  Recognise by Distance
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  This is a classifier, and it is thirty lines of arithmetic.

  Every recording became two numbers in the previous lesson: how bright it was on average,
  and how far it swung. Put those two numbers on a piece of paper and each recording is a
  dot. The "still" dots gather in one corner, the "cover" dots in another, the "wave" dots
  somewhere else.

  Training here means: find the centre of each group.
  Recognising means: which centre is the new dot closest to?

  That is a nearest-centroid classifier. It is old, it is simple, and for a problem this
  small it is as good as anything - which is the point of the lesson.

  Libraries : none beyond the board package
*/
#include "card_setup.h"

const uint8_t MAX_TAKES = 60;          // recordings to read
const uint8_t MAX_LABELS = 8;          // distinct labels (still, wave, cover, ...)

struct Take {
  char  label[12];
  float mean;
  float swing;
};

Take takes[MAX_TAKES];
uint8_t takeCount = 0;

struct Group {
  char  label[12];
  uint8_t count;
  float mean;          // centre of this label, first feature
  float swing;         // centre of this label, second feature
};

Group groups[MAX_LABELS];
uint8_t groupCount = 0;

// ------------------------------------------------------------------ reading
void labelOf(const char *fileName, char *out, size_t outSize) {
  size_t i = 0;
  while (fileName[i] != 0 && fileName[i] != '_' && i < outSize - 1) {
    out[i] = fileName[i];
    i++;
  }
  out[i] = 0;
}

bool readTake(const char *fileName, Take *out) {
  char path[64];
  snprintf(path, sizeof(path), "/sdcard/%s", fileName);

  FILE *file = fopen(path, "r");
  if (file == nullptr) return false;

  char line[64];
  if (fgets(line, sizeof(line), file) == nullptr) { fclose(file); return false; }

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
  out->mean  = (float)sum / count;
  out->swing = (float)(rawMax - rawMin);
  return true;
}

void loadAll() {
  File root = SD_MMC.open("/");
  if (!root) { Serial.println("cannot list the card"); return; }
  File entry = root.openNextFile();
  while (entry && takeCount < MAX_TAKES) {
    const char *name = entry.name();
    size_t len = strlen(name);
    if (len > 4 && strcasecmp(name + len - 4, ".csv") == 0) {
      if (readTake(name, &takes[takeCount])) takeCount++;
    }
    entry.close();
    entry = root.openNextFile();
  }
  root.close();
}

// ----------------------------------------------------------------- training
void train() {
  groupCount = 0;
  for (uint8_t i = 0; i < takeCount; i++) {
    int found = -1;
    for (uint8_t g = 0; g < groupCount; g++) {
      if (strcmp(groups[g].label, takes[i].label) == 0) { found = g; break; }
    }
    if (found < 0) {
      if (groupCount >= MAX_LABELS) continue;
      found = groupCount++;
      strncpy(groups[found].label, takes[i].label, sizeof(groups[found].label) - 1);
      groups[found].label[sizeof(groups[found].label) - 1] = 0;
      groups[found].count = 0;
      groups[found].mean  = 0;
      groups[found].swing = 0;
    }
    groups[found].count++;
    groups[found].mean  += takes[i].mean;
    groups[found].swing += takes[i].swing;
  }
  for (uint8_t g = 0; g < groupCount; g++) {
    groups[g].mean  /= groups[g].count;
    groups[g].swing /= groups[g].count;
  }
}

// --------------------------------------------------------------- recognising
// Raw distance would be dominated by mean, because its numbers are in the thousands
// while swing is in the tens. So each feature is divided by its own spread first -
// otherwise "closest" would only ever mean "most similar brightness".
float spreadMean  = 1;
float spreadSwing = 1;

void measureSpreads() {
  float lo = 1e9, hi = -1e9, lw = 1e9, hw = -1e9;
  for (uint8_t i = 0; i < takeCount; i++) {
    if (takes[i].mean  < lo) lo = takes[i].mean;
    if (takes[i].mean  > hi) hi = takes[i].mean;
    if (takes[i].swing < lw) lw = takes[i].swing;
    if (takes[i].swing > hw) hw = takes[i].swing;
  }
  spreadMean  = (hi - lo) / 2.0f;  if (spreadMean  < 1) spreadMean  = 1;
  spreadSwing = (hw - lw) / 2.0f;  if (spreadSwing < 1) spreadSwing = 1;
}

int classify(float mean, float swing) {
  int best = -1;
  float bestDistance = 1e9;
  for (uint8_t g = 0; g < groupCount; g++) {
    float dm = (mean  - groups[g].mean)  / spreadMean;
    float ds = (swing - groups[g].swing) / spreadSwing;
    float d = sqrt(dm * dm + ds * ds);
    if (d < bestDistance) { bestDistance = d; best = g; }
  }
  return best;
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Recognise by Distance");

  if (!cardBegin()) { while (true) delay(1000); }

  loadAll();
  if (takeCount < 4) {
    Serial.printf("only %u recordings - record some with the first lesson\n", takeCount);
    return;
  }
  measureSpreads();
  train();

  Serial.printf("%u recordings, %u labels\n\n", takeCount, groupCount);

  Serial.println("the centres:");
  Serial.println("label        n     mean   swing");
  for (uint8_t g = 0; g < groupCount; g++) {
    Serial.printf("%-10s %3u  %6.0f  %6.0f\n",
                  groups[g].label, groups[g].count, groups[g].mean, groups[g].swing);
  }

  // leave one out: classify every recording against centres built WITHOUT it.
  // It is the only honest accuracy number you can get from thirty recordings.
  uint8_t right = 0;
  Serial.println("\nclassifying every recording, one at a time:");
  for (uint8_t i = 0; i < takeCount; i++) {
    // rebuild centres without take i
    Group saved[MAX_LABELS];
    uint8_t savedCount = groupCount;
    memcpy(saved, groups, sizeof(Group) * groupCount);

    for (uint8_t g = 0; g < groupCount; g++) {
      if (strcmp(groups[g].label, takes[i].label) == 0 && groups[g].count > 1) {
        groups[g].mean  = (groups[g].mean  * groups[g].count - takes[i].mean)
                          / (groups[g].count - 1);
        groups[g].swing = (groups[g].swing * groups[g].count - takes[i].swing)
                          / (groups[g].count - 1);
        break;
      }
    }

    int guess = classify(takes[i].mean, takes[i].swing);
    bool ok = (guess >= 0) && (strcmp(groups[guess].label, takes[i].label) == 0);
    if (ok) right++;
    Serial.printf("  %-10s -> %-10s %s\n", takes[i].label,
                  guess >= 0 ? groups[guess].label : "?", ok ? "ok" : "WRONG");

    memcpy(groups, saved, sizeof(Group) * savedCount);
    groupCount = savedCount;
  }

  Serial.printf("\n%u of %u correct - %.0f%%\n", right, takeCount,
                100.0f * right / takeCount);
  Serial.println("This is a classifier. Thirty lines, no library, and it works.");
}

void loop() { }
