/*
  Smart Fan
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - Thermistor (NTC) x1 + 10 kohm resistor x1
    - DC fan x1, TA6586 motor driver x1

  Wiring (TA6586 is an 8-pin DIP: pin 1 is the corner beside the notch)
    thermistor   -> A1 (divider with the 10 kohm resistor towards 3V3)
    D9           -> pin 2 (FI)      D10 -> pin 1 (BI)
    5V           -> pin 4 (VCC)     GND -> pin 3 (GND)
    fan red wire -> pins 7 and 8 (BO),  fan black wire -> pins 6 and 5 (FO)
                    (with this polarity the air blows away from the board;
                     swap the two wires to blow the other way)

  What this lesson teaches
    - the temperature decides how fast the fan runs: three clear steps instead of
      one on/off decision
    - the driver inputs are set low BEFORE they become outputs, so the fan cannot
      start by itself at power-up
    - a fan only needs one direction, so BI stays low all the time
    - switching a PWM output OFF means writing a duty of zero: once analogWrite()
      has taken the pin, digitalWrite() no longer reaches it
    - the border between two steps needs a dead band, or the fan flips between
      them every second when the temperature sits right on it

  Serial : 115200 baud
*/

const uint8_t THERMISTOR_PIN = A1;
const uint8_t MOTOR_FI = D9;      // forward input of the TA6586
const uint8_t MOTOR_BI = D10;     // backward input, unused here

const float OFF_TEMP  = 25.0;     // below this the fan is quiet
const float FULL_TEMP = 35.0;     // from here it runs at full speed
const float HYST      = 1.0;      // dead band at both borders, in degrees

const uint8_t HALF_DUTY = 200;    // 0..255; below about 200 this fan only buzzes
const uint8_t FULL_DUTY = 255;

int8_t step = 0;                  // 0 = off, 1 = half, 2 = full

unsigned long lastCheck = 0;
const unsigned long CHECK_PERIOD = 1000;

void fanOff() {
  // analogWrite() put MOTOR_FI on a PWM channel, and from then on the pin is
  // driven by that channel. digitalWrite() would only change the GPIO latch the
  // pin no longer listens to, so the fan would keep running. A duty of zero is
  // what switches it off.
  analogWrite(MOTOR_FI, 0);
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

  // 1 kHz is inside the range you can hear, and a small fan turns it into a
  // whine. Above 20 kHz the switching is inaudible. This setting is global for
  // analogWrite(), so it is done once here.
  analogWriteFrequency(20000);
}

void loop() {
  if (millis() - lastCheck < CHECK_PERIOD) return;
  lastCheck = millis();

  float celsius = readTemperature();
  if (isnan(celsius) || celsius < -20 || celsius > 100) {
    Serial.println("the thermistor looks disconnected - check 3V3, A1, GND");
    step = 0;
    fanOff();
    return;
  }

  // Three steps, with a dead band at each border: a step is entered at its
  // threshold and left one degree lower, so a temperature that hovers on the
  // border cannot make the fan flip back and forth.
  if (step == 0 && celsius >= OFF_TEMP) {
    step = 1;
  } else if (step == 1 && celsius < OFF_TEMP - HYST) {
    step = 0;
  } else if (step == 1 && celsius >= FULL_TEMP) {
    step = 2;
  } else if (step == 2 && celsius < FULL_TEMP - HYST) {
    step = 1;
  }

  uint8_t duty = (step == 0) ? 0 : (step == 1) ? HALF_DUTY : FULL_DUTY;
  const char *word = (step == 0) ? "off" : (step == 1) ? "half" : "full";

  if (duty == 0) {
    fanOff();
  } else {
    fanSpeed(duty);
  }

  Serial.printf("%.1f C -> fan %s\n", celsius, word);
}
