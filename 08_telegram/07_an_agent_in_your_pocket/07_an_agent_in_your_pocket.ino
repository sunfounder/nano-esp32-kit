/*
  An Agent in Your Pocket
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  The last lesson of the book, and the only one that puts everything together:

    a phone  ->  Telegram  ->  a model with tools  ->  a pin

  Lesson 06 gave the bot a memory, so it can talk. Lesson 04 gave it a command table, so it can
  switch things - but only the four commands you wrote. Lesson 03 of chapter 7 gave a model tools,
  so it could decide for itself. This sketch is those three ideas in one place.

  Type "turn the light on" and it switches an LED. Type "is it dark in here?" and it measures
  first, then answers. Type "and now make it bright" and it knows what you were talking about.

  Libraries : UniversalTelegramBot (Brian Lough), ArduinoJson
*/
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>

// ---------------------------------------------------------------- YOUR SETTINGS
#define WIFI_SSID "your-network"
#define WIFI_PASS "your-password"
#define BOT_TOKEN    "your-bot-token"
#define CHAT_ID      "your-chat-id"        // required - see lesson 02


//  The model. Same three lines as chapter 7.
#define AI_KEY       "sk-your-key"
#define AI_MODEL     "gpt-4o-mini"
#define AI_PATH      "https://api.openai.com/v1/chat/completions"


#include "ai_client.h"

// ---------------------------------------------------------------- the hardware
// No card and no camera here on purpose: one sensor and one LED is enough to prove the point, and
// nothing in this lesson can fail for a reason that is not the lesson.
const uint8_t  LIGHT_PIN    = A0;
const uint8_t  LED_PIN      = LED_BUILTIN;
const uint8_t  MAX_ROUNDS   = 5;
const uint8_t  MAX_MESSAGES = 20;
const uint32_t POLL_MS      = 1000;
const uint16_t MESSAGE_CHUNK = 900;

// ---------------------------------------------------------------- the tools
// The model never sees a pin. It sees these three sentences.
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

WiFiClientSecure secured_client;
UniversalTelegramBot bot(BOT_TOKEN, secured_client);

String messagesJson;
long   totalTokens = 0;

