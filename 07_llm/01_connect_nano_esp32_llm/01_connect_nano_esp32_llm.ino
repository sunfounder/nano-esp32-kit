/*
  Connect the Nano ESP32 to a Language Model
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Type a question into the Serial Monitor and the answer appears a few seconds later. The
  board does no thinking itself: it sends your words over HTTPS to a chat model and prints
  what comes back.

  Before uploading, fill in the YOUR SETTINGS block at the top of this sketch:
    - AI_KEY   your API key
    - WIFI_SSID / WIFI_PASS

  The provider is set to DeepSeek by default. To use another one, change AI_PATH and
  AI_MODEL in the same block - the comments there list the values for OpenAI and a local model.
  Nothing else in the chapter has to change, which is the point.

  Cost: each question is a fraction of a cent, and the key is stored in the board's flash.
  Treat it like a password.

  Libraries : none beyond the board package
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
#define WIFI_SSID "your-network"
#define WIFI_PASS "your-password"


#define AI_KEY       "sk-your-key"
#define AI_MODEL     "gpt-4o-mini"
#define AI_PATH      "https://api.openai.com/v1/chat/completions"

// Pictures are optional and reuse the three lines above. Define these only when your picture
// model differs from your text model - for example a text-only provider plus a vision one.
// #define VISION_KEY   "sk-your-vision-key"
// #define VISION_MODEL "gpt-4o-mini"
// #define VISION_PATH  "https://api.openai.com/v1/chat/completions"

#include "ai_client.h"


const char *SYSTEM_PROMPT =
    "You are a helper for a student learning electronics with an Arduino Nano ESP32. "
    "Answer in at most three short sentences, in plain language, without code unless asked.";

void setup() {
  Serial.begin(115200);
  delay(3000);

  Serial.println("Connect the Nano ESP32 to a Language Model");
  Serial.printf("endpoint: %s\nmodel:    %s\n", AI_PATH, AI_MODEL);

  if (!aiWifi()) {
    Serial.println("stopping - no network, nothing to talk to");
    while (true) delay(1000);
  }

  Serial.println();
  Serial.println("type a question and press Enter (or the Send button in the Serial Monitor)");
  Serial.println("for example: what is a GPIO pin?");
  Serial.println();
}

void loop() {
  static String question;

  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (question.length() == 0) continue;

      Serial.printf("you:  %s\n", question.c_str());

      uint32_t start = millis();
      // a request is a list of messages: instructions first, then the question
      JsonDocument list;
      JsonArray messages = list.to<JsonArray>();

      JsonObject system = messages.add<JsonObject>();
      system["role"] = "system";
      system["content"] = SYSTEM_PROMPT;

      JsonObject user = messages.add<JsonObject>();
      user["role"] = "user";
      user["content"] = question;

      String request;
      serializeJson(messages, request);
      AiAnswer answer = aiChat(request);
      uint32_t took = millis() - start;

      if (answer.ok) {
        Serial.printf("ai:   %s\n", answer.text.c_str());
        Serial.printf("      %lu ms, %ld tokens (%ld in, %ld out)\n\n",
                      (unsigned long)took, answer.totalTokens,
                      answer.promptTokens, answer.replyTokens);
      } else {
        Serial.printf("problem: %s (HTTP %d)\n\n", answer.error.c_str(), answer.status);
      }
      question = "";
      return;
    }
    question += c;
  }
}
