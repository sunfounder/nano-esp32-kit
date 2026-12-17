/*
  Internet Weather Station
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board

  What this lesson teaches
    - an HTTP GET is just "address + question", and the answer is usually JSON
    - JSON is a set of named fields, so a weather report is a lookup, not parsing
    - a real API needs a key and has a rate limit: one request per minute is polite
    - the six readings the Serial Monitor prints are drawn on the panel as well

  Before you upload
    1. register at openweathermap.org, subscribe to the FREE "Current Weather Data"
       plan, and copy the key from the API keys page
    2. put your network and the key below
    3. put your city in LOCATION - the same spelling the website uses

  Note on transport: the 2.5/weather endpoint answers over plain HTTP (port 80), so
  no certificate is needed. The API key is therefore sent unencrypted - fine for a
  free weather reading, not fine for anything secret.

  Libraries: ArduinoJson (Library Manager: "ArduinoJson"),
             SunFounder Nano ESP32 Extension (the panel)

  Serial : 115200 baud
*/

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <SunFounder_NanoESP32_Extension.h>

SNE_Ext ext;                       // the expansion board: display, camera, card slot

// --------------------------------------------------------------- your settings
#define WIFI_SSID "your-network"
#define WIFI_PASS "your-password"
#define API_KEY "your-openweathermap-key"
#define LOCATION "Shanghai"

const unsigned long UPDATE_INTERVAL = 60000;   // one request per minute
unsigned long lastUpdate = 0;

// The very top line of the panel carries a message, the way the clock lesson does.
void showMessage(const char *text, uint16_t colour) {
  ext.display.fillRect(0, 0, ext.display.width(), 30, ST77XX_BLACK);
  ext.display.setTextSize(2);
  ext.display.setTextColor(colour, ST77XX_BLACK);
  ext.display.setCursor(10, 10);
  ext.display.print(text);
}

// The whole weather page, drawn fresh after each answer - once a minute, so a brief
// clear is not seen as a flicker.
void showWeather(const char *sky, float celsius, int humidity, float pressureHpa, float wind) {
  char line[32];
  ext.display.fillScreen(ST77XX_BLACK);

  ext.display.setTextSize(2);
  ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
  ext.display.setCursor(10, 10);
  ext.display.print(LOCATION);

  ext.display.setTextColor(ST77XX_YELLOW, ST77XX_BLACK);
  ext.display.setCursor(10, 36);
  ext.display.print(sky ? sky : "?");

  snprintf(line, sizeof(line), "%.1f C", celsius);
  ext.display.setTextSize(6);
  ext.display.setTextColor(ST77XX_CYAN, ST77XX_BLACK);
  ext.display.setCursor(18, 66);
  ext.display.print(line);

  ext.display.setTextSize(2);
  ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
  snprintf(line, sizeof(line), "Humidity %d %%RH", humidity);
  ext.display.setCursor(10, 140);
  ext.display.print(line);

  snprintf(line, sizeof(line), "Pressure %.0f hPa", pressureHpa);
  ext.display.setCursor(10, 164);
  ext.display.print(line);

  snprintf(line, sizeof(line), "Wind %.1f m/s", wind);
  ext.display.setCursor(10, 188);
  ext.display.print(line);
}

void connectWiFi() {
  showMessage("connecting to Wi-Fi", ST77XX_WHITE);
  Serial.printf("connecting to %s ", WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  unsigned long started = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - started < 15000) {
    Serial.print(".");
    delay(300);
  }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("connected, IP %s\n", WiFi.localIP().toString().c_str());
    showMessage("connected", ST77XX_GREEN);
  } else {
    Serial.println("no connection - check the ssid and password");
    showMessage("no Wi-Fi", ST77XX_RED);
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
    char line[32];
    snprintf(line, sizeof(line), "HTTP %d - no weather", code);
    showMessage(line, ST77XX_RED);
    http.end();
    return;
  }

  // the answer is a few hundred bytes of JSON; 4 kB is plenty for this endpoint
  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, http.getString());
  http.end();

  if (error) {
    Serial.printf("the answer was not JSON: %s\n", error.c_str());
    showMessage("the answer was not JSON", ST77XX_RED);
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

  showWeather(sky, kelvin - 273.15, humidity, pressureHpa, wind);
}

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate: setup() prints at once
  Serial.println("Internet Weather Station");
  ext.display.begin(1);  // landscape, 320 x 240; the library sets bus, speed, colours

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
