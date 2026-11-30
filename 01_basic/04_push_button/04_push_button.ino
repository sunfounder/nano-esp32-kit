/*
  Push Button
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - LED (red) x1
    - Push button x1
    - 220 ohm resistor x1
    - 10 kohm resistor x1 (pull-up for the button)
    - Breadboard and jumper wires

  Wiring (use the 3V3 and GND pins of the expansion board header)
    D2 -> 220 ohm -> LED anode (cathode -> GND)
    D5 -> one leg of the push button, other leg -> GND
    D5 -> 10 kohm resistor -> 3V3 (pull-up, same node as the button leg)

  D5 is held at 3.3 V by the external 10 kohm pull-up; the sketch also switches
  on the internal pull-up of the pin, so the input is pulled up twice and reads
    HIGH when the button is released
    LOW  when the button is pressed

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

const uint8_t LED_PIN = D2;
const uint8_t BUTTON_PIN = D5;

bool lastPressed = false;

void setup() {
  Serial.begin(115200);
  delay(1500);

  pinMode(LED_PIN, OUTPUT);
  // the internal pull-up stays enabled, the 10 kohm resistor adds a second one
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  Serial.println("Push Button - press the button to light the LED");
}

void loop() {
  bool pressed = (digitalRead(BUTTON_PIN) == LOW);

  digitalWrite(LED_PIN, pressed ? HIGH : LOW);

  // Print only when something changes, so the Serial Monitor stays readable.
  if (pressed != lastPressed) {
    Serial.println(pressed ? "Button pressed  -> LED on" : "Button released -> LED off");
    lastPressed = pressed;
  }

  delay(10);
}
