/*
  Ask the AI From Telegram
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Chapter 7 taught the board to talk to a model, and to remember the conversation. Chapter 8 taught
  it to talk to Telegram. This lesson puts the two together, and the result is the thing you
  actually wanted on page one: a bot in your phone that answers like a normal assistant.

  Ask something. Then ask "and what about the second one?" - it knows. Send /clear when you want it
  to forget, because a chat that never ends never stops costing money.

  Commands:
    /ask <question>   continue the conversation
    /clear            forget everything, keep the system prompt
    /model            which model and endpoint this board is using
    /help             this list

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

const uint32_t POLL_MS      = 1000;
const uint16_t MESSAGE_CHUNK = 900;      // Telegram rejects very long messages
const uint8_t  MAX_MESSAGES  = 16;       // about four exchanges, then the oldest one goes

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
      "You are a small assistant running on an ESP32 board, answering through a chat window on a "
      "phone. Keep answers short and plain: no markdown tables, no long lists. Use plain ASCII.";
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

// A chat never ends, so the history has to. Index 0 is the system prompt and is never dropped.
void trimHistory() {
  JsonDocument doc;
  deserializeJson(doc, messagesJson);
  JsonArray list = doc.as<JsonArray>();
  while (list.size() > MAX_MESSAGES) list.remove(1);
  messagesJson = "";
  serializeJson(list, messagesJson);
}

// ---------------------------------------------------------------- a model answer writes paragraphs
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

void answer(const String &chat, const String &question) {
  addMessage("user", question);

  Serial.println();
  Serial.println("--- sent to the model -------------------------------");
  Serial.printf("history: %d messages\n", messageCount());
  Serial.println("you   : " + question);
  Serial.println("--- model -> board ----------------------------------");

  uint32_t t0 = millis();
  AiAnswer reply = aiChat(messagesJson);

  if (!reply.ok) {
    // the failed question is taken back out, so a retry does not leave a hole in the history
    JsonDocument doc;
    deserializeJson(doc, messagesJson);
    doc.as<JsonArray>().remove(doc.as<JsonArray>().size() - 1);
    messagesJson = "";
    serializeJson(doc, messagesJson);

    Serial.println("problem: " + reply.error);
    bot.sendMessage(chat, "The model did not answer: " + reply.error, "");
    return;
  }

  addMessage("assistant", reply.text);
  trimHistory();
  totalTokens += reply.totalTokens;

  Serial.printf("answer: %s\n", reply.text.c_str());
  Serial.printf("        (%ld tokens, %ld ms, %d messages kept)\n",
                reply.totalTokens, millis() - t0, messageCount());
  sendLong(chat, reply.text);
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Ask the AI From Telegram");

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
  bot.sendMessage(CHAT_ID, "Board online with " + String(AI_MODEL) +
                           ".\nAsk me anything: /ask what is an ESP32?", "");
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

      if (lower.startsWith("/ask ")) {
        String question = text.substring(5);
        question.trim();
        if (question.length() == 0) {
          bot.sendMessage(from, "Ask me something: /ask what is a GPIO pin?", "");
          continue;
        }
        bot.sendChatAction(from, "typing");   // the header shows "typing...", nothing is posted
        answer(from, question);

      } else if (lower == "/clear") {
        freshConversation();
        bot.sendMessage(from, "Forgotten. " + String(totalTokens) + " tokens spent so far.", "");
        Serial.printf("conversation cleared (%ld tokens so far)\n", totalTokens);

      } else if (lower == "/model") {
        bot.sendMessage(from, String("Model: ") + AI_MODEL + "\nEndpoint: " + AI_PATH +
                                "\nMessages kept: " + messageCount(), "");

      } else if (lower == "/start" || lower == "/help") {
        bot.sendMessage(from,
                        "Commands:\n"
                        "  /ask <question>  - same as typing it\n"
                        "  /clear           - forget it and start over\n"
                        "  /model           - which model is in use\n"
                        "Or just type: anything without a slash is a question.\n"
                        "It remembers the last few exchanges, so follow-ups work.",
                        "");

      } else if (lower.startsWith("/")) {
        bot.sendMessage(from, "Unknown command. /help lists them.", "");

      } else {
        // no slash, so it is just something you typed - and that is what a chat is
        bot.sendChatAction(from, "typing");
        answer(from, text);
      }
    }
    delay(500);
    count = bot.getUpdates(bot.last_message_received + 1);
  }
}
