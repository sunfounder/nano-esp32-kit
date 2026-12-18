/*
  Your Own Agent
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  The last lesson of the chapter, and the first one that is a product rather than a technique.

  Press BOOT and the board is given one goal - "look after this plant" - and works out the steps
  itself: measure the light, decide whether the lamp is needed, switch it, take a photograph and
  keep it, then answer in a sentence. It remembers what it did last time, so "the plant is
  happier than before" is a thing it can say.

  Everything used here was built in this chapter: the client from lesson 01, the tools from
  lesson 07, the loop from lesson 08, the memory from lesson 09, and the camera from the camera
  chapter. Nothing new - and that is the point of a final project.

  Wiring: light sensor short leg to 3V3, long leg to A2, and 5.1 kohm from that leg to GND.

  Libraries : ArduinoJson, SunFounder Nano ESP32 Extension
*/

// ---------------------------------------------------------------- YOUR SETTINGS
#define WIFI_SSID    "your-network"
#define WIFI_PASS    "your-password"

#define AI_KEY       "sk-your-key"
#define AI_MODEL     "gpt-4o-mini"
#define AI_PATH      "https://api.openai.com/v1/chat/completions"

#include "ai_client.h"
#include <SunFounder_NanoESP32_Extension.h>

SNE_Ext ext;

const char *TOOLS_JSON = R"json([
  {"type":"function","function":{
    "name":"read_light",
    "description":"Read the light sensor next to the plant. 0 to 4095, higher is brighter.",
    "parameters":{"type":"object","properties":{},"required":[]}}},
  {"type":"function","function":{
    "name":"set_lamp",
    "description":"Switch the grow lamp on or off.",
    "parameters":{"type":"object","properties":{
      "state":{"type":"string","enum":["on","off"]}},
      "required":["state"]}}},
  {"type":"function","function":{
    "name":"take_photo",
    "description":"Photograph the plant and keep the picture on the card.",
    "parameters":{"type":"object","properties":{},"required":[]}}}
])json";

const uint8_t  LIGHT_PIN   = A2;
const uint8_t  LAMP_PIN    = D2;
const uint8_t  BUTTON_PIN  = 15;          // BOOT
const uint8_t  MAX_ROUNDS  = 8;
const uint8_t  MAX_MESSAGES = 30;

String messagesJson;
long   totalTokens = 0;
uint16_t photoNumber = 1;

// ---------------------------------------------------------------- the tools
String runTool(const String &name, const String &arguments) {
  if (name == "read_light") {
    int raw = analogRead(LIGHT_PIN);
    int percent = map(raw, 0, 4095, 0, 100);
    Serial.printf("   -> light %d (%d%%)\n", raw, percent);
    return String("{\"raw\":") + raw + ",\"percent\":" + percent + "}";
  }

  if (name == "set_lamp") {
    bool on = arguments.indexOf("on") >= 0 && arguments.indexOf("off") < 0;
    digitalWrite(LAMP_PIN, on ? HIGH : LOW);
    Serial.printf("   -> lamp %s\n", on ? "on" : "off");
    return String("{\"lamp\":\"") + (on ? "on" : "off") + "\"}";
  }

  if (name == "take_photo") {
    char path[40];
    snprintf(path, sizeof(path), "/sdcard/PLANT_%04u.JPG", photoNumber);

    size_t jpgLen = 0;
    uint8_t *jpg = ext.camera.captureJpeg(&jpgLen, 85);
    if (!jpg) return "{\"error\":\"camera did not answer\"}";

    bool saved = false;
    FILE *file = ext.sd.open(path, "wb");
    if (file) {
      saved = (fwrite(jpg, 1, jpgLen, file) == jpgLen);
      ext.sd.close(file);
    }
    free(jpg);

    if (!saved) return "{\"error\":\"could not save the photo\"}";
    Serial.printf("   -> saved %s\n", path);
    photoNumber++;
    return String("{\"photo\":\"") + path + "\"}";
  }

  return "{\"error\":\"unknown tool\"}";
}

// ---------------------------------------------------------------- memory
void freshConversation() {
  JsonDocument doc;
  JsonArray list = doc.to<JsonArray>();
  JsonObject system = list.add<JsonObject>();
  system["role"] = "system";
  system["content"] =
      "You are looking after a house plant. Tools: read_light, set_lamp, take_photo. "
      "Never guess a reading. If the light is below 30 percent, turn the lamp on; otherwise "
      "leave it off. Take one photograph per visit. Finish with one short sentence for the owner.";
  serializeJson(list, messagesJson);
}

