/*
  Ask About Your Data
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  The board already knows how to measure. This lesson is about the sentence you build around
  the measurement: a number on its own means nothing to a language model, a number with
  context and a question means a lot.

  Every twenty seconds the sketch reads the light sensor, describes the reading in words,
  and asks the model a question about it. The reply is printed twice - once normally, and
  once as a short line you could put on a display later.

  Before uploading, fill in AI_KEY, WIFI_SSID and WIFI_PASS in the YOUR SETTINGS block at the top of this sketch.

  Libraries : ArduinoJson
*/
// ---------------------------------------------------------------- YOUR SETTINGS
// Everything you have to fill in lives here, in the sketch. ai_client.h is copied from
// 07_llm/common by the sync script, so a key typed into it would be overwritten - that is why
// none of these values are in it.
//
//  ---- pick one provider; every one of them speaks the same request format ----
//  OpenAI     https://api.openai.com/v1/chat/completions     gpt-4o-mini    text + vision
//  DeepSeek   https://api.deepseek.com/chat/completions      deepseek-chat  text only
//  local      http://192.168.1.20:11434/v1/chat/completions  qwen2.5        text only
//
//  2.4 GHz network only.  Never commit a key.
#define WIFI_SSID    "your-network"
#define WIFI_PASS    "your-password"

#define AI_KEY       "sk-your-key"
#define AI_MODEL     "gpt-4o-mini"
#define AI_PATH      "https://api.openai.com/v1/chat/completions"

// Pictures are optional and reuse the three lines above. Define these only when your picture
// model differs from your text model - for example a text-only provider plus a vision one.
// #define VISION_KEY   "sk-your-vision-key"
// #define VISION_MODEL "gpt-4o-mini"
// #define VISION_PATH  "https://api.openai.com/v1/chat/completions"

#include "ai_client.h"


const uint8_t  LIGHT_PIN  = A0;      // no panel in this lesson, so A0 is free
const uint32_t INTERVAL_MS = 20000;

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Ask About Your Data");

  if (!aiWifi()) { while (true) delay(1000); }
  Serial.println("every 20 s the reading is sent to the model with a question");
  Serial.println();
}

void loop() {
  static uint32_t lastAsk = 0;
  if (millis() - lastAsk < INTERVAL_MS) { delay(200); return; }
  lastAsk = millis();

  int raw = analogRead(LIGHT_PIN);
  int percent = map(raw, 0, 4095, 0, 100);

  // A number alone means nothing. A number with its sensor, range, direction and meaning does.
  String prompt = String("A photoresistor on a Nano ESP32 measures light as an ADC reading of ") + raw +
                  " on a scale of 0 to 4095, where a higher value means more light. It is a relative "
                  "reading, not a calibrated value in lux. In one short sentence, say how bright it "
                  "is around the sensor and whether someone nearby might want a light on.";

  Serial.println("--- sent to the model -------------------------------");
  Serial.printf("reading: %d out of 4095 (%d%% of the ADC range), sent with the question\n",
                raw, percent);
  Serial.println("--- model -> board ----------------------------------");

  AiAnswer answer = aiAsk(prompt);
  if (answer.ok) {
    Serial.printf("answer: %s\n", answer.text.c_str());
    Serial.printf("        (%ld tokens, %ld ms)\n\n", answer.totalTokens, millis() - lastAsk);
  } else {
    Serial.printf("problem: %s\n\n", answer.error.c_str());
  }

  Serial.println("cover the sensor, or shine a torch on it, and wait for the next question");
}
