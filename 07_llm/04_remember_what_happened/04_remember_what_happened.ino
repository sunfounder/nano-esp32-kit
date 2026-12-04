/*
  Remember What Happened
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  The last two lessons forgot everything between goals: each run started from a fresh system
  prompt and one question. This one keeps the conversation, so the second goal can refer to the
  first - "and now make it brighter" only makes sense if it remembers what it just did.

  Memory is not free, and this sketch makes the price visible: the token count per request goes
  up as the history grows, and the history is trimmed when it gets long. Watch the number.

  Commands (Serial Monitor, one line each):
    any sentence           -> a goal; the agent runs the loop and remembers everything
    clear                  -> forget the conversation, keep the system prompt
    tokens                 -> how much of the budget the history is using now

  Libraries : ArduinoJson
*/

// ---------------------------------------------------------------- YOUR SETTINGS
#define WIFI_SSID    "your-network"
#define WIFI_PASS    "your-password"

#define AI_KEY       "sk-your-key"
#define AI_MODEL     "gpt-4o-mini"
#define AI_PATH      "https://api.openai.com/v1/chat/completions"

#include "ai_client.h"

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

const uint8_t  LIGHT_PIN    = A0;
const uint8_t  LED_PIN      = LED_BUILTIN;
const uint8_t  MAX_ROUNDS   = 6;

// Memory is bounded on purpose. 24 messages is roughly three exchanges with their tool results;
// beyond that the old ones are dropped, oldest first, and the system prompt is never dropped.
const uint8_t  MAX_MESSAGES = 24;

String messagesJson;
long   totalTokens = 0;

void freshConversation() {
  JsonDocument doc;
  JsonArray list = doc.to<JsonArray>();
  JsonObject system = list.add<JsonObject>();
  system["role"] = "system";
  system["content"] =
      "You control a light sensor on pin A0 and an LED on the built-in pin. "
      "Use the tools to find out what you need; never guess a sensor value. "
      "When the goal is met, answer in one short sentence.";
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

// Drop the oldest exchange, but never the system prompt in slot 0.
void trimHistory() {
  JsonDocument doc;
  deserializeJson(doc, messagesJson);
  JsonArray list = doc.as<JsonArray>();

  while (list.size() > MAX_MESSAGES) {
    list.remove(1);                 // index 0 is the system prompt
    Serial.println("   (oldest exchange dropped)");
  }
  messagesJson = "";
  serializeJson(list, messagesJson);
}

String runTool(const String &name, const String &arguments) {
  if (name == "read_light") {
    int raw = analogRead(LIGHT_PIN);
    int percent = map(raw, 0, 4095, 0, 100);
    Serial.printf("   -> raw %d (%d%%)\n", raw, percent);
    return String("{\"raw\":") + raw + ",\"percent\":" + percent + "}";
  }
  if (name == "set_led") {
    bool on = arguments.indexOf("on") >= 0 && arguments.indexOf("off") < 0;
    digitalWrite(LED_PIN, on ? HIGH : LOW);
    Serial.printf("   -> LED %s\n", on ? "on" : "off");
    return String("{\"led\":\"") + (on ? "on" : "off") + "\"}";
  }
  return "{\"error\":\"unknown tool\"}";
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

// How much the board is carrying. This number only ever goes up - and it is what you pay for.
int messageCount() {
  JsonDocument doc;
  if (deserializeJson(doc, messagesJson)) return 0;
  return doc.as<JsonArray>().size();
}

void runGoal(const String &goal) {
  addMessage("user", goal);
  Serial.println("--- sent to the model -------------------------------");
  Serial.println("goal  : " + goal);
  Serial.println("tools : read_light, set_led");
  Serial.printf("history: %d messages before this goal\n", messageCount() - 1);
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
      Serial.printf("(%ld tokens in this conversation)\n", totalTokens);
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
  Serial.println("stopped: too many rounds");
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Remember What Happened");

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  pinMode(LIGHT_PIN, INPUT);

  if (String(AI_KEY) == "sk-your-key") {
    Serial.println("fill in AI_KEY at the top of this sketch");
    while (true) delay(1000);
  }
  if (!aiWifi()) { while (true) delay(1000); }

  freshConversation();
  Serial.printf("model: %s\n", AI_MODEL);
  Serial.println("type a goal and press Enter. \"clear\" forgets, \"tokens\" reports usage.");
  Serial.println();
}

void loop() {
  static String line;

  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\r') continue;
    if (c != '\n') { line += c; continue; }

    line.trim();
    if (line.length() == 0) { line = ""; return; }

    String lower = line;
    lower.toLowerCase();

    if (lower == "clear") {
      freshConversation();
      Serial.println("conversation cleared\n");
    } else if (lower == "tokens") {
      Serial.printf("%ld tokens in total so far\n\n", totalTokens);
    } else {
      Serial.println();
      runGoal(line);
      Serial.println();
    }
    line = "";
  }
}
