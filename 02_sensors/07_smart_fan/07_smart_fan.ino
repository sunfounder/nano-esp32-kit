/*
  Smart Fan
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - Thermistor (NTC) x1 + 10 kohm resistor x1
    - DC fan x1, TA6586 motor driver x1

  Wiring
    thermistor   -> A1 (divider with the 10 kohm resistor towards 3V3)
    TA6586 FI    -> D9        TA6586 BI -> D10
    TA6586 VCC   -> 5V        TA6586 GND -> GND
    fan          -> TA6586 F0 and B0

  What this lesson teaches
    - the temperature decides how fast the fan runs: three clear steps instead of
      one on/off decision
    - the driver inputs are set low BEFORE they become outputs, so the fan cannot
      start by itself at power-up
    - a fan only needs one direction, so BI stays low all the time

  Serial : 115200 baud
*/

const uint8_t THERMISTOR_PIN = A1;
const uint8_t MOTOR_FI = D9;      // forward input of the TA6586
const uint8_t MOTOR_BI = D10;     // backward input, unused here

const float OFF_TEMP  = 30.0;     // below this the fan is quiet
const float FULL_TEMP = 35.0;     // from here it runs at full speed

unsigned long lastCheck = 0;
const unsigned long CHECK_PERIOD = 1000;

void fanOff() {
  digitalWrite(MOTOR_FI, LOW);
  digitalWrite(MOTOR_BI, LOW);
}

void fanSpeed(uint8_t duty) {     // duty 0..255
  digitalWrite(MOTOR_BI, LOW);    // one direction only
  analogWrite(MOTOR_FI, duty);
}

float readTemperature() {
  // average four readings, the ADC is a little noisy on its own
  uint32_t mv = 0;
  for (uint8_t i = 0; i < 4; i++) {
    mv += analogReadMilliVolts(THERMISTOR_PIN);
    delay(5);
  }
  mv /= 4;

  // divider towards 3V3, then the beta equation - same maths as chapter 1
  float resistance = 10000.0 * mv / (3300.0 - mv);
  float kelvin = 1.0 / (1.0 / (25.0 + 273.15) + log(resistance / 10000.0) / 3950.0);
  return kelvin - 273.15;
}

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate: setup() prints at once
  Serial.println("Smart Fan");

  // low first, output second: the output latch is not guaranteed to be low at
  // reset, and a fan that starts by itself at power-up pulls a large current
  digitalWrite(MOTOR_FI, LOW);
  digitalWrite(MOTOR_BI, LOW);
  pinMode(MOTOR_FI, OUTPUT);
  pinMode(MOTOR_BI, OUTPUT);
  fanOff();
}

void loop() {
  if (millis() - lastCheck < CHECK_PERIOD) return;
  lastCheck = millis();

  float celsius = readTemperature();
  if (isnan(celsius) || celsius < -20 || celsius > 100) {
    Serial.println("the thermistor looks disconnected - check 3V3, A1, GND");
    fanOff();
    return;
  }

  // three steps: off, half speed, full speed
  uint8_t duty;
  const char *word;
  if (celsius < OFF_TEMP) {
    duty = 0;
    word = "off";
  } else if (celsius < FULL_TEMP) {
    duty = 128;
    word = "half";
  } else {
    duty = 255;
    word = "full";
  }

  if (duty == 0) {
    fanOff();
  } else {
    fanSpeed(duty);
  }

  Serial.printf("%.1f C -> fan %s\n", celsius, word);
}
