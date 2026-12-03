/*
  Soil Moisture Monitor
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - Capacitive soil moisture sensor v1.2 x1
    - LED (red) x1
    - 220 ohm resistor x1
    - Breadboard and jumper wires

  Wiring (use the 3V3 and GND pins of the expansion board header)
    Soil sensor: red -> 3V3, black -> GND, yellow (AOUT) -> A3
    D2 -> 220 ohm resistor -> LED anode (cathode -> GND)

  The board is a capacitive probe: two copper areas inside the blade form a
  capacitor with the soil as dielectric, and a 555 timer turns its capacitance
  into a voltage. Water raises that capacitance, so WET SOIL GIVES THE LARGER
  NUMBER - the opposite of the two-prong resistive probes you may have seen.
  There are no exposed electrodes, so nothing corrodes while it is powered.

  DRY_RAW and WET_RAW are the raw readings of your own probe: hold the blade in
  dry air, then in a glass of water, read the "raw =" numbers on the Serial
  Monitor and put them into the two constants.

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

const uint8_t SOIL_PIN = A3;
const uint8_t LED_PIN  = D2;

// raw readings of the probe, to be filled in from a quick calibration
const int DRY_RAW = 2200;      // blade in dry air
const int WET_RAW = 3200;      // blade in a glass of water

const int DRY_ALARM  = 40;     // percent, below this the LED warns
const int HYSTERESIS = 5;      // percent of dead band above DRY_ALARM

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

  int moisture = map(raw, DRY_RAW, WET_RAW, 0, 100);
  moisture = constrain(moisture, 0, 100);

  if (!warning && moisture < DRY_ALARM) {
    warning = true;
  } else if (warning && moisture > DRY_ALARM + HYSTERESIS) {
    warning = false;
  }
  digitalWrite(LED_PIN, warning ? HIGH : LOW);

  Serial.print("raw = ");
  Serial.print(raw);
  Serial.print("   moisture = ");
  Serial.print(moisture);
  Serial.print(" %   soil ");
  Serial.println(warning ? "too dry - water me" : "ok");

  delay(1000);
}
