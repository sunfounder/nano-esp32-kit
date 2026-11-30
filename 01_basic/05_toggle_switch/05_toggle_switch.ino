/*
  Toggle Switch
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - LED (red) x1
    - Tilt switch (SW-520D) x1
    - 220 ohm resistor x1
    - 10 kohm resistor x1 (pull-up for the tilt switch)
    - Breadboard and jumper wires

  Wiring (use the 3V3 and GND pins of the expansion board header)
    D2 -> 220 ohm -> LED anode (cathode -> GND)
    D5 -> one leg of the tilt switch, other leg -> GND
    D5 -> 10 kohm resistor -> 3V3 (pull-up, same node as the switch leg)

  A tilt switch is read like a button: D5 is held at 3.3 V by the external
  10 kohm pull-up (and by the internal pull-up the sketch switches on), so it is
  LOW while the switch is tilted and HIGH when it is upright.

  New idea in this lesson: the switch does not set the LED directly, it
  *toggles* it. We look for the moment the switch goes from upright to tilted
  (a falling edge) and flip the LED state once per tilt.

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

const uint8_t LED_PIN = D2;
const uint8_t TILT_PIN = D5;

bool ledState = false;
int lastReading = HIGH;

void setup() {
  Serial.begin(115200);
  delay(1500);

  pinMode(LED_PIN, OUTPUT);
  // the internal pull-up stays enabled, the 10 kohm resistor adds a second one
  pinMode(TILT_PIN, INPUT_PULLUP);

  digitalWrite(LED_PIN, ledState);
  Serial.println("Toggle Switch - tilt the switch to toggle the LED");
}

void loop() {
  int reading = digitalRead(TILT_PIN);

  // HIGH -> LOW means the switch was just tilted.
  if (reading == LOW && lastReading == HIGH) {
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState);

    Serial.print("Tilt detected -> LED ");
    Serial.println(ledState ? "on" : "off");

    delay(50);                      // ignore the mechanical bounce of the switch
  }

  lastReading = reading;
  delay(10);
}
