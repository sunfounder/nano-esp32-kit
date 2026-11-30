/*
  Smart Plant Watering
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - Soil moisture sensor x1
    - DC water pump x1, TA6586 motor driver x1

  Wiring
    soil sensor  -> A0 (signal), 3V3, GND
    TA6586 FI    -> D9        TA6586 BI -> D10
    TA6586 VCC   -> 5V        TA6586 GND -> GND
    pump         -> TA6586 F0 and B0

  What this lesson teaches
    - read a sensor, compare it with a threshold, and switch something on
    - a pump must never run unattended: it stops after a few seconds, and it
      waits before it may start again
    - the driver inputs are set low BEFORE they become outputs, so the pump
      cannot kick on at power-up

  Serial : 115200 baud
*/

const uint8_t SOIL_PIN = A0;
const uint8_t MOTOR_FI = D9;      // forward input of the TA6586
const uint8_t MOTOR_BI = D10;     // backward input

const int DRY_LEVEL = 2200;       // below this the soil is dry - tune for your soil
const unsigned long PUMP_TIME = 3000;   // one watering: 3 seconds
const unsigned long WAIT_TIME = 60000;  // then wait a minute before the next

unsigned long lastWatering = 0;

void pumpOff() {                  // both low: the pump coasts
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

  // low first, output second: the output latch is not guaranteed to be low at
  // reset, and a pump that starts by itself at power-up pulls a large current
  digitalWrite(MOTOR_FI, LOW);
  digitalWrite(MOTOR_BI, LOW);
  pinMode(MOTOR_FI, OUTPUT);
  pinMode(MOTOR_BI, OUTPUT);
  pumpOff();
}

void loop() {
  int raw = analogRead(SOIL_PIN);
  bool dry = raw < DRY_LEVEL;

  Serial.printf("soil %d (%s)\n", raw, dry ? "dry" : "wet");

  if (dry && (millis() - lastWatering > WAIT_TIME || lastWatering == 0)) {
    Serial.println("watering ...");
    pumpOn();
    delay(PUMP_TIME);
    pumpOff();
    lastWatering = millis();
    Serial.println("done");
  }

  delay(1000);        // one look per second is plenty for soil
}
