/*
  MQTT Sensor
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - Phototransistor x1, 5.1 kohm resistor x1

  Wiring
    3V3 -> phototransistor, short leg  (the collector)
    long leg -> A2 and to the 5.1 kohm resistor -> GND

  What this lesson teaches
    - a broker is a post office, a topic is the address on the envelope
    - the board publishes and never learns who reads the reading
    - a public broker is a public room: change MQTT_PREFIX to your own name

  Library : PubSubClient (Nick O'Leary), from the Library Manager
  Serial  : 115200 baud
*/

#include <WiFi.h>
#include <PubSubClient.h>

const char *WIFI_SSID     = "your-network";
const char *WIFI_PASSWORD = "your-password";

const char *BROKER = "test.mosquitto.org";   // a public test broker
const uint16_t PORT = 1883;                 // 1883 plain, 8883 encrypted
const char *PREFIX = "sunfounder/nanoesp32/change-me";

const uint8_t LIGHT_PIN = A2;
const unsigned long PUBLISH_PERIOD = 5000;

WiFiClient net;
PubSubClient mqtt(net);

String topic;
unsigned long lastPublish = 0;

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
  String id = "nanoesp32-" + String((uint32_t)ESP.getEfuseMac(), HEX);
  Serial.printf("broker %s ... ", BROKER);
  if (mqtt.connect(id.c_str())) {
    Serial.println("connected");
  } else {
    Serial.printf("failed, state %d\n", mqtt.state());
  }
}

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate: setup() prints at once
  Serial.println("MQTT Sensor");

  topic = String(PREFIX) + "/light";

  connectWiFi();
  mqtt.setServer(BROKER, PORT);
  connectMqtt();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }
  if (!mqtt.connected()) {
    connectMqtt();
  }

  mqtt.loop();                 // keeps the link alive, has to run often

  if (millis() - lastPublish >= PUBLISH_PERIOD) {
    lastPublish = millis();

    String reading = "light=";
    reading += analogRead(LIGHT_PIN);

    mqtt.publish(topic.c_str(), reading.c_str());
    Serial.printf("%s <- %s\n", topic.c_str(), reading.c_str());
  }

  delay(50);
}
