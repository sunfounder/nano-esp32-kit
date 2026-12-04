/*
  Breathing LED
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - LED (red) x1
    - 220 ohm resistor x1
    - Breadboard and jumper wires

  Wiring (use the 3V3 and GND pins of the expansion board header)
    D2 -> 220 ohm -> LED anode (cathode -> GND)

  New idea in this lesson: instead of only HIGH or LOW, the pin can output a
  PWM (pulse width modulation) signal with analogWrite(). The value 0 means
  always off, 255 means always on, and everything in between makes the LED
  appear dimmer or brighter.

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

const uint8_t LED_PIN = D2;

const uint8_t STEP_DELAY = 8;             // milliseconds between brightness steps
const uint8_t MAX_DUTY = 255;

void setup() {
  Serial.begin(115200);
  delay(1500);

  pinMode(LED_PIN, OUTPUT);

  Serial.println("Breathing LED - the LED fades in and out");
}

void loop() {
  // Fade in: 0 ... 255
  for (int duty = 0; duty <= MAX_DUTY; duty++) {
    analogWrite(LED_PIN, duty);
    delay(STEP_DELAY);
  }

  // Fade out: 255 ... 0
  for (int duty = MAX_DUTY; duty >= 0; duty--) {
    analogWrite(LED_PIN, duty);
    delay(STEP_DELAY);
  }
}
