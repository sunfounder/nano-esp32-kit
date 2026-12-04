/*
  RGB Color Mixer
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - RGB LED, common cathode x1
    - 220 ohm resistor x3
    - Breadboard and jumper wires

  Wiring (use the 3V3 and GND pins of the expansion board header)
    RGB LED common leg (the longest one) -> GND
    D3 -> 220 ohm -> red leg
    D5 -> 220 ohm -> green leg
    D6 -> 220 ohm -> blue leg

  An RGB LED is three LEDs in one package. By giving each colour its own PWM
  value we can mix almost any colour.

  If your LED is a common anode type, connect the common leg to 3V3 instead
  and change the values with 255 - value (see invertValue() below).

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

const uint8_t RED_PIN = D3;
const uint8_t GREEN_PIN = D5;
const uint8_t BLUE_PIN = D6;

const bool COMMON_ANODE = false;          // set to true for a common anode RGB LED

uint8_t invertValue(uint8_t value) {
  return COMMON_ANODE ? (255 - value) : value;
}

void setColor(uint8_t red, uint8_t green, uint8_t blue) {
  analogWrite(RED_PIN, invertValue(red));
  analogWrite(GREEN_PIN, invertValue(green));
  analogWrite(BLUE_PIN, invertValue(blue));
}

void showColor(const char *name, uint8_t red, uint8_t green, uint8_t blue) {
  setColor(red, green, blue);
  Serial.println(name);                   // after the switch, so the line matches the light
  delay(900);
}

void setup() {
  Serial.begin(115200);
  delay(1500);

  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);

  setColor(0, 0, 0);
  Serial.println("RGB Color Mixer");
}

void loop() {
  // The three primary colours
  showColor("Red", 255, 0, 0);
  showColor("Green", 0, 255, 0);
  showColor("Blue", 0, 0, 255);

  // Mixing two primaries gives a secondary colour
  showColor("Yellow  (red + green)", 255, 255, 0);
  showColor("Cyan    (green + blue)", 0, 255, 255);
  showColor("Magenta (red + blue)", 255, 0, 255);
  showColor("White   (all three)", 255, 255, 255);

  // A soft colour: half brightness orange
  showColor("Orange  (dimmed)", 255, 80, 0);

  // Fade the three channels with different speeds for a rainbow effect
  Serial.println("Rainbow");
  for (int i = 0; i < 256; i += 4) {
    setColor(255 - i, i, 128);
    delay(20);
  }
}
