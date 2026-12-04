/*
  Telegram Remote Control
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  A bot answers messages you send from your phone. Type "on" and the on-board LED lights; type
  "off" and it goes out. The board is not reachable from the internet at all: it asks Telegram
  for new messages, so it only needs a connection out, never an open port.

  Fill in the four lines below before uploading. The lesson explains how to get a token and how
  to find your chat id - those two are the only things that ever hold students up.

  Libraries : UniversalTelegramBot (Brian Lough), ArduinoJson
*/
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>

// ---------------------------------------------------------------- YOUR SETTINGS
//  ---- your network; 2.4 GHz only ----
#define WIFI_SSID "your-network"
#define WIFI_PASS "your-password"

//  ---- your bot ----
//  token   from @BotFather, looks like 123456789:AAH...
#define BOT_TOKEN    "your-bot-token"

//  chat id  the number of the chat allowed to control this board
//  leave it empty ("") to accept the first chat that writes to the bot, then copy the
//  number the Serial Monitor prints into this line.
#define CHAT_ID      ""

const uint8_t LED_PIN = LED_BUILTIN;        // the yellow LED, D13
const uint32_t POLL_MS = 1000;              // how often to ask Telegram for new messages

WiFiClientSecure secured_client;
UniversalTelegramBot bot(BOT_TOKEN, secured_client);

String allowedChat = CHAT_ID;               // filled at run time when CHAT_ID is empty

void greet(uint8_t pin) {
  digitalWrite(pin, HIGH);
  delay(150);
  digitalWrite(pin, LOW);
}

String stateNow() {
  return digitalRead(LED_PIN) ? "on" : "off";
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Telegram Remote Control");

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  if (String(WIFI_SSID) == "your-network") {
    Serial.println("fill in WIFI_SSID and WIFI_PASS first");
    while (true) delay(1000);
  }
  if (String(BOT_TOKEN) == "your-bot-token") {
    Serial.println("fill in BOT_TOKEN first - see the lesson for how to get one");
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
    Serial.println("no Wi-Fi - check the name, the password and that it is 2.4 GHz");
    while (true) delay(1000);
  }
  Serial.printf("connected, address %s\n", WiFi.localIP().toString().c_str());

  secured_client.setInsecure();            // no certificate store on this board

  if (allowedChat.length() == 0) {
    Serial.println("CHAT_ID is empty: the first chat that writes becomes the owner, and that");
    Serial.println("is forgotten again on every reset. Fine for this lesson, not for the next");
    Serial.println("ones - copy the id printed below into CHAT_ID when you see it.");
  } else {
    Serial.printf("only chat %s may control this board\\n", allowedChat.c_str());
  }

  Serial.println("send /start to your bot from your phone");
}

void loop() {
  static uint32_t lastPoll = 0;
  if (millis() - lastPoll < POLL_MS) { delay(50); return; }
  lastPoll = millis();

  int count = bot.getUpdates(bot.last_message_received + 1);
  while (count) {
    Serial.printf("%d new message(s)\n", count);

    for (int i = 0; i < count; i++) {
      String from = String(bot.messages[i].chat_id.c_str());
      String text = bot.messages[i].text;
      String who  = bot.messages[i].from_name;
      text.trim();
      String lower = text;
      lower.toLowerCase();

      Serial.printf("from %s (%s): %s\n", who.c_str(), from.c_str(), text.c_str());

      // the first chat that writes becomes the allowed one when CHAT_ID is empty
      if (allowedChat.length() == 0) {
        allowedChat = from;
        Serial.printf("this bot now answers only chat %s - copy that number into CHAT_ID\n",
                      allowedChat.c_str());
      }
      if (from != allowedChat) {
        bot.sendMessage(from, "This bot belongs to someone else.", "");
        continue;
      }

      if (lower == "/start") {
        bot.sendMessage(allowedChat,
                        "Hello " + who + ". Send \"on\" or \"off\" to control the LED, "
                        "or \"status\" to ask what it is doing.", "");
        greet(LED_PIN);
      } else if (lower == "on") {
        digitalWrite(LED_PIN, HIGH);
        bot.sendMessage(allowedChat, "LED is on.", "");
      } else if (lower == "off") {
        digitalWrite(LED_PIN, LOW);
        bot.sendMessage(allowedChat, "LED is off.", "");
      } else if (lower == "status") {
        bot.sendMessage(allowedChat, "The LED is " + stateNow() + ".", "");
      } else {
        bot.sendMessage(allowedChat, "I only understand on, off and status.", "");
      }
    }

    delay(1000);
    count = bot.getUpdates(bot.last_message_received + 1);
  }
}
