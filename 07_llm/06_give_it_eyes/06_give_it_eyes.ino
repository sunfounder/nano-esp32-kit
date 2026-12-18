/*
  Send a Picture, and Act on the Answer
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Press BOOT: the camera takes a picture, the picture is kept on the card, and the same picture
  is sent to a model that can see. The answer comes back as text, and a small function turns it
  into a decision - and the board acts on it.

  Everything that talks to the model lives in ai_client.h, next to the text-only call from the
  earlier lessons. What is left here is the part specific to this idea: take a frame, keep it,
  ask about it, and act on the answer.

  Before uploading: fill in the YOUR SETTINGS block at the top of this sketch.

  Libraries : ArduinoJson, esp_new_jpeg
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

// The shutter is the on-board BOOT button, so nothing has to be wired. Its Arduino pin number
// is 15 on this board package; if BOOT does nothing, try 0 - the same button, numbered the
// other way.
#define SHUTTER_PIN  15

#include "ai_client.h"

#include <SunFounder_NanoESP32_Extension.h>

SNE_Ext ext;

const uint8_t  BUTTON_PIN = SHUTTER_PIN;   // BOOT
const uint8_t  LED_PIN    = LED_BUILTIN;
const uint16_t HOLD_MS    = 3000;     // the light stays on this long after a "yes"

uint16_t photoNumber = 1;

// One place, one decision. Change this line to change what the camera reacts to.
bool answerMeansYes(const String &answer) {
  String lower = answer;
  lower.toLowerCase();
  return lower.indexOf("yes")   >= 0 || lower.indexOf("person") >= 0 ||
         lower.indexOf("people") >= 0 || lower.indexOf("someone") >= 0 ||
         lower.indexOf("hand")  >= 0 || lower.indexOf("face")   >= 0;
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Give It Eyes");

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  if (!ext.sd.begin()) { while (true) delay(1000); }
  if (!ext.camera.begin()) {
    Serial.println("camera did not start");
    while (true) delay(1000);
  }
  if (!aiWifi()) { while (true) delay(1000); }

  Serial.printf("vision model: %s\n", VISION_MODEL);
  Serial.println("point the camera at something and press BOOT");
}

void takePictureAndAct() {
  // ---- 1. keep the picture first
  char path[40];
  snprintf(path, sizeof(path), "/sdcard/AI_%04u.JPG", photoNumber);

  size_t jpgLen = 0;
  uint8_t *jpg = ext.camera.captureJpeg(&jpgLen, 85);
  if (!jpg) { Serial.println("no frame"); return; }

  bool saved = false;
  FILE *file = ext.sd.open(path, "wb");
  if (file) {
    saved = (fwrite(jpg, 1, jpgLen, file) == jpgLen);
    ext.sd.close(file);
  }
  free(jpg);
  if (!saved) { Serial.println("could not save the picture"); return; }
  photoNumber++;

  // ---- 2. read it back and ask about that file
  uint8_t *jpeg = nullptr;
  size_t jpegLength = 0;
  if (!aiReadFile(path, &jpeg, &jpegLength)) {
    Serial.println("could not read the picture back");
    return;
  }

  Serial.println();
  Serial.println("--- sent to the model -------------------------------");
  Serial.printf("image : %s (%u bytes, base64 inside the request)\n", path, (unsigned)jpegLength);
  Serial.println("asking: is there a person or a hand in this picture?");
  Serial.println("--- model -> board ----------------------------------");

  AiAnswer answer = aiAskImage("Is there a person or a hand in this picture? "
                               "Answer with yes or no, then one short sentence.",
                               jpeg, jpegLength);
  free(jpeg);

  if (!answer.ok) {
    Serial.printf("problem: %s\nthe photo is still on the card\n", answer.error.c_str());
    return;
  }

  // ---- 3. act on it
  bool yes = answerMeansYes(answer.text);
  Serial.printf("ai:  %s\n", answer.text.c_str());
  Serial.println("--- board -------------------------------------------");
  Serial.printf("keyword says yes? %s -> %s\n", yes ? "yes" : "no",
                yes ? "light on for 3 s" : "nothing to do");

  if (yes) {
    digitalWrite(LED_PIN, HIGH);
    delay(HOLD_MS);
    digitalWrite(LED_PIN, LOW);
  }
}

void loop() {
  if (digitalRead(BUTTON_PIN) != LOW) { delay(20); return; }

  takePictureAndAct();

  // one wait for the release, on every path, so a held button cannot retrigger
  while (digitalRead(BUTTON_PIN) == LOW) delay(20);
}
