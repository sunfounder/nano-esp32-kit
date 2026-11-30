/*
  Temperature & Humidity Monitor
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Components

    - Arduino Nano ESP32 + expansion board
    - DHT11 temperature and humidity sensor x1 (the 4-pin device, not a module)
    - 10 kohm resistor x1 (the pull-up; the bare device does not contain one)
    - Breadboard and jumper wires

  Wiring (3V3 and GND come from the expansion board header)
    The DHT11 used in this kit is the bare 4-pin package, not a breakout module.
    Hold it with the grille facing you and the pins pointing down: pin 1 is on the
    left.

        1  VDD  -> 3V3
        2  DATA -> D2
        3  NC   -> leave it unconnected
        4  GND  -> GND

    and a 10 kohm resistor from DATA (pin 2) to 3V3. Without that resistor the
    sensor answers nothing at all, which is the most common reason this lesson
    prints "no reading". A breakout module would have the resistor built in; the
    bare device does not.

  Library
    DHT sensor library (Adafruit) + Adafruit Unified Sensor (a dependency)
      Tools -> Manage Libraries -> search "DHT sensor library"

  What is new in this lesson
    - a digital sensor: one wire carries a whole packet (humidity, temperature,
      checksum), and the library unpacks it for you. The thermistor of chapter 1
      needed a divider, an ADC reading and a curve; this one needs a protocol.
    - the DHT11 cannot be read faster than about once per second, so the sketch
      deliberately reads every two seconds and does something useful in between.
    - two numbers together describe comfort better than either alone, which is why
      the sketch also computes the heat index.

  Compared with chapter 1's thermistor
    thermistor          cheap, analog, needs the beta curve, needs calibration
    DHT11 (this lesson) cheap, digital, +/- 2 C, also gives humidity, slow

  Serial : 115200 baud
  Board  : Arduino Nano ESP32
*/

#include <DHT.h>

const uint8_t DHT_PIN = D2;
const uint8_t DHT_TYPE = DHT11;

DHT dht(DHT_PIN, DHT_TYPE);

const unsigned long READ_INTERVAL = 2000;   // the DHT11 needs a slow rhythm
unsigned long lastRead = 0;

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate: setup() prints at once
  Serial.println("Temperature & Humidity Monitor");

  dht.begin();
  Serial.println("waiting for the first reading ...");
}

void comfortWord(float celsius, float humidity) {
  // humidity comfort band, adjusted a little by temperature
  if (humidity < 30.0)          Serial.print("dry");
  else if (humidity > 65.0)     Serial.print("humid");
  else                          Serial.print("comfortable");

  if (celsius < 18.0)           Serial.print(", cool");
  else if (celsius > 27.0)      Serial.print(", warm");
  else                          Serial.print(", pleasant");
}

void loop() {
  if (millis() - lastRead < READ_INTERVAL) return;
  lastRead = millis();

  float humidity = dht.readHumidity();
  float celsius = dht.readTemperature();          // the default is Celsius
  float fahrenheit = dht.readTemperature(true);

  if (isnan(humidity) || isnan(celsius)) {
    Serial.println("no reading - check DATA on D2, VCC on 3V3, GND, and the pull-up");
    return;
  }

  float heatIndex = dht.computeHeatIndex(fahrenheit, humidity);   // in Fahrenheit
  float heatIndexC = dht.convertFtoC(heatIndex);

  Serial.printf("%.1f C  %.1f F  %.0f %%RH  feels like %.1f C  ",
                celsius, fahrenheit, humidity, heatIndexC);
  comfortWord(celsius, humidity);
  Serial.println();
}
