/*
  PWM Control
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

  This lesson looks inside the PWM signal that the potentiometer dimmer project used.
  analogWrite(pin, 0..255) sets the duty cycle: the percentage of each period
  in which the pin is HIGH. At the default PWM frequency of about 1 kHz the
  LED is switched on and off 1000 times per second, which your eye sees as a
  brightness rather than a flicker.

  Two details worth remembering:
    - This board can generate eight independent PWM channels at the same time.
    - analogWrite() takes 0 - 255 here, whatever the ADC resolution is, so the
      12-bit reading has to be mapped down (and can be averaged to remove noise).

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

const uint8_t POT_PIN = A0;
const uint8_t LED_PIN = D2;

const int ADC_MAX = 4095;                 // 12-bit ADC
const int PWM_MAX = 255;                  // 8-bit PWM

const uint8_t SAMPLES = 8;                // readings averaged per update
const float PWM_PERIOD_US = 1000.0f;      // about 1 kHz

void setup() {
  Serial.begin(115200);
  delay(1500);

  pinMode(LED_PIN, OUTPUT);
  analogReadResolution(12);

  Serial.println("PWM Control");
  Serial.println("Turn the knob: 0 % is off, 100 % is full brightness.");
}

void loop() {
  // Average a few readings so that the ADC noise does not make the LED flicker.
  uint32_t sum = 0;
  for (uint8_t i = 0; i < SAMPLES; i++) {
    sum += analogRead(POT_PIN);
    delay(2);
  }
  int adcValue = sum / SAMPLES;

  int duty = map(adcValue, 0, ADC_MAX, 0, PWM_MAX);
  analogWrite(LED_PIN, duty);

  int percent = map(duty, 0, PWM_MAX, 0, 100);
  float onTimeUs = PWM_PERIOD_US * duty / (float)PWM_MAX;

  // A small bar so the duty cycle is visible in the Serial Monitor.
  char bar[21];
  int filled = percent / 5;               // 0 - 20 blocks
  for (int i = 0; i < 20; i++) {
    bar[i] = (i < filled) ? '#' : '.';
  }
  bar[20] = '\0';

  Serial.print("[");
  Serial.print(bar);
  Serial.print("] ");
  Serial.print(percent);
  Serial.print(" %   duty: ");
  Serial.print(duty);
  Serial.print("/255   on-time: ");
  Serial.print(onTimeUs, 0);
  Serial.println(" us");

  delay(150);
}
