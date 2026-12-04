/*
  Internet Weather Station
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board

  What this lesson teaches
    - an HTTP GET is just "address + question", and the answer is usually JSON
    - JSON is a set of named fields, so a weather report is a lookup, not parsing
    - a real API needs a key and has a rate limit: one request per minute is polite

  Before you upload
    1. register at openweathermap.org, subscribe to the FREE "Current Weather Data"
       plan, and copy the key from the API keys page
    2. put your network and the key below
    3. put your city in LOCATION - the same spelling the website uses

  Note on transport: the 2.5/weather endpoint answers over plain HTTP (port 80), so
  no certificate is needed. The API key is therefore sent unencrypted - fine for a
  free weather reading, not fine for anything secret.

  Libraries: ArduinoJson (Library Manager: "ArduinoJson")

  Serial : 115200 baud
*/

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

// --------------------------------------------------------------- your settings
const char *WIFI_SSID = "your-network";
const char *WIFI_PASSWORD = "your-password";
const char *API_KEY = "your-openweathermap-key";
const char *LOCATION = "Shanghai";

const unsigned long UPDATE_INTERVAL = 60000;   // one request per minute
unsigned long lastUpdate = 0;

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

void readWeather() {
  String url = "http://api.openweathermap.org/data/2.5/weather?q=";
  url += LOCATION;
  url += "&APPID=";
  url += API_KEY;

  HTTPClient http;
  http.begin(url);
  int code = http.GET();

  if (code != 200) {
    // 401 means the key is not active yet or wrong; 404 means the city is unknown
    Serial.printf("request failed, HTTP %d\n", code);
    http.end();
    return;
  }

  // the answer is a few hundred bytes of JSON; 4 kB is plenty for this endpoint
  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, http.getString());
  http.end();

  if (error) {
    Serial.printf("the answer was not JSON: %s\n", error.c_str());
    return;
  }

  // every field is a name, and the answer nests them
  const char *sky = doc["weather"][0]["main"];
  float kelvin = doc["main"]["temp"];
  int humidity = doc["main"]["humidity"];
  float pressureHpa = doc["main"]["pressure"];
  float wind = doc["wind"]["speed"];

  Serial.printf("%s: %s, %.1f C, %d %%RH, %.0f hPa, wind %.1f m/s\n",
                LOCATION, sky ? sky : "?", kelvin - 273.15, humidity,
                pressureHpa, wind);
}

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate: setup() prints at once
  Serial.println("Internet Weather Station");

  connectWiFi();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
    return;
  }

  if (lastUpdate != 0 && millis() - lastUpdate < UPDATE_INTERVAL) return;
  lastUpdate = millis();

  readWeather();
}
