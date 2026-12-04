/*
  Connect to Wi-Fi
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    (nothing else - the Wi-Fi radio sits inside the module)

  Wiring
    none

  Before you upload, put the name and the password of your own network into the
  two constants below. The Nano ESP32 is a 2.4 GHz device: if your router offers
  a 5 GHz network with the same name, switch that band off or use a 2.4 GHz one.

  The sketch connects, prints its IP address and the signal strength, keeps an
  eye on the connection and connects again if the link is lost.

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

#include <WiFi.h>

const char *WIFI_SSID     = "your-network";
const char *WIFI_PASSWORD = "your-password";

const unsigned long CHECK_INTERVAL = 10000;   // how often the link is checked
unsigned long lastCheck = 0;

void connectToWifi() {
  Serial.print("connecting to \"");
  Serial.print(WIFI_SSID);
  Serial.println("\" ...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  // give the router up to 15 seconds to answer
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) {
    delay(250);
    Serial.print('.');
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("connected. IP address: ");
    Serial.println(WiFi.localIP());
    Serial.print("signal strength: ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");
    Serial.print("open this address in a browser on the same network: http://");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("no connection - check the name, the password");
    Serial.println("and that the network runs on 2.4 GHz");
  }
}

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate: setup() prints at once
  Serial.println("Connect to Wi-Fi");
  connectToWifi();
}

void loop() {
  if (millis() - lastCheck < CHECK_INTERVAL) {
    return;
  }
  lastCheck = millis();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("still connected, IP ");
    Serial.print(WiFi.localIP());
    Serial.print(", ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");
  } else {
    Serial.println("connection lost - reconnecting");
    connectToWifi();
  }
}
