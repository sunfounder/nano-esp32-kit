/*
  Light Sensor
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - Photoresistor (5516) x1
    - 10 kohm resistor x1
    - Breadboard and jumper wires

  Wiring (use the 3V3 and GND pins of the expansion board header)
    3V3 -> one leg of the photoresistor
    other leg of the photoresistor -> A0 -> 10 kohm resistor -> GND

  The photoresistor and the 10 kohm resistor form a voltage divider, so the
  voltage on A0 changes with the light level. Cover the photoresistor with your
  hand and watch the number go down.

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

const uint8_t LIGHT_PIN = A0;

const int ADC_MAX = 4095;                 // 12-bit ADC
const float REFERENCE_VOLTAGE = 3.3f;     // the ADC measures 0 - 3.3 V

void setup() {
  Serial.begin(115200);
  delay(1500);

  analogReadResolution(12);

  Serial.println("Light Sensor");
  Serial.println("Cover the photoresistor and watch the readings change.");
}

void loop() {
  int adcValue = analogRead(LIGHT_PIN);
  float voltage = adcValue * REFERENCE_VOLTAGE / ADC_MAX;
  int percent = map(adcValue, 0, ADC_MAX, 0, 100);

  Serial.print("ADC: ");
  Serial.print(adcValue);
  Serial.print("   Voltage: ");
  Serial.print(voltage, 2);
  Serial.print(" V   Light: ");
  Serial.print(percent);
  Serial.println(" %");

  delay(300);
}
