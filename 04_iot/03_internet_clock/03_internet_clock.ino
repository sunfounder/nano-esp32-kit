/*
  Internet Clock
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board

  What this lesson teaches
    - the board has no clock of its own that survives a power cut; the network does
    - NTP asks "what time is it" once, then the board keeps counting on its own
    - time zones are a number, not a guess: GMT offset in seconds, plus daylight
      saving if your region uses it

  Before you upload
    Replace the two placeholders below with your own network. Nothing else needs
    changing, and no account or key is involved in this lesson.

  Serial : 115200 baud
*/

#include <WiFi.h>
#include <time.h>

const char *WIFI_SSID = "your-network";
const char *WIFI_PASSWORD = "your-password";

// GMT offset in seconds: 8 * 3600 for UTC+8, -5 * 3600 for UTC-5, and so on.
// The second number is the daylight saving offset; 0 if your region has none.
const long GMT_OFFSET = 8 * 3600;
const int  DST_OFFSET = 0;

const char *NTP_SERVER = "pool.ntp.org";

unsigned long lastPrint = 0;

void connectWiFi() {
  Serial.printf("connecting to %s ", WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long started = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - started < 15000) {
    Serial.print(".");
    delay(300);
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("connected, IP %s\n", WiFi.localIP().toString().c_str());
  } else {
    Serial.println("no connection - check the ssid and password");
  }
}

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate: setup() prints at once
  Serial.println("Internet Clock");

  connectWiFi();

  // one request to the time server; after this the board counts on its own
  configTime(GMT_OFFSET, DST_OFFSET, NTP_SERVER);
  Serial.println("waiting for the time server ...");
}

void loop() {
  // a dropped link is normal, and reconnecting is cheap
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
    configTime(GMT_OFFSET, DST_OFFSET, NTP_SERVER);
    return;
  }

  time_t now = time(nullptr);

  // before the first answer the clock reads 1970 - that is the "not yet" signal
  if (now < 1700000000) {
    Serial.println("the time has not arrived yet");
    delay(1000);
    return;
  }

  if (millis() - lastPrint < 1000) return;
  lastPrint = millis();

  struct tm local;
  localtime_r(&now, &local);

  Serial.printf("%04d-%02d-%02d %02d:%02d:%02d\n",
                local.tm_year + 1900, local.tm_mon + 1, local.tm_mday,
                local.tm_hour, local.tm_min, local.tm_sec);
}
