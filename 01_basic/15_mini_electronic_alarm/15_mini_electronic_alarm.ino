/*
  Mini Electronic Alarm
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - Tilt switch (SW-520D) x1
    - Passive buzzer x1
    - S8050 (NPN) transistor x1
    - 1 kohm resistor x1
    - 10 kohm resistor x1 (pull-up for the tilt switch)
    - Breadboard and jumper wires

  Wiring (use the 3V3 and GND pins of the expansion board header)
    D5 -> one leg of the tilt switch, other leg -> GND
    D5 -> 10 kohm resistor -> 3V3 (pull-up, same node as the switch leg)
    3V3 -> buzzer "+" pin
    buzzer "-" pin -> collector of the S8050 (flat side facing you, legs down:
                      the right-hand leg)
    emitter of the S8050 (the left-hand leg) -> GND
    D8 -> 1 kohm -> base of the S8050 (the middle leg)

  This is the first "device" of the course: it combines a sensor (the tilt
  switch) with an output (the buzzer) and its own state. Tilt the switch and
  the alarm starts; put it back upright and the alarm stops.

  If you use an active buzzer instead of a passive one, replace the two tone()
  calls with digitalWrite(BUZZER_PIN, HIGH) and LOW.

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

const uint8_t TILT_PIN = D5;
const uint8_t BUZZER_PIN = D8;

const uint16_t TONE_LOW = 800;
const uint16_t TONE_HIGH = 1200;

bool alarmOn = false;

void setup() {
  Serial.begin(115200);
  delay(1500);

  pinMode(BUZZER_PIN, OUTPUT);
  // the internal pull-up stays enabled, the 10 kohm resistor adds a second one
  pinMode(TILT_PIN, INPUT_PULLUP);

  noTone(BUZZER_PIN);

  Serial.println("Mini Electronic Alarm is armed");
  Serial.println("Tilt the switch to sound the alarm.");
}

void loop() {
  bool tilted = (digitalRead(TILT_PIN) == LOW);

  if (tilted && !alarmOn) {
    alarmOn = true;
    Serial.println("ALARM! The switch was tilted.");
  } else if (!tilted && alarmOn) {
    alarmOn = false;
    noTone(BUZZER_PIN);
    Serial.println("The switch is upright again - alarm stopped.");
    delay(100);                           // ignore contact bounce
  }

  if (alarmOn) {
    tone(BUZZER_PIN, TONE_LOW);
    delay(150);
    tone(BUZZER_PIN, TONE_HIGH);
    delay(150);
  } else {
    delay(20);
  }
}
