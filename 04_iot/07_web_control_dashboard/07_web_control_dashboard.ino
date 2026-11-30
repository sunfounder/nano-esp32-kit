/*
  Control an LED from Your Phone
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - LED (red) x1
    - 220 ohm resistor x1
    - Breadboard and jumper wires

  Wiring (use the 3V3 and GND pins of the expansion board header)
    D2 -> 220 ohm resistor -> LED anode (cathode -> GND)

  Put the name and the password of your network into the two constants below,
  upload the sketch and open the address the Serial Monitor prints - on the
  phone, in the same network. The page is built for a small screen: one big
  button that switches the LED on and one that switches it off, plus a button
  that simply flips the current state.

  The page asks /status once a second, so it also follows a change that came
  from somewhere else (the other browser tab, for example).

  Addresses the server answers:
    /         the page for the phone
    /on       LED on
    /off      LED off
    /toggle   flip the LED
    /status   JSON, used by the page itself

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

#include <WiFi.h>
#include <WebServer.h>

const char *WIFI_SSID     = "your-network";
const char *WIFI_PASSWORD = "your-password";

const uint8_t LED_PIN = D2;

WebServer server(80);
bool ledOn = false;

void applyLed() {
  digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
}

void handleRoot() {
  String page;
  page += F("<!DOCTYPE html><html><head><meta charset=\"utf-8\">");
  page += F("<meta name=\"viewport\" content=\"width=device-width,initial-scale=1\">");
  page += F("<title>LED</title></head><body style=\"font-family:sans-serif;text-align:center\">");
  page += F("<h1>Nano ESP32 LED</h1><p style=\"font-size:1.4em\">the LED is <b id=\"state\">...</b></p>");
  page += F("<p><a href=\"/on\"><button style=\"font-size:1.6em;padding:0.6em 1.2em\">ON</button></a>");
  page += F("&nbsp;&nbsp;<a href=\"/off\"><button style=\"font-size:1.6em;padding:0.6em 1.2em\">OFF</button></a></p>");
  page += F("<p><a href=\"/toggle\">flip the current state</a></p>");
  page += F("<script>function poll(){fetch('/status').then(r=>r.json()).then(d=>{");
  page += F("document.getElementById('state').textContent=d.led;});}");
  page += F("poll();setInterval(poll,1000);</script></body></html>");
  server.send(200, "text/html", page);
}

void handleStatus() {
  String json = "{\"led\":\"";
  json += ledOn ? "on" : "off";
  json += "\",\"uptime_s\":";
  json += String(millis() / 1000);
  json += "}";
  server.send(200, "application/json", json);
}

void handleOn()     { ledOn = true;  applyLed(); server.sendHeader("Location", "/", true); server.send(303, "text/plain", ""); }
void handleOff()    { ledOn = false; applyLed(); server.sendHeader("Location", "/", true); server.send(303, "text/plain", ""); }
void handleToggle() { ledOn = !ledOn; applyLed(); server.sendHeader("Location", "/", true); server.send(303, "text/plain", ""); }

void handleNotFound() {
  server.send(404, "text/plain", "not found\n");
}

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate: setup() prints at once
  pinMode(LED_PIN, OUTPUT);
  applyLed();

  Serial.println("Control an LED from Your Phone");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("connecting to Wi-Fi");
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 20000) {
    delay(250);
    Serial.print('.');
  }
  Serial.println();

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("no Wi-Fi - check the name, the password and the 2.4 GHz band");
    return;
  }
  Serial.print("open http://");
  Serial.print(WiFi.localIP());
  Serial.println(" on your phone");

  server.on("/", handleRoot);
  server.on("/status", handleStatus);
  server.on("/on", handleOn);
  server.on("/off", handleOff);
  server.on("/toggle", handleToggle);
  server.onNotFound(handleNotFound);
  server.begin();
  Serial.println("web server started on port 80");
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    server.handleClient();
  }
}
