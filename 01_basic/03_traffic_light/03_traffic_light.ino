/*
  Traffic Light
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - LED (red, yellow, green) x1 each
    - 220 ohm resistor x3
    - Breadboard and jumper wires

  Wiring (the three cathodes share one GND pin of the expansion board header)
    D2 -> 220 ohm -> red LED    anode  (cathode -> GND)
    D3 -> 220 ohm -> yellow LED anode  (cathode -> GND)
    D4 -> 220 ohm -> green LED  anode  (cathode -> GND)

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

const uint8_t RED_LED = D2;
const uint8_t YELLOW_LED = D3;
const uint8_t GREEN_LED = D4;

const uint16_t RED_TIME = 3000;
const uint16_t GREEN_TIME = 3000;
const uint16_t YELLOW_TIME = 1000;

void allLedsOff() {
  digitalWrite(RED_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
}

void showPhase(const char *name, uint8_t pin, uint16_t duration) {
  allLedsOff();
  digitalWrite(pin, HIGH);
  Serial.println(name);
  delay(duration);
}

void setup() {
  Serial.begin(115200);
  delay(1500);

  pinMode(RED_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  allLedsOff();

  Serial.println("Traffic Light");
}

void loop() {
  showPhase("Stop  - red", RED_LED, RED_TIME);
  showPhase("Go    - green", GREEN_LED, GREEN_TIME);
  showPhase("Wait  - yellow", YELLOW_LED, YELLOW_TIME);
}
