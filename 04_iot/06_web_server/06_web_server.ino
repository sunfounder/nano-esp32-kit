/*
  Build a Web Server
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - LED (red) x1
    - 220 ohm resistor x1
    - Breadboard and jumper wires

  Wiring (use the 3V3 and GND pins of the expansion board header)
    D2 -> 220 ohm resistor -> LED anode (cathode -> GND)

  Before you upload, put the name and the password of your network into the two
  constants below. After the upload the Serial Monitor prints the address the
  board got from your router; type exactly that address (for example
  http://192.168.1.42) into a browser on a phone or a computer that is on the
  same network.

  The web server answers four addresses:
    /            a small page with the state of the LED and two links
    /led/on      switches the LED on and returns to the page
    /led/off     switches the LED off and returns to the page
    /status      plain text, the same information without any HTML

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

void handleRoot() {
  String page;
  page += F("<!DOCTYPE html><html><head><meta charset=\"utf-8\">");
  page += F("<title>Nano ESP32</title></head><body style=\"font-family:sans-serif\">");
  page += F("<h1>Nano ESP32 web server</h1>");
  page += F("<p>The board has been running for ");
  page += String(millis() / 1000);
  page += F(" seconds.</p><p>The LED is <b>");
  page += ledOn ? "on" : "off";
  page += F("</b>.</p><p><a href=\"/led/on\">switch it on</a> &middot; "
            "<a href=\"/led/off\">switch it off</a> &middot; "
            "<a href=\"/status\">plain status</a></p></body></html>");
  server.send(200, "text/html", page);
}

void handleLedOn() {
  ledOn = true;
  digitalWrite(LED_PIN, HIGH);
  server.sendHeader("Location", "/", true);      // back to the page
  server.send(303, "text/plain", "");
}

void handleLedOff() {
  ledOn = false;
  digitalWrite(LED_PIN, LOW);
  server.sendHeader("Location", "/", true);
  server.send(303, "text/plain", "");
}

void handleStatus() {
  String text;
  text += "uptime_s=";
  text += String(millis() / 1000);
  text += " led=";
  text += ledOn ? "on" : "off";
  text += " ip=";
  text += WiFi.localIP().toString();
  text += "\n";
  server.send(200, "text/plain", text);
}

void handleNotFound() {
  server.send(404, "text/plain", "not found\n");
}

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate: setup() prints at once
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.println("Build a Web Server");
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
  Serial.print("connected. Open http://");
  Serial.print(WiFi.localIP());
  Serial.println(" in a browser on the same network");

  server.on("/", handleRoot);
  server.on("/led/on", handleLedOn);
  server.on("/led/off", handleLedOff);
  server.on("/status", handleStatus);
  server.onNotFound(handleNotFound);
  server.begin();
  Serial.println("web server started on port 80");
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    server.handleClient();
  }
}
