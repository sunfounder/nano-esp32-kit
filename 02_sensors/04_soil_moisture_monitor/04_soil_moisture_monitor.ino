/*
  Soil Moisture Monitor
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - Soil moisture sensor x1
    - LED (red) x1
    - 220 ohm resistor x1
    - Breadboard and jumper wires

  Wiring (use the 3V3 and GND pins of the expansion board header)
    Soil sensor: VCC -> 3V3, GND -> GND, AO (analog out) -> A0
    D2 -> 220 ohm resistor -> LED anode (cathode -> GND)

  The probe measures how well the soil conducts: the wetter the soil, the lower
  the resistance between its two prongs, and the lower the voltage on AO.
  DRY_LEVEL and WET_LEVEL are the raw readings of your own probe - insert it in
  dry soil and in freshly watered soil, read the "raw =" numbers on the Serial
  Monitor and put them into the two constants. DRY_LEVEL must be the larger one;
  if your module behaves the other way round, simply swap the two values.

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

const uint8_t SOIL_PIN = A3;
const uint8_t LED_PIN  = D2;

// raw readings of the probe, to be filled in from a quick calibration
const int DRY_LEVEL = 3200;    // probe in dry air / dry soil
const int WET_LEVEL = 1200;    // probe in a glass of water

const int HYSTERESIS = 3;      // percent, stops the LED flickering at the threshold
const int DRY_ALARM  = 40;     // percent, below this the LED warns

bool warning = false;

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate: setup() prints at once
  pinMode(LED_PIN, OUTPUT);

  Serial.println("Soil Moisture Monitor");
  Serial.println("raw = ADC reading, moisture = 0% (dry) .. 100% (wet)");
}

void loop() {
  int raw = analogRead(SOIL_PIN);

  int moisture = map(raw, DRY_LEVEL, WET_LEVEL, 0, 100);
  moisture = constrain(moisture, 0, 100);

  if (!warning && moisture < DRY_ALARM) {
    warning = true;
  } else if (warning && moisture > DRY_ALARM + 5 + HYSTERESIS / 20) {
    warning = false;
  }
  digitalWrite(LED_PIN, warning ? HIGH : LOW);

  Serial.print("raw = ");
  Serial.print(raw);
  Serial.print("   moisture = ");
  Serial.print(moisture);
  Serial.print(" %   soil ");
  Serial.println(warning ? "too dry - water me" : "ok");

  delay(500);
}
