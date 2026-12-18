/*
  Send Camera Photos to Telegram
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Send /photo and the picture arrives in the chat a second or two later. No base64, no AI, no
  question - just the camera, the card and an HTTP request.

  Three things make this work:

    - the picture is written to the card as a real JPEG, because one of the two camera modules on
      this board does not produce JPEG at all (the extension library handles that for you)
    - the JPEG that comes out is only a few kB, so the upload request is built in memory and posted
      with HTTPClient, which can read Telegram's reply
    - the free heap is checked before the picture is taken, because failing during an upload is
      much harder to understand than failing before it

  Commands:
    /photo   take a picture and send it
    /status  uptime, photos sent, free memory
    /start   what the bot can do

  Libraries : UniversalTelegramBot (Brian Lough), SunFounder Nano ESP32 Extension
*/
#include <WiFi.h>
#include <WiFiClientSecure.h>
// Uncomment the next line to see what the library does during the upload - it is chatty, and it is
// the only way to watch a multipart request being written. Comment it out again when it works.
#define TELEGRAM_DEBUG

#include <UniversalTelegramBot.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

// ---------------------------------------------------------------- YOUR SETTINGS
#define WIFI_SSID "your-network"
#define WIFI_PASS "your-password"
#define BOT_TOKEN    "your-bot-token"
#define CHAT_ID      "your-chat-id"        // required - see lesson 02

#include <SunFounder_NanoESP32_Extension.h>

SNE_Ext ext;

const uint32_t POLL_MS      = 1000;
const uint32_t MIN_FREE_HEAP = 90000;     // an upload needs room for TLS as well as the bytes

WiFiClientSecure secured_client;
UniversalTelegramBot bot(BOT_TOKEN, secured_client);

uint16_t photoNumber = 1;
uint32_t photosSent  = 0;

// ---------------------------------------------------------------- uploading the picture
// The library's own photo upload writes its own HTTP/1.1 request, and it reads the reply in a way
// that comes back empty on this core - the same problem the AI chapter hit with chunked replies.
// So the picture is uploaded with HTTPClient instead: the JPEG is small (a few kB), the whole
// multipart body fits in memory, and useHTTP10() gives a plain reply that can be read.
void sendPhoto(const String &chat, const String &name) {
  uint32_t heap = ESP.getFreeHeap();
  Serial.printf("free heap: %u bytes\n", heap);
  if (heap < MIN_FREE_HEAP) {
    bot.sendMessage(chat, "Not enough free memory for a photo right now. Press RESET once.", "");
    return;
  }

  char path[32];
  snprintf(path, sizeof(path), "/sdcard/TG_%04u.JPG", photoNumber);

  size_t jpgLen = 0;
  uint8_t *jpg = ext.camera.captureJpeg(&jpgLen, 85);   // whatever sensor is fitted, JPEG
  if (!jpg) {
    bot.sendMessage(chat, "The camera did not answer. Is the expansion board switched on?", "");
    return;
  }
  Serial.printf("jpeg: %u bytes\n", (unsigned)jpgLen);

  bool saved = false;
  FILE *file = ext.sd.open(path, "wb");
  if (file) {
    saved = (fwrite(jpg, 1, jpgLen, file) == jpgLen);
    ext.sd.close(file);
  }
  free(jpg);

  if (!saved) {
    Serial.println("could not write the picture");
    bot.sendMessage(chat, "Could not save the picture - is the card in?", "");
    return;
  }
  photoNumber++;

  // read the file back into memory: a few kB, and it has to be contiguous for the POST
  FILE *fp = fopen(path, "rb");
  if (fp == nullptr) {
    bot.sendMessage(chat, "Could not open the picture.", "");
    return;
  }
  fseek(fp, 0, SEEK_END);
  long fileSize = ftell(fp);
  fseek(fp, 0, SEEK_SET);

  const String boundary = "----nanoesp32";
  String head = "--" + boundary + "\r\n"
                "Content-Disposition: form-data; name=\"chat_id\"\r\n\r\n" + chat + "\r\n" +
                "--" + boundary + "\r\n"
                "Content-Disposition: form-data; name=\"photo\"; filename=\"photo.jpg\"\r\n"
                "Content-Type: image/jpeg\r\n\r\n";
  String tail = "\r\n--" + boundary + "--\r\n";
  size_t total = head.length() + (size_t)fileSize + tail.length();

  uint8_t *body = (uint8_t *)malloc(total);
  if (body == nullptr) {
    fclose(fp);
    Serial.println("not enough memory to build the request");
    bot.sendMessage(chat, "Not enough free memory for a photo right now.", "");
    return;
  }

  memcpy(body, head.c_str(), head.length());
  size_t got = fread(body + head.length(), 1, fileSize, fp);
  fclose(fp);

  if (got != (size_t)fileSize) {                  // a short read would upload a broken file
    free(body);
    Serial.printf("short read: %u of %ld bytes\n", (unsigned)got, fileSize);
    bot.sendMessage(chat, "Could not read the picture completely. Try /photo again.", "");
    return;
  }
  memcpy(body + head.length() + got, tail.c_str(), tail.length());

  Serial.println();
  Serial.println("--- sending to Telegram ------------------------------");
  Serial.printf("file : %s (%ld bytes)\n", path, fileSize);
  Serial.printf("body : %u bytes, boundary %s\n", (unsigned)total, boundary.c_str());

  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  http.setTimeout(20000);
  http.setReuse(false);
  http.useHTTP10(true);                      // a plain reply, not chunked

  String url = String("https://api.telegram.org/bot") + BOT_TOKEN + "/sendPhoto";
  if (!http.begin(client, url)) {
    free(body);
    bot.sendMessage(chat, "Could not open a connection to Telegram.", "");
    return;
  }
  http.addHeader("Content-Type", "multipart/form-data; boundary=" + boundary);

  int status = http.POST(body, total);
  String result = http.getString();
  http.end();
  free(body);

  Serial.printf("http %d, telegram said: ", status);
  Serial.println(result.length() ? result : "(nothing)");

  // parse the reply instead of searching for a substring: it gives both the verdict and the reason
  bool ok = false;
  String description;
  if (result.length() > 0) {
    JsonDocument doc;
    if (!deserializeJson(doc, result)) {
      ok = doc["ok"] | false;
      description = String((const char *)(doc["description"] | ""));
    }
  }

  if (status == 200 && ok) {
    photosSent++;
    Serial.printf("sent to %s (%s), %u photos so far\n", name.c_str(), chat.c_str(), photosSent);
  } else if (result.length() == 0) {
    Serial.printf("no reply from the server (http %d) - the result is unconfirmed\n", status);
    bot.sendMessage(chat, "No reply from Telegram, so the upload is unconfirmed. Try /photo again.", "");
  } else if (description.length() > 0) {
    Serial.println("telegram refused the picture: " + description);
    bot.sendMessage(chat, "Telegram refused the picture: " + description, "");
  } else {
    Serial.println("the reply was not understood");
    bot.sendMessage(chat, "The upload failed (HTTP " + String(status) + "). Try /photo again.", "");
  }
}

