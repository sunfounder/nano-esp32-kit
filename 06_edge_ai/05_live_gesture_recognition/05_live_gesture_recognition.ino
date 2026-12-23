/*
  Live Gesture Recognition
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Every lesson so far worked on files. This one works on the present: the last three
  seconds of light live in a ring buffer, the two features are recomputed four times a
  second, and the probability from the previous lesson names the gesture and says how
  sure it is.

  A single answer is not enough for a device: the same label must win four times in a row
  before it is believed, and the light stays on for two seconds after the last decided
  vote. Wave at the sensor and the light comes on; cover it and it goes off.

  The model is model.csv, written by the earlier lessons. No training happens here.

  Libraries : none beyond the board package
*/
#include "card_setup.h"

#define MODEL_PATH "/sdcard/model.csv"
const uint8_t MAX_LABELS = 8;

const uint8_t  LIGHT_PIN = A2;
const uint8_t  LED_PIN   = LED_BUILTIN;
const uint16_t SAMPLE_MS = 20;
const uint16_t WINDOW    = 150;      // 3 s
const uint16_t STEP_MS   = 250;      // classify four times a second

const uint8_t  VOTE_TARGET = 4;      // four in a row = 1 s of agreement
const uint32_t HOLD_MS     = 2000;   // keep the light on this long after the last vote

uint16_t window[WINDOW];
uint16_t windowIndex = 0, windowFilled = 0;

struct Group { char label[12]; uint16_t count; float mean, swing, w1, w2, b; };
Group groups[MAX_LABELS];
uint8_t groupCount = 0;
float spreadMean = 1, spreadSwing = 1;

int      voteLabel = -1;
uint8_t  voteCount = 0;
int      heldLabel = -1;
uint32_t heldAt = 0;

bool loadModel() {
  FILE *file = fopen(MODEL_PATH, "r");
  if (file == nullptr) { Serial.println("no model.csv"); return false; }
  char line[96];
  if (fgets(line, sizeof(line), file) == nullptr) { fclose(file); return false; }

  groupCount = 0;
  while (fgets(line, sizeof(line), file) != nullptr) {
    if (line[0] == '#') continue;
    char label[12]; unsigned count; float mean, swing, sm, ss;
    if (sscanf(line, "%11[^,],%u,%f,%f,%f,%f", label, &count, &mean, &swing, &sm, &ss) != 6) {
      continue;
    }
    if (groupCount >= MAX_LABELS) break;
    strncpy(groups[groupCount].label, label, sizeof(groups[groupCount].label) - 1);
    groups[groupCount].label[sizeof(groups[groupCount].label) - 1] = 0;
    groups[groupCount].count = (uint16_t)count;
    groups[groupCount].mean  = mean;
    groups[groupCount].swing = swing;
    groupCount++;
    spreadMean = sm;
    spreadSwing = ss;
  }
  fclose(file);
  if (groupCount == 0) return false;

  float s2m = spreadMean * spreadMean;
  float s2s = spreadSwing * spreadSwing;
  for (uint8_t g = 0; g < groupCount; g++) {
    groups[g].w1 = groups[g].mean  / s2m;
    groups[g].w2 = groups[g].swing / s2s;
    groups[g].b  = -0.5f * (groups[g].mean * groups[g].mean / s2m +
                            groups[g].swing * groups[g].swing / s2s);
  }
  return true;
}

void features(float *mean, float *swing) {
  uint16_t n = windowFilled;
  if (n == 0) { *mean = 0; *swing = 0; return; }
  long sum = 0; int lo = 4095, hi = 0;
  for (uint16_t i = 0; i < n; i++) {
    int raw = window[i];
    sum += raw;
    if (raw < lo) lo = raw;
    if (raw > hi) hi = raw;
  }
  *mean = (float)sum / n;
  *swing = (float)(hi - lo);
}

int forward(float mean, float swing, float *confidence) {
  float score[MAX_LABELS], probability[MAX_LABELS];
  float highest = -1e9f;

  for (uint8_t g = 0; g < groupCount; g++) {
    score[g] = groups[g].w1 * mean + groups[g].w2 * swing + groups[g].b;
    if (score[g] > highest) highest = score[g];
  }
  float total = 0;
  for (uint8_t g = 0; g < groupCount; g++) {
    probability[g] = expf(score[g] - highest);
    total += probability[g];
  }
  int best = 0;
  for (uint8_t g = 0; g < groupCount; g++) {
    probability[g] /= total;
    if (probability[g] > probability[best]) best = g;
  }
  *confidence = probability[best];
  return best;
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Live Gesture Recognition");

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  if (!cardBegin()) { while (true) delay(1000); }
  if (!loadModel()) { while (true) delay(1000); }

  Serial.printf("labels:");
  for (uint8_t g = 0; g < groupCount; g++) Serial.printf(" %s", groups[g].label);
  Serial.printf("\nwatching %u ms, voting %u times in a row\n", WINDOW * SAMPLE_MS, VOTE_TARGET);
}

void loop() {
  static uint32_t lastSample = 0, lastClassify = 0;

  if (millis() - lastSample >= SAMPLE_MS) {
    lastSample = millis();
    window[windowIndex] = (uint16_t)analogRead(LIGHT_PIN);
    windowIndex = (windowIndex + 1) % WINDOW;
    if (windowFilled < WINDOW) windowFilled++;
  }

  if (millis() - lastClassify >= STEP_MS) {
    lastClassify = millis();

    float mean, swing;
    features(&mean, &swing);

    float confidence = 0;
    int guess = forward(mean, swing, &confidence);

    // ---- the vote: one right answer means little, four in a row means something
    if (guess == voteLabel) {
      if (voteCount < VOTE_TARGET) voteCount++;
    } else {
      voteLabel = guess;
      voteCount = 1;
    }

    bool decided = (voteCount >= VOTE_TARGET);
    if (decided) {
      heldAt = millis();                 // every decided vote refreshes the hold
      if (guess != heldLabel) {
        heldLabel = guess;
        Serial.printf("decided: %-8s (%.0f%%)  mean %4.0f  swing %4.0f\n",
                      groups[guess].label, confidence * 100.0f, mean, swing);
      }
    }

    // ---- the light: a decided, held label, and only "wave" turns it on
    bool holdActive = (heldLabel >= 0) && (millis() - heldAt < HOLD_MS);
    bool lightOn = holdActive && (strcmp(groups[heldLabel].label, "wave") == 0);
    digitalWrite(LED_PIN, lightOn ? HIGH : LOW);
  }
}
