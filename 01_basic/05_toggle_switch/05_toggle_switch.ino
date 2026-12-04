/*
  Toggle Switch
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - LED (red) x1
    - Tilt switch (SW-520D) x1
    - 220 ohm resistor x1
    - Breadboard and jumper wires

  Wiring (one GND pin of the expansion board header)
    D2 -> 220 ohm -> LED anode (cathode -> GND)
    D5 -> one leg of the tilt switch, other leg -> GND

  A tilt switch is read like a button: the pull-up resistor lives inside the
  chip here, so no 10 kohm resistor is needed. INPUT_PULLUP switches it on, and
  D5 is then LOW while the switch is tilted and HIGH when it is upright.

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
  // INPUT_PULLUP is the whole pull-up circuit now: no resistor on the board.
  pinMode(TILT_PIN, INPUT_PULLUP);

  // Read the pin once. If the board happens to lie tilted when it starts, that is
  // the resting state, not the first tilt of the evening - without this line the
  // LED would switch on by itself after every reset.
  lastReading = digitalRead(TILT_PIN);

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
