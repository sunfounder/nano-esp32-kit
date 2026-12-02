/*
  Make Some Noise
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - Active buzzer x1
    - S8050 (NPN) transistor x1
    - 1 kohm resistor x1
    - Breadboard and jumper wires

  Wiring (use the 3V3 and GND pins of the expansion board header)
    3V3 -> buzzer "+" pin
    buzzer "-" pin -> collector of the S8050 (flat side facing you, legs down:
                      the right-hand leg)
    emitter of the S8050 (the left-hand leg, the one with the arrow) -> GND
    D8 -> 1 kohm -> base of the S8050 (the middle leg)

  An "active" buzzer contains its own oscillator, so switching the pin on and
  off is enough to make a sound. The transistor works as an electronic switch:
  a small current from D8 controls the larger current that the buzzer needs,
  so the ESP32 pin is never overloaded.

  The buzzer of this kit is rated for 5 V, so it is a little quiet on the 3.3 V
  rail. Moving its "+" leg to the 5 V pin of the expansion board header (with the
  board powered over USB) makes it louder.

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

const uint8_t BUZZER_PIN = D8;

const uint16_t SHORT_BEEP = 100;
const uint16_t LONG_BEEP = 600;

void beep(uint16_t onTime, uint16_t offTime) {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(onTime);
  digitalWrite(BUZZER_PIN, LOW);
  delay(offTime);
}

void setup() {
  Serial.begin(115200);
  delay(1500);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println("Make Some Noise");

  // A short start-up chirp
  beep(SHORT_BEEP, 0);
  delay(50);
}

void loop() {
  Serial.println("One short beep");
  beep(SHORT_BEEP, 700);

  Serial.println("Two short beeps");
  beep(SHORT_BEEP, 100);
  beep(SHORT_BEEP, 700);

  Serial.println("One long beep");
  beep(LONG_BEEP, 700);

  Serial.println("S O S  (three short, three long, three short)");
  for (int i = 0; i < 3; i++) beep(SHORT_BEEP, 150);
  delay(200);
  for (int i = 0; i < 3; i++) beep(LONG_BEEP, 150);
  delay(200);
  for (int i = 0; i < 3; i++) beep(SHORT_BEEP, 150);

  delay(1500);
}
