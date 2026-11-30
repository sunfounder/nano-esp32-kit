/*
  Transistor Switch
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - S8050 (NPN) transistor x1
    - LED (red) x1
    - 1 kohm resistor x1 (base)
    - 220 ohm resistor x1 (LED)
    - 10 kohm resistor x1 (pull-up for the button)
    - Push button x1
    - Breadboard and jumper wires

  Wiring (use the 3V3 and GND pins of the expansion board header)
    3V3 -> 220 ohm -> LED anode
    LED cathode -> collector of the S8050 (flat side facing you, legs down:
                   the right-hand leg)
    emitter of the S8050 (the left-hand leg, the one with the arrow) -> GND
    D6 -> 1 kohm -> base of the S8050 (the middle leg)
    D5 -> one leg of the push button, other leg -> GND
    D5 -> 10 kohm resistor -> 3V3 (pull-up, same node as the button leg)

  New idea in this lesson: the LED is not powered by the D6 pin. D6 only
  supplies a tiny base current (about 2.5 mA through the 1 kohm resistor), and
  the transistor lets a much larger current flow from 3V3 through the LED. That
  is how you drive loads that a GPIO pin could never supply on its own.

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

const uint8_t BUTTON_PIN = D5;
const uint8_t BASE_PIN = D6;

bool lastPressed = false;

void setup() {
  Serial.begin(115200);
  delay(1500);

  pinMode(BASE_PIN, OUTPUT);
  // the internal pull-up stays enabled, the 10 kohm resistor adds a second one
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  digitalWrite(BASE_PIN, LOW);
  Serial.println("Transistor Switch - hold the button to switch the load on");
}

void loop() {
  bool pressed = (digitalRead(BUTTON_PIN) == LOW);

  // HIGH on the base turns the transistor on (it saturates and acts as a closed switch).
  digitalWrite(BASE_PIN, pressed ? HIGH : LOW);

  if (pressed != lastPressed) {
    Serial.println(pressed ? "Transistor ON  -> load powered" : "Transistor OFF -> load unpowered");
    lastPressed = pressed;
  }

  delay(10);
}

/*
  Going further
    - Replace the LED with the DC motor or the fan of this kit and the same
      sketch will switch it on and off. Motors are inductive loads: put a
      flyback diode across the motor terminals first, otherwise the voltage
      spike can destroy the transistor.
    - A transistor switch can also be driven with PWM (analogWrite on the base
      pin) to control the speed of a motor or the brightness of a lamp.
*/
