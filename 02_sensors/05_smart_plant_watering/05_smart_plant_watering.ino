/*
  Smart Plant Watering
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - Capacitive soil moisture sensor v1.2 x1
    - DC water pump x1, TA6586 motor driver x1, tube x1

  Wiring
    soil sensor  -> A3 (signal), 3V3, GND          same pin as the soil monitor lesson
    TA6586 FI    -> D9        TA6586 BI -> D10
    TA6586 VCC   -> 5V        TA6586 GND -> GND
    pump         -> TA6586 F0 and B0, tube into the pot

  What this lesson teaches
    - the reading is the previous lesson's job: the same two calibration points turn
      the raw value into a percentage, and one threshold decides whether to water
    - a motor driver has a truth table, and "both inputs low" is the safe state: it
      must be written BEFORE the pins become outputs, or the pump can kick on at
      power-up with its full inrush current
    - a pump must never run unattended: it runs for a few seconds and then waits a
      minute before it may start again

  Serial : 115200 baud
*/

const uint8_t SOIL_PIN = A3;
const uint8_t MOTOR_FI = D9;      // forward input of the TA6586
const uint8_t MOTOR_BI = D10;     // backward input

// the two calibration points measured in the soil monitor lesson
const int DRY_RAW = 2200;         // blade in dry air
const int WET_RAW = 3200;         // blade in a glass of water
const int DRY_ALARM = 40;         // percent: below this the pot needs water

const unsigned long PUMP_TIME = 3000;    // one watering: 3 seconds
const unsigned long WAIT_TIME = 60000;   // then a minute before the next one

unsigned long lastWatering = 0;          // 0 means "never watered"

void pumpOff() {                  // both low: nothing is driven, the pump coasts
  digitalWrite(MOTOR_FI, LOW);
  digitalWrite(MOTOR_BI, LOW);
}

void pumpOn() {
  digitalWrite(MOTOR_BI, LOW);
  digitalWrite(MOTOR_FI, HIGH);
}

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate: setup() prints at once
  Serial.println("Smart Plant Watering");

  // low first, output second: the output latch is not guaranteed to be low after a
  // reset, and a pump that starts by itself pulls a large current
  digitalWrite(MOTOR_FI, LOW);
  digitalWrite(MOTOR_BI, LOW);
  pinMode(MOTOR_FI, OUTPUT);
  pinMode(MOTOR_BI, OUTPUT);
  pumpOff();
}

void loop() {
  int raw = analogRead(SOIL_PIN);
  int moisture = constrain(map(raw, DRY_RAW, WET_RAW, 0, 100), 0, 100);
  bool dry = moisture < DRY_ALARM;

  Serial.printf("soil %d (%d %%) %s\n", raw, moisture, dry ? "dry" : "wet");

  if (dry && (lastWatering == 0 || millis() - lastWatering > WAIT_TIME)) {
    Serial.println("watering 3 s ...");
    pumpOn();
    delay(PUMP_TIME);          // nothing else has to happen while the pump runs
    pumpOff();
    lastWatering = millis();
    Serial.println("done - next watering possible in 60 s");
  }

  delay(1000);        // one look per second is plenty for soil
}
