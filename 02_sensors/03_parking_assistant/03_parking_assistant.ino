/*
  Parking Assistant
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components : ultrasonic distance module x1, active buzzer x1, red LED x1 + 220 ohm
  Wiring     : module VCC -> 3V3   GND -> GND   TRIG -> D9   ECHO -> D10
               buzzer + -> D8 (through an S8050 transistor if yours draws > 20 mA)
               LED anode -> D6 with 220 ohm, cathode -> GND

  What this lesson teaches
    - a pulse tells you a distance: TRIG sends a chirp, ECHO stays high until the
      echo returns, so distance = microseconds * 0.0343 / 2
    - the same number drives four behaviours: silence, slow beeps, fast beeps, and
      an almost solid tone
    - the loop never blocks, so the beeping keeps its rhythm while measuring

  Serial : 115200 baud
*/

const uint8_t TRIG_PIN = D9;
const uint8_t ECHO_PIN = D10;
const uint8_t BUZZER_PIN = D8;
const uint8_t LED_PIN = D6;

// the four bands, in centimetres: clear, notice, warning, stop
const float CLEAR_DISTANCE = 100.0;
const float MID_DISTANCE   = 50.0;
const float NEAR_DISTANCE  = 20.0;

unsigned long lastBeep = 0;
bool beepOn = false;

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate: setup() prints at once
  Serial.println("Parking Assistant");

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  beep(false);
}

void loop() {
  float cm = measureDistance();

  if (cm < 0) {
    Serial.println("no echo - check TRIG on D9, ECHO on D10, VCC on 3V3");
    beep(false);
    delay(300);
    return;
  }

  // the closer the object, the shorter the gap between two beeps
  unsigned long interval;
  const char *word;
  if (cm > CLEAR_DISTANCE)      { interval = 0;   word = "clear"; }
  else if (cm > MID_DISTANCE)   { interval = 700; word = "notice"; }
  else if (cm > NEAR_DISTANCE)  { interval = 200; word = "warning"; }
  else                          { interval = 80;  word = "STOP"; }

  beepWithInterval(interval);
  Serial.printf("%.1f cm  %s\n", cm, word);

  delay(60);              // the sensor needs a quiet moment between two pings
}

// ------------------------------------------------------------------ helpers

// One measurement. The pulseIn timeout of 30 ms corresponds to about 5 m.
float measureDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long us = pulseIn(ECHO_PIN, HIGH, 30000UL);
  if (us == 0) return -1.0;
  return us * 0.0343 / 2.0;
}

// Buzzer and LED always switch together.
void beep(bool on) {
  beepOn = on;
  digitalWrite(BUZZER_PIN, on ? HIGH : LOW);
  digitalWrite(LED_PIN, on ? HIGH : LOW);
}

// Toggle at a rhythm without stopping the rest of the loop.
void beepWithInterval(unsigned long interval) {
  if (interval == 0) {
    beep(false);
    return;
  }
  if (millis() - lastBeep >= interval) {
    lastBeep = millis();
    beep(!beepOn);
  }
}