void addMessage(const char *role, const String &content) {
  JsonDocument doc;
  deserializeJson(doc, messagesJson);
  JsonArray list = doc.as<JsonArray>();
  JsonObject one = list.add<JsonObject>();
  one["role"] = role;
  one["content"] = content;
  messagesJson = "";
  serializeJson(list, messagesJson);
}

void trimHistory() {
  JsonDocument doc;
  deserializeJson(doc, messagesJson);
  JsonArray list = doc.as<JsonArray>();
  while (list.size() > MAX_MESSAGES) {
    list.remove(1);
    Serial.println("   (oldest exchange dropped)");
  }
  messagesJson = "";
  serializeJson(list, messagesJson);
}

void appendToolExchange(const AiToolCall &call, const String &result) {
  JsonDocument doc;
  deserializeJson(doc, messagesJson);
  JsonArray list = doc.as<JsonArray>();

  JsonObject assistant = list.add<JsonObject>();
  assistant["role"] = "assistant";
  assistant["content"] = "";
  JsonArray calls = assistant["tool_calls"].to<JsonArray>();
  JsonObject one = calls.add<JsonObject>();
  one["id"] = call.id;
  one["type"] = "function";
  one["function"]["name"] = call.name;
  one["function"]["arguments"] = call.arguments;

  JsonObject tool = list.add<JsonObject>();
  tool["role"] = "tool";
  tool["tool_call_id"] = call.id;
  tool["content"] = result;

  messagesJson = "";
  serializeJson(list, messagesJson);
}

// ---------------------------------------------------------------- one visit
// How much history the agent is carrying into this visit.
int messageCount() {
  JsonDocument doc;
  if (deserializeJson(doc, messagesJson)) return 0;
  return doc.as<JsonArray>().size();
}

void visit() {
  addMessage("user", "Check the plant now and look after it.");
  Serial.println("--- sent to the model -------------------------------");
  Serial.println("goal  : check the plant now and look after it");
  Serial.println("tools : read_light, set_lamp, take_photo");
  Serial.printf("history: %d messages before this visit\n", messageCount() - 1);
  Serial.println("--- model -> board ----------------------------------");

  for (uint8_t round = 1; round <= MAX_ROUNDS; round++) {
    AiToolCall call;
    AiAnswer answer = aiToolRound(messagesJson, TOOLS_JSON, &call);
    if (!answer.ok) {
      Serial.printf("problem: %s\n", answer.error.c_str());
      return;
    }
    totalTokens += answer.totalTokens;

    if (!call.present) {
      Serial.println();
      Serial.println("--- final answer ------------------------------------");
      Serial.println(answer.text);
      addMessage("assistant", answer.text);
      trimHistory();
      return;
    }

    Serial.println();
    Serial.println("--- model -> board (parsed) -------------------------");
    Serial.printf("wants: %s %s\n", call.name.c_str(), call.arguments.c_str());
    Serial.printf("raw  : {\"id\":\"%s\",\"name\":\"%s\",\"arguments\":%s}\n",
                  call.id.c_str(), call.name.c_str(),
                  call.arguments.length() ? call.arguments.c_str() : "\"{}\"");
    String result = runTool(call.name, call.arguments);
    Serial.println();
    Serial.println("--- board -> model ----------------------------------");
    Serial.println("result: " + result);
    appendToolExchange(call, result);
  }
  Serial.println("stopped: too many steps");
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Your Own Agent");

  pinMode(LAMP_PIN, OUTPUT);
  digitalWrite(LAMP_PIN, LOW);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LIGHT_PIN, INPUT);

  if (!ext.sd.begin()) { while (true) delay(1000); }
  if (!ext.camera.begin()) {
    Serial.println("camera did not start");
    while (true) delay(1000);
  }
  if (!aiWifi()) { while (true) delay(1000); }

  freshConversation();
  Serial.printf("model: %s\n", AI_MODEL);
  Serial.println("press BOOT to look after the plant");
}

void loop() {
  if (digitalRead(BUTTON_PIN) != LOW) { delay(20); return; }

  visit();
  Serial.printf("total tokens: %ld\n\n", totalTokens);

  while (digitalRead(BUTTON_PIN) == LOW) delay(20);
}
