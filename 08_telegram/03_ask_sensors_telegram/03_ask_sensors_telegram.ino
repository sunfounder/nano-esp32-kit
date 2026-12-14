/*
  Ask the Sensors on Telegram
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  The board becomes a reporter. Ask it "status" and it measures the room and answers in words;
  leave it alone and it sends a short report every five minutes, so you can read the room from
  anywhere without opening a web page.

  Two things this lesson is really about:
    - a reading becomes a message, and a message has a length: keep it short enough to read on
      a phone screen
    - a periodic sender needs a clock that survives the wait for Wi-Fi, so the first report does
      not arrive in the same second as the connection

  Wiring: light sensor short leg to 3V3, long leg to A2, and 5.1 kohm from that leg to GND.

  Libraries : UniversalTelegramBot (Brian Lough), ArduinoJson
*/
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>

// ---------------------------------------------------------------- YOUR SETTINGS
#define WIFI_SSID    "your-network"
#define WIFI_PASS    "your-password"
#define BOT_TOKEN    "your-bot-token"
#define CHAT_ID      "your-chat-id"        // required - see the previous lesson

const uint8_t  LIGHT_PIN   = A2;           // A0/A1 belong to the panel
const uint32_t POLL_MS     = 1000;         // how often new messages are checked
const uint32_t REPORT_MS   = 5UL * 60UL * 1000UL;   // one automatic report every 5 minutes

WiFiClientSecure secured_client;
UniversalTelegramBot bot(BOT_TOKEN, secured_client);

String lightSentence() {
  int raw = analogRead(LIGHT_PIN);
  int percent = map(raw, 0, 4095, 0, 100);

  // A message is read on a phone, so it says what the number means and stops there.
  String verdict;
  if (percent > 75)      verdict = "bright";
  else if (percent > 45) verdict = "comfortable";
  else if (percent > 20) verdict = "dim";
  else                   verdict = "dark";

  return String("Light: ") + percent + "% (" + verdict + "), raw " + raw + ".";
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Ask the Sensors on Telegram");

  pinMode(LIGHT_PIN, INPUT);

  if (String(CHAT_ID) == "your-chat-id") {
    Serial.println("fill in CHAT_ID first - lesson 02 explains how to find it");
    while (true) delay(1000);
  }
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
    Serial.println("no Wi-Fi - 2.4 GHz only");
    while (true) delay(1000);
  }
  secured_client.setInsecure();

  Serial.printf("reporting to %s every %lu minutes\n", CHAT_ID, REPORT_MS / 60000UL);
  bot.sendMessage(CHAT_ID, "Board online. " + lightSentence() +
                           " Send status for a fresh reading.", "");
}

void loop() {
  static uint32_t lastPoll = 0;
  static uint32_t lastReport = 0;

  // ---- 1. answer whoever asks
  if (millis() - lastPoll >= POLL_MS) {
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

        if (from != String(CHAT_ID)) {
          Serial.printf("REFUSED %s (%s)\n", who.c_str(), from.c_str());
          continue;                     // silence towards strangers
        }

        Serial.printf("from %s: %s\n", who.c_str(), text.c_str());

        if (lower == "status" || lower == "/status") {
          bot.sendMessage(from, lightSentence(), "");
        } else if (lower == "/start") {
          bot.sendMessage(from, "Send status and I will measure the room. I also send a report "
                                "every five minutes.", "");
        } else {
          bot.sendMessage(from, "I only report here - send status.", "");
        }
      }
      delay(500);
      count = bot.getUpdates(bot.last_message_received + 1);
    }
  }

  // ---- 2. report on its own, on a clock that started after Wi-Fi was up
  static bool clockStarted = false;
  if (!clockStarted) { lastReport = millis(); clockStarted = true; }

  if (millis() - lastReport >= REPORT_MS) {
    lastReport = millis();
    String report = lightSentence();
    Serial.printf("automatic report: %s\n", report.c_str());
    bot.sendMessage(CHAT_ID, "Scheduled report. " + report, "");
  }
}
