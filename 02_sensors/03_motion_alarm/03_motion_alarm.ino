/*
  Motion Alarm
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - PIR motion sensor module x1
    - Passive buzzer x1
    - S8050 (NPN) transistor x1
    - 1 kohm resistor x1
    - Breadboard and jumper wires

  Wiring (use the 3V3 and GND pins of the expansion board header)
    PIR module: 3V3 -> VCC, GND -> GND, OUT -> D5
    Buzzer:     3V3 -> buzzer "+" pin
                buzzer "-" pin -> collector of the S8050 (right-hand leg, flat side
                                  facing you, legs down)
                emitter of the S8050 (left-hand leg, the one with the arrow) -> GND
                D8 -> 1 kohm resistor -> base of the S8050 (middle leg)

  Why the transistor: a passive buzzer draws more current than a GPIO pin should
  supply, and the tone() signal is a square wave the transistor can switch much
  more comfortably than the pin itself.

  The PIR module holds its output HIGH for a while after it sees movement, so the
  sketch simply plays the alarm while the pin is high and stops when it falls
  back to LOW. The module needs up to a minute to settle after power-up.

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

const uint8_t PIR_PIN    = D5;
const uint8_t BUZZER_PIN = D8;

const unsigned int TONE_LOW  = 880;    // Hz, the two tones of the alarm
const unsigned int TONE_HIGH = 1320;

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate: setup() prints at once
  pinMode(PIR_PIN, INPUT);             // the module drives the pin itself
  pinMode(BUZZER_PIN, OUTPUT);
  noTone(BUZZER_PIN);

  Serial.println("Motion Alarm - warming up the PIR module, keep still");
  delay(3000);
  Serial.println("ready");
}

void loop() {
  bool motion = digitalRead(PIR_PIN) == HIGH;

  if (motion) {
    Serial.println("motion detected - alarm");
    // two alternating tones make the alarm harder to ignore
    for (uint8_t i = 0; i < 6; i++) {
      tone(BUZZER_PIN, TONE_LOW);
      delay(180);
      tone(BUZZER_PIN, TONE_HIGH);
      delay(180);
    }
    noTone(BUZZER_PIN);
  } else {
    noTone(BUZZER_PIN);
    Serial.println("no motion");
  }

  delay(300);
}
