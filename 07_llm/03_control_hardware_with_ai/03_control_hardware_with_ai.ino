/*
  Let It Decide
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Last lesson the model could look at the room. This lesson it can change it.

  The board measures the light, the model decides whether that calls for a lamp, and the board
  switches one. The model never touches a pin: it asks for an action by name, and runTool() is the
  only thing in this sketch that writes to a GPIO.

  Try it with your hand over the sensor, then without. Same code, different outcome, because the
  model is deciding rather than following a rule you wrote.

  Libraries : ArduinoJson
*/

// ---------------------------------------------------------------- YOUR SETTINGS
#define WIFI_SSID    "your-network"
#define WIFI_PASS    "your-password"

#define AI_KEY       "sk-your-key"
#define AI_MODEL     "gpt-4o-mini"
#define AI_PATH      "https://api.openai.com/v1/chat/completions"

#include "ai_client.h"

// ---------------------------------------------------------------- the tools
const char *TOOLS_JSON = R"json([
  {"type":"function","function":{
    "name":"read_light",
    "description":"Read the light sensor. Returns 0 to 4095, higher is brighter.",
    "parameters":{"type":"object","properties":{},"required":[]}}},
  {"type":"function","function":{
    "name":"set_led",
    "description":"Switch the on-board LED on or off.",
    "parameters":{"type":"object","properties":{
      "state":{"type":"string","enum":["on","off"]}},
      "required":["state"]}}}
])json";

const uint8_t  LIGHT_PIN  = A0;          // A4 if the TFT panel is attached
const uint8_t  LED_PIN    = LED_BUILTIN;
const uint8_t  MAX_ROUNDS = 6;
const uint8_t  BUTTON_PIN = 15;          // BOOT

// The goal. Try changing it after the first run - the loop does not care what it says.
const char *GOAL = "It might be too dark to read in this room. Check, and do what is needed.";

// ---------------------------------------------------------------- running a tool
// This is the part the model cannot do. It returns a short string, which is what the model will
// see as the tool's result.
String runTool(const String &name, const String &arguments) {
  if (name == "read_light") {
    int raw = analogRead(LIGHT_PIN);
    int percent = map(raw, 0, 4095, 0, 100);
    Serial.printf("   -> measured raw %d (%d%%)\n", raw, percent);
    return String("{\"raw\":") + raw + ",\"percent\":" + percent + "}";
  }

  if (name == "set_led") {
    bool on = arguments.indexOf("on") >= 0 && arguments.indexOf("off") < 0;
    digitalWrite(LED_PIN, on ? HIGH : LOW);
    Serial.printf("   -> LED %s\n", on ? "on" : "off");
    return String("{\"led\":\"") + (on ? "on" : "off") + "\"}";
  }

  Serial.printf("   -> unknown tool %s\n", name.c_str());
  return "{\"error\":\"unknown tool\"}";
}

// ---------------------------------------------------------------- the message list
String messagesJson;
long   totalTokens = 0;

void startConversation() {
  JsonDocument doc;
  JsonArray list = doc.to<JsonArray>();

  JsonObject system = list.add<JsonObject>();
  system["role"] = "system";
  system["content"] =
      "You control a light sensor on pin A0 and an LED on the built-in pin. "
      "Use the tools to find out what you need; never guess a sensor value. "
      "When the goal is met, answer in one short sentence.";

  JsonObject user = list.add<JsonObject>();
  user["role"] = "user";
  user["content"] = GOAL;

  serializeJson(list, messagesJson);
}

// Append the assistant's request and our result, so the next round sees both.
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

// Everything that is said, in the order it is said. Nothing about rounds or indexes - just the
// conversation, because that is what this lesson is about.
void runGoal() {
  startConversation();
  totalTokens = 0;

  Serial.println();
  Serial.println("--- sent to the model -------------------------------");
  Serial.println("goal  : " + String(GOAL));
  Serial.println("tools : read_light, set_led");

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
      Serial.printf("(%ld tokens)\n", totalTokens);
      return;
    }

    Serial.println();
    Serial.println("--- model -> board (parsed) -------------------------");
    Serial.printf("wants: %s %s\n", call.name.c_str(), call.arguments.c_str());
    // The line above is a summary. This is what the fields actually are. The id matters: the
    // result has to come back with it, or the model cannot tell which request it belongs to.
    Serial.printf("raw  : {\"id\":\"%s\",\"name\":\"%s\",\"arguments\":%s}\n",
                  call.id.c_str(), call.name.c_str(),
                  call.arguments.length() ? call.arguments.c_str() : "\"{}\"");

    String result = runTool(call.name, call.arguments);

    Serial.println();
    Serial.println("--- board -> model ----------------------------------");
    Serial.println("result: " + result);

    appendToolExchange(call, result);
  }

  Serial.println();
  Serial.println("stopped: the model kept asking for tools");
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Control Hardware with AI");

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  pinMode(LIGHT_PIN, INPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  if (String(AI_KEY) == "sk-your-key") {
    Serial.println("fill in AI_KEY at the top of this sketch");
    while (true) delay(1000);
  }
  if (!aiWifi()) { while (true) delay(1000); }

  Serial.printf("model: %s\n", AI_MODEL);
  Serial.println("press BOOT and the model will check the room and act");
  Serial.println("press it again any time - each press is a fresh measurement");
}

void loop() {
  if (digitalRead(BUTTON_PIN) != LOW) { delay(20); return; }

  runGoal();

  while (digitalRead(BUTTON_PIN) == LOW) delay(20);   // wait for the release
}
