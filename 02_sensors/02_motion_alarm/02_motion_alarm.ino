/*
  Motion Alarm
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - PIR motion sensor module x1
    - Passive buzzer x1
    - S8050 (NPN) transistor x1
    - 1 kohm resistor x1
    - Breadboard and jumper wires

  Wiring (GND and the supply come from the expansion board header)
    PIR module: 3V3 -> VCC, GND -> GND, OUT -> D5
    Buzzer:     3V3 -> buzzer "+" pin
                buzzer "-" pin -> collector of the S8050 (right-hand leg, flat side
                                  facing you, legs down)
                emitter of the S8050 (left-hand leg, the one with the arrow) -> GND
                D8 -> 1 kohm resistor -> base of the S8050 (middle leg)

  Why the transistor: a passive buzzer draws more current than a GPIO pin should
  supply, and the tone() signal is a square wave the transistor can switch much
  more comfortably than the pin itself.

  What is new in this lesson: the PIR already made the decision, so the work moves
  to the timing. One trigger (a rising edge) starts one alarm of fixed length, and
  a cool-down afterwards stops the next edge from starting another. Nothing in the
  loop waits: the alarm length and the tone rhythm are both millis() comparisons,
  which is why the sensor keeps being read while the alarm sounds.

  The module needs about a minute to settle after power-up and may fire a few times
  while it does; it detects changes of infrared, which is why warm air, sunlight and
  a window can set it off. Its two knobs and the H/L jumper are described on the PIR
  component page: the distance knob sets the range, the delay knob how long OUT stays
  high (5 s at the shortest setting), and that module delay is what really decides how
  soon the next trigger can arrive.

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

const uint8_t PIR_PIN    = D5;
const uint8_t BUZZER_PIN = D8;

const unsigned int TONE_LOW  = 880;      // Hz, the two tones of the alarm
const unsigned int TONE_HIGH = 1320;
const unsigned long TONE_STEP = 180;     // how often the two tones alternate

const unsigned long ALARM_TIME = 2000;   // one alarm lasts this long, whatever the person does
const unsigned long COOLDOWN   = 5000;   // quiet time after an alarm before a new one may start

bool alarmOn = false;
unsigned long alarmStart = 0;
unsigned long lastAlarmEnd = 0;
unsigned long lastTone = 0;
bool highTone = false;

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate: setup() prints at once
  pinMode(PIR_PIN, INPUT);             // the module drives the pin itself
  pinMode(BUZZER_PIN, OUTPUT);
  noTone(BUZZER_PIN);

  Serial.println("Motion Alarm - the module needs about a minute, keep still");
  delay(3000);
  Serial.println("ready - it may still fire a few times while settling");
}

void loop() {
  unsigned long now = millis();
  bool motion = digitalRead(PIR_PIN) == HIGH;

  // A rising edge starts one alarm. COOLDOWN keeps the next edge from
  // restarting it straight away.
  if (!alarmOn && motion && now - lastAlarmEnd >= COOLDOWN) {
    alarmOn = true;
    alarmStart = now;
    lastTone = now;
    Serial.println("motion detected - alarm");
  }

  if (!alarmOn) return;

  if (now - alarmStart >= ALARM_TIME) {
    alarmOn = false;
    lastAlarmEnd = now;
    noTone(BUZZER_PIN);
    Serial.println("alarm over - cooling down");
    return;
  }

  // Two alternating tones make the alarm harder to ignore. The rhythm is a
  // comparison, not a delay, so the sensor above is still read every few ms.
  if (now - lastTone >= TONE_STEP) {
    lastTone = now;
    highTone = !highTone;
    tone(BUZZER_PIN, highTone ? TONE_HIGH : TONE_LOW);
  }
}
