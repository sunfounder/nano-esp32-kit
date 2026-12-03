/*
  Blink Without Waiting
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - LED (red) x1
    - 220 ohm resistor x1
    - Push button x1
    - Breadboard and jumper wires

  Wiring (one GND pin of the expansion board header)
    D2 -> 220 ohm -> LED anode (cathode -> GND)
    D5 -> one leg of the push button, other leg -> GND

  Same circuit as the push button project. The difference is the timing.

  New idea in this lesson: delay() stops everything, so a sketch that waits can
  only do one thing at a time - a button pressed during the wait is simply not
  seen. Instead the sketch remembers *when* something last happened and compares
  that with millis(), a clock that keeps running while the loop does whatever it
  wants. Nothing waits any more, so the LED keeps its rhythm and the button
  answers immediately.

  Serial : 115200 baud
*/

const uint8_t LED_PIN = D2;
const uint8_t BUTTON_PIN = D5;

const unsigned long ON_MS = 200;          // the heartbeat: short on ...
const unsigned long OFF_MS = 800;         // ... long off
const unsigned long DEBOUNCE_MS = 50;     // a new level is accepted only after this
const unsigned long REPORT_MS = 1000;     // one line per second, to show the loop runs

bool heartbeatOn = true;
bool ledOn = false;
unsigned long lastEdge = 0;               // when the LED last changed
unsigned long beats = 0;                  // how many pulses so far

bool stablePressed = false;               // the accepted, debounced button state
unsigned long lastAccept = 0;             // when that state last changed
unsigned long lastReport = 0;

void setup() {
  Serial.begin(115200);
  delay(1500);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  digitalWrite(LED_PIN, LOW);

  unsigned long now = millis();
  lastEdge = now;
  lastAccept = now;
  lastReport = now;

  Serial.println("Blink Without Waiting");
  Serial.println("Press the button to start or stop the heartbeat.");
}

void loop() {
  unsigned long now = millis();

  // ---- the output, on its own schedule --------------------------------
  if (heartbeatOn) {
    unsigned long interval = ledOn ? ON_MS : OFF_MS;
    if (now - lastEdge >= interval) {
      lastEdge = now;
      ledOn = !ledOn;
      digitalWrite(LED_PIN, ledOn);
      if (ledOn) beats++;
    }
  } else if (ledOn) {
    ledOn = false;                        // stopped: make sure it is dark
    digitalWrite(LED_PIN, LOW);
  }

  // ---- the input, on every pass ---------------------------------------
  bool pressed = (digitalRead(BUTTON_PIN) == LOW);
  if (pressed != stablePressed && now - lastAccept >= DEBOUNCE_MS) {
    stablePressed = pressed;
    lastAccept = now;
    if (pressed) {
      heartbeatOn = !heartbeatOn;
      Serial.print("heartbeat ");
      Serial.println(heartbeatOn ? "on" : "off");
    }
  }

  // ---- proof that nothing is blocked ----------------------------------
  if (now - lastReport >= REPORT_MS) {
    lastReport = now;
    Serial.printf("%lu s  %lu beats  %s\n", now / 1000, beats,
                  heartbeatOn ? "running" : "stopped");
  }
}
