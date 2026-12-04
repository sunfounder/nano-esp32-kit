/*
  Mini Piano
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - Passive buzzer x1
    - S8050 (NPN) transistor x1
    - 1 kohm resistor x1
    - Push button x3
    - Breadboard and jumper wires

  Wiring (3V3 and one GND pin of the expansion board header, plus GND for the buttons)
    3V3 -> buzzer "+" pin
    buzzer "-" pin -> collector of the S8050 (flat side facing you, legs down:
                      the right-hand leg)
    emitter of the S8050 (the left-hand leg) -> GND
    D8 -> 1 kohm -> base of the S8050 (the middle leg)
    D5, D6, D7 -> one leg of each push button, other leg -> GND

  The three buttons need no resistors: INPUT_PULLUP switches on a pull-up inside
  the chip for each pin.

  A "passive" buzzer has no oscillator of its own: it plays the frequency that
  you feed it, so we use tone(pin, frequency) to play real notes.

  New idea in this lesson: only call tone() when the pressed button changes.
  Restarting the tone on every pass of loop() would make the note stutter.

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

const uint8_t BUZZER_PIN = D8;

// One entry per key. A fourth key means one more entry in each array below
// and nothing else - the loops count this constant.
const uint8_t NOTE_COUNT = 3;
const uint8_t BUTTON_PINS[NOTE_COUNT] = { D5, D6, D7 };

// C5, E5, G5 - a C major chord
const uint16_t NOTE_FREQ[NOTE_COUNT] = { 523, 659, 784 };
const char *NOTE_NAME[NOTE_COUNT] = { "C5", "E5", "G5" };

int8_t currentNote = -1;                  // -1 means "silent"

void setup() {
  Serial.begin(115200);
  delay(1500);

  pinMode(BUZZER_PIN, OUTPUT);
  for (uint8_t i = 0; i < NOTE_COUNT; i++) {
    // one pull-up per button, inside the chip - no resistors on the board
    pinMode(BUTTON_PINS[i], INPUT_PULLUP);
  }

  Serial.println("Mini Piano - hold a button to play a note");
  Serial.println("Button 1 = C5, Button 2 = E5, Button 3 = G5");
}

void loop() {
  // Which button is held down? (-1 when none is pressed)
  int8_t pressed = -1;
  for (uint8_t i = 0; i < NOTE_COUNT; i++) {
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
