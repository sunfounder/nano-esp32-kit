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

  Wiring (3V3 and one GND pin of the expansion board header)
    D2 -> 220 ohm -> LED anode (cathode -> GND)
    D5 -> one leg of the push button, other leg -> GND
    D5 -> 10 kohm resistor -> 3V3 (the pull-up, same node as the button leg)

  The 10 kohm resistor holds D5 at 3.3 V while the button is released, so the pin
  reads
    HIGH when the button is released
    LOW  when the button is pressed

  pinMode(pin, INPUT) only reads the pin; the resistor does the pulling up. The
  chip can also pull a pin up by itself, which is pinMode(pin, INPUT_PULLUP) and
  needs no resistor - the later projects use that instead.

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
  // The 10 kohm resistor is the pull-up. INPUT reads the pin without switching
  // on the one inside the chip, so this project shows what the resistor does.
  pinMode(BUTTON_PIN, INPUT);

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
