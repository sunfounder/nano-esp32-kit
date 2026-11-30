/*
  Automatic Night Light
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - Photoresistor (light sensor) x1
    - 10 kohm resistor x1
    - LED (red) x1
    - 220 ohm resistor x1
    - Breadboard and jumper wires

  Wiring (use the 3V3 and GND pins of the expansion board header)
    3V3 -> photoresistor -> A0        (the divider node)
    A0  -> 10 kohm resistor -> GND
    D2  -> 220 ohm resistor -> LED anode (cathode -> GND)

  A photoresistor conducts better in bright light, so the voltage on A0 goes up
  when the room gets brighter and down when it gets dark. The sketch lights the
  LED as soon as the reading falls below DARK_LEVEL and switches it off again
  a little above that value - the small gap (hysteresis) stops the LED from
  flickering when the light sits right at the threshold.

  Run the sketch once with normal room light and once with your hand over the
  sensor, read the "light =" values on the Serial Monitor and set DARK_LEVEL
  between them. 0 is dark, 4095 is bright.

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

const uint8_t LIGHT_PIN = A0;
const uint8_t LED_PIN   = D2;

const int DARK_LEVEL = 1500;   // below this the LED comes on - tune for your room
const int HYSTERESIS = 200;    // it goes off again only above DARK_LEVEL + this

bool ledOn = false;

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate: setup() prints at once
  pinMode(LED_PIN, OUTPUT);

  Serial.println("Automatic Night Light - cover the sensor to switch the LED on");
  Serial.print("threshold: LED on below ");
  Serial.print(DARK_LEVEL);
  Serial.print(", off above ");
  Serial.println(DARK_LEVEL + HYSTERESIS);
}

void loop() {
  int light = analogRead(LIGHT_PIN);        // 0 .. 4095 on the Nano ESP32

  if (!ledOn && light < DARK_LEVEL) {
    ledOn = true;
  } else if (ledOn && light > DARK_LEVEL + HYSTERESIS) {
    ledOn = false;
  }
  digitalWrite(LED_PIN, ledOn ? HIGH : LOW);

  Serial.print("light = ");
  Serial.print(light);
  Serial.print("  LED ");
  Serial.println(ledOn ? "on" : "off");

  delay(200);
}