void handle(const String &chat, const String &text, const String &name) {
  String command = text;
  command.trim();
  command.toLowerCase();

  if (chat != String(CHAT_ID)) {
    // deliberately silent: a bot that answers strangers confirms that it exists
    Serial.printf("REFUSED %s\n", chat.c_str());
    return;
  }

  Serial.printf("%s sent %s\n", name.c_str(), command.c_str());

  if (command == "/photo") {
    sendPhoto(chat, name);

  } else if (command == "/status") {
    bot.sendMessage(chat,
                    "uptime " + String(millis() / 1000) + " s\n"
                    "photos sent: " + String(photosSent) + "\n"
                    "free heap: " + String(ESP.getFreeHeap()) + " bytes\n"
                    "wi-fi " + WiFi.SSID() + " (" + String(WiFi.RSSI()) + " dBm)", "");

  } else if (command == "/start" || command == "/help") {
    bot.sendMessage(chat, "Send /photo and I take a picture for you.", "");

  } else {
    bot.sendMessage(chat, "I know /photo and /status.", "");
  }
}

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Send Camera Photos to Telegram");

  if (String(CHAT_ID) == "your-chat-id") {
    Serial.println("fill in CHAT_ID first - see lesson 02");
    while (true) delay(1000);
  }
  if (String(BOT_TOKEN) == "your-bot-token") {
    Serial.println("fill in BOT_TOKEN first - see lesson 01");
    while (true) delay(1000);
  }

  if (!ext.sd.begin()) { while (true) delay(1000); }
  if (!ext.camera.begin()) {
    Serial.println("camera did not start - is the expansion board switched on?");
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

  Serial.println("write /photo to your bot");
  bot.sendMessage(CHAT_ID, "Board online. Send /photo.", "");
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("wi-fi lost - reconnecting");
    WiFi.reconnect();
    delay(1000);
    return;
  }

  static uint32_t lastPoll = 0;
  if (millis() - lastPoll < POLL_MS) { delay(50); return; }
  lastPoll = millis();

  int arrived = bot.getUpdates(bot.last_message_received + 1);
  while (arrived > 0) {
    for (int i = 0; i < arrived; i++) {
      handle(bot.messages[i].chat_id, bot.messages[i].text, bot.messages[i].from_name);
    }
    delay(500);
    arrived = bot.getUpdates(bot.last_message_received + 1);
  }
}
