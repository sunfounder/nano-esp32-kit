/*
  Blink an LED
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - LED (red) x1
    - 220 ohm resistor x1
    - Breadboard and jumper wires

  Wiring (use the 3V3 and GND pins of the expansion board header)
    D2  -> 220 ohm -> LED anode   (the long leg)
    LED cathode (the short leg) -> GND

  The resistor limits the current through the LED. Without it the LED and the
  pin can be damaged.

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

const uint8_t LED_PIN = D2;
const uint32_t BLINK_INTERVAL = 500;      // milliseconds

void setup() {
  Serial.begin(115200);
  delay(1500);

  pinMode(LED_PIN, OUTPUT);               // the pin drives the LED, so it is an output

  Serial.println("Blink an LED");
  Serial.println("Change BLINK_INTERVAL to make the LED blink faster or slower.");
}

void loop() {
  digitalWrite(LED_PIN, HIGH);            // 3.3 V on the pin -> current flows -> LED on
  Serial.println("LED on");
  delay(BLINK_INTERVAL);

  digitalWrite(LED_PIN, LOW);             // 0 V on the pin -> LED off
  Serial.println("LED off");
  delay(BLINK_INTERVAL);
}
