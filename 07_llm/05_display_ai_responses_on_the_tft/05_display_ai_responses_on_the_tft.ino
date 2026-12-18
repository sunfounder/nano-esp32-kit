/*
  An AI Advisor on the Panel
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  The board measures the room, asks a model what it means, and puts the answer on the screen
  instead of the Serial Monitor. Type a question in the Serial Monitor; every answer is shown
  on the display, wrapped to fit.

  Why this is not just "print it on a screen": a model writes sentences of unpredictable
  length, and a panel is a fixed 320 by 240. The whole lesson is that one problem - measure,
  wrap, page - which is what every device with a small screen has to do.

  The sensor reading is attached to every question, so you can ask "is this comfortable?"
  and get an answer about your actual room.

  Before uploading, fill in AI_KEY, WIFI_SSID and WIFI_PASS in the YOUR SETTINGS block at the top of this sketch.

  Libraries : ArduinoJson, SunFounder Nano ESP32 Extension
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

#include <SunFounder_NanoESP32_Extension.h>

SNE_Ext ext;

const uint8_t LIGHT_PIN = A2;       // A0/A1 belong to the panel
const uint8_t LINES       = 17;     // (240 - 34) / 12, the lines that fit under the header
const uint8_t CHAR_WIDTH  = 6;      // the built-in font is 5 px wide plus 1 px spacing
const uint8_t LINE_HEIGHT = 12;

// 320 / 6 is 53, not 40. The first version assumed 8 px per character and left the right
// fifth of the screen empty.
const uint8_t LINE_CHARS = 53;

String pending;

// ------------------------------------------------------- what a 5x7 font can draw
// The built-in font has 7 bit ASCII only. A model writes "the room's 20 C - it is fine" with
// typographic quotes and dashes, and every one of those bytes draws as a random glyph. The
// answer is therefore flattened to ASCII before it reaches the panel, and the prompt asks for
// plain text as well: neither side alone can be trusted.
String toAscii(const String &in) {
  String out;
  out.reserve(in.length());

  for (size_t i = 0; i < in.length(); i++) {
    unsigned char c = (unsigned char)in[i];

    if (c < 0x80) { out += (char)c; continue; }

    if (c == 0xE2 && i + 2 < in.length()) {
      unsigned char b = (unsigned char)in[i + 1];
      unsigned char d = (unsigned char)in[i + 2];
      if (b == 0x80 && (d == 0x9C || d == 0x9D)) { out += '"';  i += 2; continue; }
      if (b == 0x80 && (d == 0x98 || d == 0x99)) { out += '\''; i += 2; continue; }
      if (b == 0x80 && (d == 0x93 || d == 0x94)) { out += '-';  i += 2; continue; }
      if (b == 0x80 && d == 0xA6)                { out += '.';  i += 2; continue; }
    }
    if (c == 0xC2 && i + 1 < in.length()) {
      unsigned char b = (unsigned char)in[i + 1];
      if (b == 0xB0) { out += "deg"; i += 1; continue; }
      if (b == 0xB5) { out += "u";   i += 1; continue; }
    }

    out += '?';
    while (i + 1 < in.length() && (((unsigned char)in[i + 1]) & 0xC0) == 0x80) i++;
  }
  return out;
}
// ---------------------------------------------------------------- the screen
void wrapPrint(const String &wrapped) {
  const String text = toAscii(wrapped);   // the font has no curly quotes and no degree sign
  ext.display.fillRect(0, 30, ext.display.width(), ext.display.height() - 30, ST77XX_BLACK);
  ext.display.setTextSize(1);
  ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
  ext.display.setCursor(4, 34);

  uint8_t line = 0;
  uint8_t column = 0;
  size_t used = 0;

  for (; used < text.length() && line < LINES; used++) {
    char c = text[used];
    if (c == '\r') continue;
    if (c == '\n' || column >= LINE_CHARS) {
      line++;
      column = 0;
      if (line >= LINES) break;
      ext.display.setCursor(4, 34 + line * LINE_HEIGHT);
      if (c == '\n') continue;
    }
    ext.display.print(c);
    column++;
  }

  // the screen ran out before the text did: say so, instead of ending mid-sentence
  if (used < text.length()) {
    ext.display.setCursor(4, 34 + (LINES - 1) * LINE_HEIGHT);
    ext.display.print("...");
  }
}

void showStatus(const char *text, uint16_t colour) {
  ext.display.fillRect(0, 0, ext.display.width(), 30, colour);
  ext.display.setTextSize(2);
  ext.display.setTextColor(ST77XX_WHITE, colour);
  ext.display.setCursor(6, 7);
  ext.display.print(text);
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Display AI Responses on the TFT");

  // The panel comes up through the extension library: orientation, colour order and SPI
  // speed are calibrated there. begin(1) is landscape; do not call setRotation() afterwards -
  // the library already set the matching MADCTL and a later call would undo it.
  ext.display.begin(1);

  Serial.printf("panel %u x %u, rotation %u\n",
                ext.display.width(), ext.display.height(), ext.display.getRotation());
  showStatus("connecting", ST77XX_BLUE);

  if (!aiWifi()) {
    showStatus("no wi-fi", ST77XX_RED);
    Serial.println("stopping - no network");
    while (true) delay(1000);
  }
  showStatus("ready", ST77XX_GREEN);
  Serial.println("type a question, press Enter - the answer appears on the panel");
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\r') continue;
    if (c != '\n') { pending += c; continue; }

    if (pending.length() == 0) continue;
    String question = pending;
    pending = "";

    int light = analogRead(LIGHT_PIN);
    String prompt = String("A light sensor in this room reads ") + light +
                    " out of 4095 (higher is brighter). The user asks: " + question +
                    ". Answer in at most five short sentences, in plain ASCII, with no quotes, "
                    "no dashes and no degree signs.";

    Serial.println("--- sent to the model -------------------------------");
    Serial.printf("you:  %s  [light %d]\n", question.c_str(), light);
    Serial.println("--- model -> board ----------------------------------");
    showStatus("thinking...", ST77XX_BLUE);

    AiAnswer answer = aiAsk(prompt);
    if (answer.ok) {
      showStatus("answer", ST77XX_GREEN);
      wrapPrint(answer.text);
      Serial.printf("ai:   %s\n      %ld tokens\n\n", answer.text.c_str(), answer.totalTokens);
    } else {
      showStatus("failed", ST77XX_RED);
      wrapPrint(answer.error);
      Serial.printf("problem: %s\n\n", answer.error.c_str());
    }
    return;
  }
}
