/*
  Scores Instead of Distance
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  The previous lessons picked the label whose centre was closest. That works, but it answers
  with a word and nothing else: "wave", and you have no idea how sure it is.

  A neural network answers with a number for each label, and a softmax turns those numbers
  into percentages that add up to one hundred. The arithmetic is:

      score_g = w1_g * mean + w2_g * swing + b_g       // one weighted sum per label
      p_g     = exp(score_g) / sum of all exp(score)   // softmax

  and this sketch derives the six weights from the centres you already have, so no training
  is needed and nothing is hidden. Set the weights from the centres and the scores are
  exactly minus the squared distances - the same classifier as the previous lesson, wearing
  the clothes of a network.

  This is the smallest thing that deserves the name: one layer, six weights, a softmax.
  A real network learns those weights from thousands of examples instead of computing them.
  Everything after the weights - the sums, the softmax, the answer - is identical.

  Libraries : none beyond the board package
*/
#include "card_setup.h"

const char  *MODEL_PATH  = "/sdcard/model.csv";
const uint8_t MAX_LABELS = 8;

struct Group {
  char  label[12];
  uint16_t count;
  float mean, swing;         // centre
  float w1, w2, b;           // the network: two weights and a bias per label
};

Group groups[MAX_LABELS];
uint8_t groupCount = 0;
float spreadMean = 1, spreadSwing = 1;

bool loadModel() {
  FILE *file = fopen(MODEL_PATH, "r");
  if (file == nullptr) {
    Serial.println("no model.csv - run the lesson that writes it first");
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
  if (groupCount == 0) return false;

  // ---- the whole "training" step: turn each centre into a weighted sum.
  // With w = centre / spread^2 and b = -|centre|^2 / (2 spread^2),
  // score = -(distance to that centre)^2 / 2, so the largest score is the nearest centre.
  float s2m = spreadMean  * spreadMean;
  float s2s = spreadSwing * spreadSwing;
  for (uint8_t g = 0; g < groupCount; g++) {
    groups[g].w1 = groups[g].mean  / s2m;
    groups[g].w2 = groups[g].swing / s2s;
    groups[g].b  = -0.5f * (groups[g].mean * groups[g].mean / s2m +
                            groups[g].swing * groups[g].swing / s2s);
  }
  return true;
}

// ---- one forward pass: nothing here is hidden
void forward(float mean, float swing, float *probability, int *best) {
  float score[MAX_LABELS];
  float highest = -1e9f;

  for (uint8_t g = 0; g < groupCount; g++) {
    score[g] = groups[g].w1 * mean + groups[g].w2 * swing + groups[g].b;
    if (score[g] > highest) highest = score[g];
  }

  // exp() overflows easily with big scores, so the highest is subtracted first.
  // It cancels out in the division, and it is the one trick every implementation uses.
  float total = 0;
  for (uint8_t g = 0; g < groupCount; g++) {
    probability[g] = expf(score[g] - highest);
    total += probability[g];
  }
  for (uint8_t g = 0; g < groupCount; g++) probability[g] /= total;

  *best = 0;
  for (uint8_t g = 1; g < groupCount; g++) {
    if (probability[g] > probability[*best]) *best = g;
  }
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Scores Instead of Distance");

  if (!cardBegin()) { while (true) delay(1000); }
  if (!loadModel()) { while (true) delay(1000); }

  Serial.println("\nthe network, as weights:");
  Serial.println("label          w1(mean)   w2(swing)        bias");
  for (uint8_t g = 0; g < groupCount; g++) {
    Serial.printf("%-10s  %9.4f  %10.4f  %10.3f\n",
                  groups[g].label, groups[g].w1, groups[g].w2, groups[g].b);
  }

  Serial.println("\nNow give it a few made up windows and watch the scores.");
  Serial.println("There is no training and no data reading here - only six numbers.\n");

  // three windows that a person would call still, wave and cover
  struct { float mean, swing; const char *what; } tests[] = {
    { 2400,   45, "still"  },
    { 2370, 1200, "wave"   },
    {  980,   40, "cover"  },
    { 1700,  600, "between wave and cover - it should hesitate" },
  };

  for (uint8_t t = 0; t < sizeof(tests) / sizeof(tests[0]); t++) {
    float probability[MAX_LABELS];
    int best;
    forward(tests[t].mean, tests[t].swing, probability, &best);

    Serial.printf("mean %4.0f swing %4.0f  (%s)\n", tests[t].mean, tests[t].swing, tests[t].what);
    for (uint8_t g = 0; g < groupCount; g++) {
      Serial.printf("   %-10s %5.1f%%\n", groups[g].label, probability[g] * 100.0f);
    }
    Serial.printf("   -> %s\n\n", groups[best].label);
  }

  Serial.println("Compare with the previous lesson: same labels, same centres,");
  Serial.println("but now every answer comes with a number that says how sure it is.");
}

void loop() { }
