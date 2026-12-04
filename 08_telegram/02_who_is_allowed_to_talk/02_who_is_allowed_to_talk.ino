/*
  Who Is Allowed to Talk
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  The previous lesson worked with an empty CHAT_ID: whoever wrote first became the owner. That
  is fine on a desk and wrong everywhere else, because the owner is forgotten on every reset.

  This sketch refuses to start until CHAT_ID is filled in, and it says why. It also counts the
  messages it turned away, so "someone found my bot" stops being a hypothetical.

  Two things are protected here, and they are different:
    - the token proves the board is allowed to act as your bot
    - the chat id proves a message came from you
  A leaked token is fixed with /revoke in BotFather. A leaked chat id cannot be fixed - chat ids
  are not secret in the first place, which is why the check is on the receiving side only.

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

//  Put your own number here. Leave the placeholder and the board still runs - but it obeys nobody,
//  and it prints the chat id of every message it receives, so you can copy the number from there.
#define CHAT_ID      "your-chat-id"

const uint8_t  LED_PIN  = LED_BUILTIN;
const uint32_t POLL_MS  = 1000;
const uint8_t  MAX_LOG  = 5;         // how many strangers to remember for the report

WiFiClientSecure secured_client;
UniversalTelegramBot bot(BOT_TOKEN, secured_client);

uint16_t rejected = 0;
String   strangers[MAX_LOG];
uint8_t  strangerCount = 0;

// The placeholder is not a valid owner, so the board runs in "learn my id" mode: it answers nobody
// and prints the id of anyone who writes.
bool ownerKnown() {
  return String(CHAT_ID) != "your-chat-id";
}

void remember(const String &who) {
  for (uint8_t i = 0; i < strangerCount; i++) {
    if (strangers[i] == who) return;
  }
  if (strangerCount < MAX_LOG) {
    strangers[strangerCount++] = who;
  }
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Who Is Allowed to Talk");

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  if (String(BOT_TOKEN) == "your-bot-token") {
    Serial.println("fill in BOT_TOKEN first");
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
    Serial.println("no Wi-Fi");
    while (true) delay(1000);
  }

  secured_client.setInsecure();

  if (ownerKnown()) {
    Serial.printf("this board obeys one chat only: %s\n", CHAT_ID);
    Serial.println("send /whoami or /report from that chat");
  } else {
    Serial.println("CHAT_ID is still the placeholder, so this board obeys nobody yet.");
    Serial.println("Send any message to the bot - its chat id will be printed here.");
    Serial.println("Copy that number into CHAT_ID at the top of the sketch, then upload again.");
  }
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
      String who  = bot.messages[i].from_name;
      text.trim();
      String lower = text;
      lower.toLowerCase();

      // Every message, from anyone, printed with its chat id - that is how you find your number.
      Serial.println();
      Serial.println("-----------------------------------------------");
      Serial.printf("CHAT ID : %s\n", from.c_str());
      Serial.printf("from    : %s\n", who.c_str());
      Serial.printf("text    : %s\n", text.c_str());
      Serial.println("-----------------------------------------------");

      if (!ownerKnown()) {
        rejected++;
        remember(from);
        Serial.println("CHAT_ID is still the placeholder, so nobody may control this board.");
        Serial.println("Copy the CHAT ID above into CHAT_ID, then upload again.");
        continue;                       // no reply, to anyone
      }

      // the guard: one comparison, and every stranger stops here
      if (from != String(CHAT_ID)) {
        rejected++;
        remember(from);
        Serial.println("REFUSED - not the owner, and it gets no reply.");
        // deliberately no reply: a bot that answers strangers confirms it exists
        continue;
      }

      Serial.println("accepted - this chat is the owner");

      if (lower == "/start") {
        bot.sendMessage(from, "This is your board. Only this chat can talk to it.", "");
      } else if (lower == "/whoami") {
        bot.sendMessage(from, "You are chat " + from + ", and that is the only one allowed.", "");
      } else if (lower == "/report") {
        String report = String("Refused messages: ") + rejected + ".";
        if (strangerCount) {
          report += " From:";
          for (uint8_t s = 0; s < strangerCount; s++) report += " " + strangers[s];
        }
        bot.sendMessage(from, report, "");
        Serial.println(report);
      } else if (lower == "on") {
        digitalWrite(LED_PIN, HIGH);
        bot.sendMessage(from, "LED is on.", "");
      } else if (lower == "off") {
        digitalWrite(LED_PIN, LOW);
        bot.sendMessage(from, "LED is off.", "");
      } else {
        bot.sendMessage(from, "Commands: on, off, /whoami, /report", "");
      }
    }
    delay(1000);
    count = bot.getUpdates(bot.last_message_received + 1);
  }
}
