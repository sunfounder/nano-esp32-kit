/*
  Thermistor
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - 10 kohm NTC thermistor (103) x1
    - 10 kohm resistor x1
    - Breadboard and jumper wires

  Wiring (use the 3V3 and GND pins of the expansion board header)
    3V3 -> 10 kohm resistor -> A0 -> thermistor -> GND

  New idea in this lesson: an NTC thermistor changes its resistance with
  temperature, so the voltage on A0 does not change linearly. The sketch first
  works out the resistance of the thermistor, and then converts it into a
  temperature with the Beta (B) equation.

  A thermistor only gives a rough temperature: hold it between your fingers and
  the reading should climb towards body temperature.

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

const uint8_t THERMISTOR_PIN = A0;

const int ADC_MAX = 4095;

const float SERIES_RESISTOR = 10000.0f;   // the fixed 10 kohm resistor
const float NOMINAL_RESISTANCE = 10000.0f;  // thermistor value at 25 C
const float NOMINAL_TEMPERATURE = 25.0f;    // C
const float B_COEFFICIENT = 3950.0f;        // check your thermistor datasheet

void setup() {
  Serial.begin(115200);
  delay(1500);

  analogReadResolution(12);

  Serial.println("Thermistor");
  Serial.println("Squeeze the thermistor between your fingers to see the value rise.");
}

void loop() {
  int adcValue = analogRead(THERMISTOR_PIN);

  // Keep the maths away from the two extremes (0 would divide by zero).
  if (adcValue < 1) adcValue = 1;
  if (adcValue > ADC_MAX - 1) adcValue = ADC_MAX - 1;

  // Voltage divider: the thermistor is the lower leg.
  float resistance = SERIES_RESISTOR * (float)adcValue / (ADC_MAX - (float)adcValue);

  // Beta equation
  float temperature = resistance / NOMINAL_RESISTANCE;
  temperature = log(temperature);
  temperature /= B_COEFFICIENT;
  temperature += 1.0f / (NOMINAL_TEMPERATURE + 273.15f);
  temperature = 1.0f / temperature;
  temperature -= 273.15f;                 // Kelvin -> Celsius

  float fahrenheit = temperature * 9.0f / 5.0f + 32.0f;

  Serial.print("ADC: ");
  Serial.print(adcValue);
  Serial.print("   Resistance: ");
  Serial.print(resistance, 0);
  Serial.print(" ohm   Temperature: ");
  Serial.print(temperature, 1);
  Serial.print(" C / ");
  Serial.print(fahrenheit, 1);
  Serial.println(" F");

  delay(500);
}
