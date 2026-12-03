/*
  Joystick
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 on the expansion board
    - joystick module with its cap

  Wiring
    VCC -> 3V3     GND -> GND
    VRx -> A4      VRy -> A5      SW -> D5
    (A0 and A1 belong to the display from chapter 3 on; A4 and A5 are ADC2,
     which is why nothing in this chapter uses Wi-Fi)

  What this lesson teaches
    - a joystick is two potentiometers and one button in the same package
    - neither axis rests exactly at 2048, so each gets its own centre and a dead zone
    - one reading tells you direction; the button tells you "yes"

  Serial : 115200 baud
*/

const uint8_t PIN_X  = A4;   // A0/A1 carry the panel
const uint8_t PIN_Y  = A5;
const uint8_t PIN_SW = D5;

// Each potentiometer has its own offset, so each axis gets its own centre.
// Let the stick rest and read the two numbers in the Serial Monitor, then
// type the values you see in here.
const int CENTRE_X = 2048;
const int CENTRE_Y = 2048;
const int DEAD_ZONE = 400;      // how far from its own centre still counts as "rest"

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate
  Serial.println("Joystick");

  pinMode(PIN_SW, INPUT_PULLUP);   // the module shorts SW to GND when pressed
  Serial.println("move the stick, then press it down");
}

void loop() {
  int x = analogRead(PIN_X);       // 0 .. 4095
  int y = analogRead(PIN_Y);
  bool pressed = digitalRead(PIN_SW) == LOW;

  // One word for the whole stick: the axis that moved furthest wins.
  int dx = x - CENTRE_X;
  int dy = y - CENTRE_Y;
  const char *direction = "centre";
  if (abs(dx) >= abs(dy)) {
    if (dx < -DEAD_ZONE)      direction = "left";
    else if (dx > DEAD_ZONE)  direction = "right";
  } else {
    if (dy < -DEAD_ZONE)      direction = "up";
    else if (dy > DEAD_ZONE)  direction = "down";
  }

  Serial.printf("x %4d  y %4d  %-7s %s\n", x, y, direction,
                pressed ? "PRESSED" : "");

  delay(200);
}
