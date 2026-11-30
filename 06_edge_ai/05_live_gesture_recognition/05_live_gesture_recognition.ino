/*
  Live Gesture Recognition
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Everything so far looked at recordings that were already on the card. This sketch does the
  same thing on data that is being measured right now.

  It keeps the last three seconds of the light sensor in a ring buffer, recomputes the two
  features four times a second, and asks the model which gesture that window looks like.
  The number next to the answer is a confidence: how much closer the winner was than the
  runner up.

  The model comes from model.csv, written by the previous lesson. No training happens here.

  Libraries : none beyond the board package
*/
#include "card_setup.h"

const char  *MODEL_PATH  = "/sdcard/model.csv";
const uint8_t MAX_LABELS = 8;

const uint8_t  LIGHT_PIN  = A0;
const uint16_t SAMPLE_MS  = 20;      // 50 samples a second, same as the recordings
const uint16_t WINDOW     = 150;     // 150 * 20 ms = 3 s, same as the recordings
const uint16_t STEP_MS    = 250;     // how often the window is classified

uint16_t window[WINDOW];
uint16_t windowIndex = 0;
uint16_t windowFilled = 0;

struct Group { char label[12]; uint16_t count; float mean; float swing; };
Group groups[MAX_LABELS];
uint8_t groupCount = 0;
float spreadMean = 1, spreadSwing = 1;

// ------------------------------------------------------------------ the model
bool loadModel() {
  FILE *file = fopen(MODEL_PATH, "r");
  if (file == nullptr) {
    Serial.println("no model.csv - run the previous lesson first");
    return false;
  }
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
    groups[groupCount].count  = (uint16_t)count;
    groups[groupCount].mean   = mean;
    groups[groupCount].swing  = swing;
    groupCount++;
    spreadMean = sm;
    spreadSwing = ss;
  }
  fclose(file);

  Serial.printf("model loaded: %u labels, spreads %.1f / %.1f\n",
                groupCount, spreadMean, spreadSwing);
  return groupCount > 0;
}

// ------------------------------------------------------------- the features
void features(float *mean, float *swing) {
  uint16_t n = windowFilled;
  if (n == 0) { *mean = 0; *swing = 0; return; }

  long sum = 0;
  int lo = 4095, hi = 0;
  for (uint16_t i = 0; i < n; i++) {
    int raw = window[i];
    sum += raw;
    if (raw < lo) lo = raw;
    if (raw > hi) hi = raw;
  }
  *mean  = (float)sum / n;
  *swing = (float)(hi - lo);
}

// ---------------------------------------------------------------- recognise
int classify(float mean, float swing, float *confidence) {
  int best = -1, second = -1;
  float bestD = 1e9f, secondD = 1e9f;

  for (uint8_t g = 0; g < groupCount; g++) {
    float dm = (mean  - groups[g].mean)  / spreadMean;
    float ds = (swing - groups[g].swing) / spreadSwing;
    float d = sqrt(dm * dm + ds * ds);

    if (d < bestD) {
      secondD = bestD; second = best;
      bestD = d;       best = g;
    } else if (d < secondD) {
      secondD = d;     second = g;
    }
  }

  // confidence: how much closer the winner is than the runner up
  if (best < 0) { *confidence = 0; return -1; }
  if (second < 0 || secondD >= 1e8f) { *confidence = 1; return best; }
  *confidence = (secondD - bestD) / secondD;
  return best;
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Live Gesture Recognition");

  pinMode(LED_BUILTIN, OUTPUT);
  if (!cardBegin()) { while (true) delay(1000); }
  if (!loadModel()) { while (true) delay(1000); }

  Serial.printf("watching %u ms of light, classifying every %u ms\n", WINDOW * SAMPLE_MS, STEP_MS);
  Serial.println("wave a hand, cover the sensor, hold still - and watch the answer change");
}

void loop() {
  static uint32_t lastSample = 0;
  static uint32_t lastClassify = 0;

  // --- sample as fast as the recordings did
  if (millis() - lastSample >= SAMPLE_MS) {
    lastSample = millis();
    window[windowIndex] = (uint16_t)analogRead(LIGHT_PIN);
    windowIndex = (windowIndex + 1) % WINDOW;
    if (windowFilled < WINDOW) windowFilled++;
  }

  // --- classify the last window, four times a second
  if (millis() - lastClassify >= STEP_MS) {
    lastClassify = millis();

    float mean, swing;
    features(&mean, &swing);

    float confidence;
    int guess = classify(mean, swing, &confidence);

    if (guess < 0) {
      Serial.println("...");
      return;
    }

    Serial.printf("%-8s  confidence %3.0f%%   mean %4.0f  swing %4.0f\n",
                  groups[guess].label, confidence * 100.0f, mean, swing);

    // a steady light while the answer is confident, so the board shows it without a screen
    digitalWrite(LED_BUILTIN, (confidence > 0.35f) ? HIGH : LOW);
  }
}