// ---------------------------------------------------------------- memory
void freshConversation() {
  JsonDocument doc;
  JsonArray list = doc.to<JsonArray>();
  JsonObject system = list.add<JsonObject>();
  system["role"] = "system";
  system["content"] =
      "You control a light sensor on pin A0 and an LED. Use the tools instead of guessing - never "
      "invent a sensor value. Answer briefly and in plain ASCII, because this reaches a phone. "
      "When the request is done, say what you did in one short sentence.";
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

int messageCount() {
  JsonDocument doc;
  if (deserializeJson(doc, messagesJson)) return 0;
  return doc.as<JsonArray>().size();
}

void trimHistory() {
  JsonDocument doc;
  deserializeJson(doc, messagesJson);
  JsonArray list = doc.as<JsonArray>();
  while (list.size() > MAX_MESSAGES) list.remove(1);   // index 0 is the system prompt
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

// ---------------------------------------------------------------- doing
String runTool(const String &name, const String &arguments) {
  if (name == "read_light") {
    int raw = analogRead(LIGHT_PIN);
    int percent = map(raw, 0, 4095, 0, 100);
    Serial.printf("  -> light %d (%d%%)\n", raw, percent);
    return String("{\"raw\":") + raw + ",\"percent\":" + percent + "}";
  }

  if (name == "set_led") {
    bool on = arguments.indexOf("on") >= 0 && arguments.indexOf("off") < 0;
    digitalWrite(LED_PIN, on ? HIGH : LOW);
    Serial.printf("  -> LED %s\n", on ? "on" : "off");
    return String("{\"led\":\"") + (on ? "on" : "off") + "\"}";
  }

  Serial.printf("  -> unknown tool %s\n", name.c_str());
  return "{\"error\":\"unknown tool\"}";
}

// ---------------------------------------------------------------- telegram plumbing
void sendLong(const String &chat, const String &text) {
  if (text.length() <= MESSAGE_CHUNK) {
    bot.sendMessage(chat, text, "");
    return;
  }
  uint16_t start = 0;
  while (start < text.length()) {
    uint16_t take = min((uint16_t)MESSAGE_CHUNK, (uint16_t)(text.length() - start));
    uint16_t cut = take;
    if (start + take < text.length()) {
      int space = text.lastIndexOf(' ', start + take);
      if (space > (int)start) cut = space - start;
    }
    bot.sendMessage(chat, text.substring(start, start + cut), "");
    start += cut;
    if (start < text.length() && text[start] == ' ') start++;
    delay(300);
  }
}

// ---------------------------------------------------------------- one message, one goal
void handle(const String &chat, const String &text) {
  addMessage("user", text);

  Serial.println();
  Serial.println("--- sent to the model -------------------------------");
  Serial.printf("history: %d messages\n", messageCount());
  Serial.println("you   : " + text);
  Serial.println("tools : read_light, set_led");
  Serial.printf("heap %u, largest free block %u\n", ESP.getFreeHeap(), ESP.getMaxAllocHeap());

  for (uint8_t round = 1; round <= MAX_ROUNDS; round++) {
    AiToolCall call;
    AiAnswer reply = aiToolRound(messagesJson, TOOLS_JSON, &call);

    if (!reply.ok) {
      // take the question back out, so the next attempt does not leave a hole in the history
      JsonDocument doc;
      deserializeJson(doc, messagesJson);
      doc.as<JsonArray>().remove(doc.as<JsonArray>().size() - 1);
      messagesJson = "";
      serializeJson(doc, messagesJson);
      Serial.println("problem: " + reply.error);
      bot.sendMessage(chat, "The model did not answer: " + reply.error, "");
      return;
    }

    totalTokens += reply.totalTokens;

    if (!call.present) {
      addMessage("assistant", reply.text);
      trimHistory();
      Serial.println("--- model -> board ----------------------------------");
      Serial.println("answer: " + reply.text);
      Serial.printf("        (%ld tokens, %d messages kept)\n",
                    reply.totalTokens, messageCount());
      sendLong(chat, reply.text);
      return;
    }

    Serial.println();
    Serial.println("--- model -> board (parsed) -------------------------");
    Serial.printf("wants: %s %s\n", call.name.c_str(), call.arguments.c_str());
    Serial.printf("raw  : {\"id\":\"%s\",\"name\":\"%s\",\"arguments\":%s}\n",
                  call.id.c_str(), call.name.c_str(),
                  call.arguments.length() ? call.arguments.c_str() : "\"{}\"");

    String result = runTool(call.name, call.arguments);
    Serial.println("--- board -> model ----------------------------------");
    Serial.println("result: " + result);
    appendToolExchange(call, result);
  }

  Serial.println("stopped: the model kept asking for tools");
  bot.sendMessage(chat, "I stopped after " + String(MAX_ROUNDS) +
                        " steps - the request was too vague for me.", "");
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("An Agent in Your Pocket");

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  pinMode(LIGHT_PIN, INPUT);

  if (String(CHAT_ID) == "your-chat-id") {
    Serial.println("fill in CHAT_ID first - see lesson 02");
    while (true) delay(1000);
  }
  if (String(AI_KEY) == "sk-your-key") {
    Serial.println("fill in AI_KEY first - see chapter 7");
    while (true) delay(1000);
  }

  Serial.printf("joining %s", WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  uint32_t start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 20000) {
    delay(500);
    Serial.print('.');
  }
  Serial.println();
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("no Wi-Fi - 2.4 GHz only");
    while (true) delay(1000);
  }
  secured_client.setInsecure();

  freshConversation();
  Serial.printf("model: %s\n", AI_MODEL);
  Serial.println("send a message: \"turn the light on\", \"is it dark in here?\"");
  bot.sendMessage(CHAT_ID, "Board online. Ask me about the light, or tell me to switch the LED.",
                  "");
}

void loop() {
  static uint32_t lastPoll = 0;
  if (millis() - lastPoll < POLL_MS) { delay(50); return; }
  lastPoll = millis();

  int count = bot.getUpdates(bot.last_message_received + 1);
  while (count) {
    for (int i = 0; i < count; i++) {
      String from = String(bot.messages[i].chat_id.c_str());
      String text = bot.messages[i].text;
      text.trim();

      if (from != String(CHAT_ID)) {
        Serial.printf("REFUSED %s\n", from.c_str());
        continue;
      }

      String lower = text;
      lower.toLowerCase();
      Serial.printf("%s\n", text.c_str());

      if (lower == "/clear") {
        freshConversation();
        bot.sendMessage(from, "Forgotten. " + String(totalTokens) + " tokens spent so far.", "");
      } else if (lower == "/model") {
        bot.sendMessage(from, String("Model: ") + AI_MODEL +
                                "\nMessages kept: " + messageCount() +
                                "\nTokens spent: " + totalTokens, "");
      } else if (lower == "/start" || lower == "/help") {
        bot.sendMessage(from,
                        "Ask for something and I will do it:\n"
                        "  is it dark in here?\n"
                        "  turn the light on\n"
                        "  and now make it bright in here\n"
                        "/clear forgets the conversation.",
                        "");
      } else if (lower.startsWith("/")) {
        bot.sendMessage(from, "Unknown command. /help lists them.", "");
      } else {
        bot.sendChatAction(from, "typing");
        handle(from, text);
      }
    }
    delay(500);
    count = bot.getUpdates(bot.last_message_received + 1);
  }
}
