/*
  Potentiometer Dimmer
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - 10 kohm potentiometer x1
    - LED (red) x1
    - 220 ohm resistor x1
    - Breadboard and jumper wires

  Wiring (use the 3V3 and GND pins of the expansion board header)
    potentiometer outer leg 1 -> 3V3
    potentiometer outer leg 2 -> GND
    potentiometer middle leg (wiper) -> A0
    D2 -> 220 ohm -> LED anode (cathode -> GND)

  New idea in this lesson: the ESP32 can measure a voltage with analogRead().
  The Nano ESP32 ADC returns a number between 0 and 4095 (12 bits), where
  0 means 0 V and 4095 means about 3.3 V. We map that number to the PWM range
  of analogWrite() (0 - 255) to dim the LED.

  A0 - A3 belong to ADC1. A4 - A7 belong to ADC2, which cannot be used while
  Wi-Fi is active, so this kit uses A0 - A3 for analog inputs.

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

const uint8_t POT_PIN = A0;
const uint8_t LED_PIN = D2;

const int ADC_MAX = 4095;                 // 12-bit ADC
const int PWM_MAX = 255;                  // 8-bit PWM

const uint8_t SAMPLES = 8;                // readings averaged per update

void setup() {
  Serial.begin(115200);
  delay(1500);

  pinMode(LED_PIN, OUTPUT);
  analogReadResolution(12);               // 0 - 4095

  Serial.println("Potentiometer Dimmer - turn the knob to change the brightness");
}

void loop() {
  // Average a few readings. One ADC sample jitters on its last digits, and
  // that jitter would reach the LED as a faint flicker.
  uint32_t sum = 0;
  for (uint8_t i = 0; i < SAMPLES; i++) {
    sum += analogRead(POT_PIN);
    delay(2);
  }
  int adcValue = sum / SAMPLES;

  int duty = map(adcValue, 0, ADC_MAX, 0, PWM_MAX);

  analogWrite(LED_PIN, duty);

  Serial.print("ADC: ");
  Serial.print(adcValue);
  Serial.print("   PWM: ");
  Serial.println(duty);

  delay(100);
}
