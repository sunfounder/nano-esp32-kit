/*
  A Command Router
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  One bot, several devices. Instead of a growing if-chain, the sketch keeps a small table:
  each entry has a name, a pin and a state. A message like "/relay on" is split into a device
  and an action, and the table decides what that means.

  This is the difference between a demo and something you extend. Adding a fourth device is one
  line in the table - no new branch, no new message handling.

  Wiring for this lesson:
    - on-board LED            : nothing to wire (LED_BUILTIN)
    - an LED on D2            : 220 ohm to the LED, LED to GND
    - a relay or a fan on D3  : signal to D3, module powered as its own data sheet says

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
#define CHAT_ID      "your-chat-id"

// ---------------------------------------------------------------- the devices
// name, pin, state. Adding a device is adding a line here - nothing else changes.
struct Device {
  const char *name;
  uint8_t     pin;
  bool        on;
};

Device deviceTable[] = {
  { "led",   LED_BUILTIN, false },
  { "lamp",  D2,          false },
  { "fan",   D3,          false },
};
const uint8_t DEVICE_COUNT = sizeof(deviceTable) / sizeof(deviceTable[0]);

const uint32_t POLL_MS = 1000;

WiFiClientSecure secured_client;
UniversalTelegramBot bot(BOT_TOKEN, secured_client);

// ---------------------------------------------------------------- the router
int findDevice(const String &name) {
  for (uint8_t i = 0; i < DEVICE_COUNT; i++) {
    if (name == deviceTable[i].name) return i;
  }
  return -1;
}

void applyState(int index) {
  digitalWrite(deviceTable[index].pin, deviceTable[index].on ? HIGH : LOW);
}

String deviceList() {
  String out = "Devices:";
  for (uint8_t i = 0; i < DEVICE_COUNT; i++) {
    out += String("\n  ") + deviceTable[i].name + " - " + (deviceTable[i].on ? "on" : "off");
  }
  out += "\nSend: /<device> on, /<device> off, or /<device> toggle";
  return out;
}

// "/relay on" -> device "relay", action "on"
bool handleCommand(const String &text, String *reply) {
  String body = text;
  if (body.startsWith("/")) body = body.substring(1);

  int space = body.indexOf(' ');
  if (space < 0) {
    *reply = "Say which device and what to do: /led on";
    return false;
  }

  String name   = body.substring(0, space);
  String action = body.substring(space + 1);
  name.trim();
  action.trim();
  action.toLowerCase();

  int index = findDevice(name);
  if (index < 0) {
    *reply = "No device called \"" + name + "\".\n" + deviceList();
    return false;
  }

  if (action == "on")          deviceTable[index].on = true;
  else if (action == "off")    deviceTable[index].on = false;
  else if (action == "toggle") deviceTable[index].on = !deviceTable[index].on;
  else {
    *reply = "I know on, off and toggle.";
    return false;
  }

  applyState(index);
  *reply = String(deviceTable[index].name) + " is " + (deviceTable[index].on ? "on." : "off.");
  return true;
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("A Command Router");

  for (uint8_t i = 0; i < DEVICE_COUNT; i++) {
    pinMode(deviceTable[i].pin, OUTPUT);
    applyState(i);
  }

  if (String(CHAT_ID) == "your-chat-id") {
    Serial.println("fill in CHAT_ID first - lesson 02 explains how");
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

  Serial.printf("%u devices ready\n", DEVICE_COUNT);
  bot.sendMessage(CHAT_ID, "Board online.\n" + deviceList(), "");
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

      String reply;
      if (lower == "/start" || lower == "/devices") {
        reply = deviceList();
      } else if (lower == "/all off") {
        for (uint8_t d = 0; d < DEVICE_COUNT; d++) { deviceTable[d].on = false; applyState(d); }
        reply = "Everything is off.";
      } else {
        handleCommand(text, &reply);
      }
      bot.sendMessage(from, reply, "");
    }
    delay(500);
    count = bot.getUpdates(bot.last_message_received + 1);
  }
}
