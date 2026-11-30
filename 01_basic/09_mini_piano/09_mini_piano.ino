/*
  Mini Piano
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - Passive buzzer x1
    - S8050 (NPN) transistor x1
    - 1 kohm resistor x1
    - Push button x3
    - 10 kohm resistor x3 (pull-up for every button)
    - Breadboard and jumper wires

  Wiring (use the 3V3 and GND pins of the expansion board header)
    3V3 -> buzzer "+" pin
    buzzer "-" pin -> collector of the S8050 (flat side facing you, legs down:
                      the right-hand leg)
    emitter of the S8050 (the left-hand leg) -> GND
    D8 -> 1 kohm -> base of the S8050 (the middle leg)
    D5, D6, D7 -> one leg of each push button, other leg -> GND
    D5, D6, D7 -> 10 kohm resistor each -> 3V3 (pull-ups, same node as the buttons)

  A "passive" buzzer has no oscillator of its own: it plays the frequency that
  you feed it, so we use tone(pin, frequency) to play real notes.

  New idea in this lesson: only call tone() when the pressed button changes.
  Restarting the tone on every pass of loop() would make the note stutter.

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

const uint8_t BUZZER_PIN = D8;
const uint8_t BUTTON_PINS[3] = { D5, D6, D7 };

// C5, E5, G5 - a C major chord
const uint16_t NOTE_FREQ[3] = { 523, 659, 784 };
const char *NOTE_NAME[3] = { "C5", "E5", "G5" };

int8_t currentNote = -1;                  // -1 means "silent"

void setup() {
  Serial.begin(115200);
  delay(1500);

  pinMode(BUZZER_PIN, OUTPUT);
  for (uint8_t i = 0; i < 3; i++) {
    // the internal pull-ups stay enabled, the 10 kohm resistors add a second one each
    pinMode(BUTTON_PINS[i], INPUT_PULLUP);
  }

  Serial.println("Mini Piano - hold a button to play a note");
  Serial.println("Button 1 = C5, Button 2 = E5, Button 3 = G5");
}

void loop() {
  // Which button is held down? (-1 when none is pressed)
  int8_t pressed = -1;
  for (uint8_t i = 0; i < 3; i++) {
    if (digitalRead(BUTTON_PINS[i]) == LOW) {
      pressed = (int8_t)i;
      break;                              // play the lowest-numbered button
    }
  }

  // Only touch the buzzer when the pressed button changed.
  if (pressed != currentNote) {
    if (pressed < 0) {
      noTone(BUZZER_PIN);
      Serial.println("Silence");
    } else {
      tone(BUZZER_PIN, NOTE_FREQ[pressed]);
      Serial.print("Playing ");
      Serial.print(NOTE_NAME[pressed]);
      Serial.print(" (");
      Serial.print(NOTE_FREQ[pressed]);
      Serial.println(" Hz)");
    }
    currentNote = pressed;
  }

  delay(10);
}
