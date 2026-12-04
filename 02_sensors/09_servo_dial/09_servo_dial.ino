/*
  Servo Dial
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - 9G servo (SG90) with its horn x1
    - 10 kohm NTC thermistor (103) x1
    - 10 kohm resistor x1
    - 100 nF capacitor x1 (across the servo's supply, optional but recommended)
    - Breadboard and jumper wires

  Wiring
    thermistor: 3V3 -> 10 kohm resistor -> A1 -> thermistor -> GND
    servo:      5V -> red (VCC)      GND -> brown or black      D10 -> orange or yellow (signal)

  Library
    ESP32Servo   (Tools -> Manage Libraries -> "ESP32Servo")

  What is new in this lesson
    - a servo is not a lamp: it reads a pulse train of 50 Hz and the WIDTH of the
      pulse is the position. 1.5 ms is the middle, 0.5 ms and 2.5 ms are the ends.
    - the library turns "give me 90 degrees" into that pulse, so the sketch works
      with an angle and the numbers stay readable
    - a sensor value becomes a POSITION: this is the same map() as the light bar,
      with 180 instead of 8 on the output side
    - a servo is a motor: it draws far more current than the 3.3 V regulator can
      give, so it lives on the 5 V pin and moves only when the reading actually
      changed

  The 100 nF capacitor goes between the servo's VCC and GND, as close to the servo
  as the breadboard allows: it absorbs the current spikes the motor makes when it
  starts, which otherwise show up as a reset of the board.

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

#include <ESP32Servo.h>

const uint8_t THERMISTOR_PIN = A1;
const uint8_t SERVO_PIN      = D10;

const float SERIES_RESISTOR     = 10000.0f;   // the fixed 10 kohm resistor
const float NOMINAL_RESISTANCE  = 10000.0f;   // thermistor value at 25 C
const float NOMINAL_TEMPERATURE = 25.0f;
const float B_COEFFICIENT       = 3950.0f;

const float TEMP_AT_ZERO  = 15.0f;    // needle at 0 degrees
const float TEMP_AT_FULL  = 35.0f;    // needle at 180 degrees
const uint8_t SAMPLES     = 4;        // readings averaged per update
const int ANGLE_STEP      = 2;        // move only if the angle changed this much

Servo dial;
int lastAngle = -1;

int readThermistor() {
  uint32_t sum = 0;
  for (uint8_t i = 0; i < SAMPLES; i++) {
    sum += analogRead(THERMISTOR_PIN);
    delay(2);
  }
  return sum / SAMPLES;
}

float readTemperature(int adcValue) {
  if (adcValue < 1) adcValue = 1;
  if (adcValue > 4094) adcValue = 4094;

  // the thermistor is the lower leg of the divider
  float resistance = SERIES_RESISTOR * (float)adcValue / (4095.0f - (float)adcValue);

  float temperature = resistance / NOMINAL_RESISTANCE;
  temperature = log(temperature);
  temperature /= B_COEFFICIENT;
  temperature += 1.0f / (NOMINAL_TEMPERATURE + 273.15f);
  temperature = 1.0f / temperature;
  return temperature - 273.15f;          // kelvin -> celsius
}

void setup() {
  Serial.begin(115200);
  delay(3000);                 // let the USB serial re-enumerate: setup() prints at once

  dial.attach(SERVO_PIN);

  Serial.println("Servo Dial - the needle follows the temperature");
  Serial.print("scale: ");
  Serial.print(TEMP_AT_ZERO, 1);
  Serial.print(" C at 0 deg, ");
  Serial.print(TEMP_AT_FULL, 1);
  Serial.println(" C at 180 deg");
}

void loop() {
  int adcValue = readThermistor();
  float celsius = readTemperature(adcValue);

  // work in tenths of a degree: map() only counts whole numbers
  int tenths = (int)(celsius * 10.0f);
  int angle = map(constrain(tenths, (int)(TEMP_AT_ZERO * 10), (int)(TEMP_AT_FULL * 10)),
                  (int)(TEMP_AT_ZERO * 10), (int)(TEMP_AT_FULL * 10), 0, 180);

  // A servo buzzes and twitches when it is ordered to a new angle every pass,
  // so it only moves when the needle would really move.
  if (lastAngle < 0 || abs(angle - lastAngle) >= ANGLE_STEP) {
    dial.write(angle);
    lastAngle = angle;
    Serial.printf("%.1f C  angle %d\n", celsius, angle);
  }

  delay(500);
}
