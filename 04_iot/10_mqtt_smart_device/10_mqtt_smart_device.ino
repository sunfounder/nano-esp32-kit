/*
  MQTT Smart Device
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - LED (red) x1, 220 ohm resistor x1
      (a relay module can take the place of the LED - the sketch stays the same)

  Wiring
    D2 -> 220 ohm resistor -> LED anode (cathode -> GND)

  What this lesson teaches
    - subscribing binds a topic to a function, and mqtt.loop() is what delivers it
    - a payload is bytes with a length, not a text string
    - two topics: <prefix>/cmd for commands in, <prefix>/state for the state out
    - a retained state and a "last will" make the device understandable to a
      subscriber that connects late

  Library : PubSubClient (Nick O'Leary), from the Library Manager
  Serial  : 115200 baud
*/

#include <WiFi.h>
#include <PubSubClient.h>

const char *WIFI_SSID     = "your-network";
const char *WIFI_PASSWORD = "your-password";

const char *BROKER = "test.mosquitto.org";
const uint16_t PORT = 1883;
const char *PREFIX = "sunfounder/nanoesp32/change-me";

const uint8_t DEVICE_PIN = D2;

WiFiClient net;
PubSubClient mqtt(net);

String topicCmd;
String topicState;
String clientId;
bool deviceOn = false;

void applyDevice() {
  digitalWrite(DEVICE_PIN, deviceOn ? HIGH : LOW);
}

// retained: a subscriber that arrives later still learns the current state
void publishState() {
  mqtt.publish(topicState.c_str(), deviceOn ? "on" : "off", true);
}

// bytes with a length, no terminator - copy, then terminate
void onMqttMessage(char *topic, byte *payload, unsigned int length) {
  char text[16];
  if (length >= sizeof(text)) {
    length = sizeof(text) - 1;
  }
  memcpy(text, payload, length);
  text[length] = '\0';

  if (String(topic) != topicCmd) {
    return;
  }

  if (!strcmp(text, "on")) {
    deviceOn = true;
  } else if (!strcmp(text, "off")) {
    deviceOn = false;
  } else if (!strcmp(text, "toggle")) {
    deviceOn = !deviceOn;
  } else {
    Serial.printf("unknown command: %s\n", text);
    return;
  }

  applyDevice();
  publishState();
  Serial.printf("command %s -> %s\n", text, deviceOn ? "on" : "off");
}

void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("connecting to Wi-Fi");
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 20000) {
    delay(250);
    Serial.print('.');
  }
  Serial.println();
  Serial.println(WiFi.status() == WL_CONNECTED
                   ? "Wi-Fi ok"
                   : "no Wi-Fi - check the name, the password, the 2.4 GHz band");
}

void connectMqtt() {
  // the last will: if the board disappears, the broker publishes "offline"
  if (mqtt.connect(clientId.c_str(), nullptr, nullptr,
                   topicState.c_str(), 1, true, "offline")) {
    Serial.println("MQTT connected");
    mqtt.subscribe(topicCmd.c_str());
    publishState();          // tell late subscribers where we are
  } else {
    Serial.printf("MQTT failed, state %d\n", mqtt.state());
  }
}

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate: setup() prints at once
  Serial.println("MQTT Smart Device");

  pinMode(DEVICE_PIN, OUTPUT);
  applyDevice();

  topicCmd   = String(PREFIX) + "/cmd";
  topicState = String(PREFIX) + "/state";
  clientId   = "nanoesp32-" + String((uint32_t)ESP.getEfuseMac(), HEX);

  connectWiFi();
  mqtt.setServer(BROKER, PORT);
  mqtt.setCallback(onMqttMessage);
  connectMqtt();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }
  if (!mqtt.connected()) {
    connectMqtt();           // subscribe happens inside, on every reconnect
  }

  mqtt.loop();               // without this no message is ever delivered

  delay(20);
}
