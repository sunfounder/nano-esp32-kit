/*
  Hello Nano ESP32
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 (mounted on the expansion board)
    - No external wiring: this lesson uses the LEDs that are already on the board

  The Nano ESP32 has two LEDs you can program:
    - Yellow LED : LED_BUILTIN, which is D13
    - RGB LED    : LED_RED / LED_GREEN / LED_BLUE (these are on the board only,
                   they are not brought out to the headers)

  The RGB LED is active LOW, so writing LOW turns a colour ON.

  Board     : Arduino Nano ESP32
  Serial    : 115200 baud (USB)

  Note: some boards from the first production batch have the green and blue
  pins of the RGB LED swapped. If your colours look wrong, swap LED_GREEN
  and LED_BLUE in this sketch.
*/

const uint8_t yellowLed = LED_BUILTIN;   // D13

void setup() {
  Serial.begin(115200);
  delay(1500);                           // give the USB serial port time to come up

  pinMode(yellowLed, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_BLUE, OUTPUT);

  digitalWrite(LED_RED, HIGH);           // HIGH = off for the on-board RGB LED
  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(LED_BLUE, HIGH);

  Serial.println("Hello Nano ESP32!");
  Serial.print("The on-board yellow LED is on pin D");
  Serial.println(yellowLed);
  Serial.println("Watch the yellow LED and the RGB LED cycle through colours.");
}

void loop() {
  // Every step sets all four LEDs, then prints, then waits. So the line in the Serial
  // Monitor and the light on the board start together and last exactly half a second,
  // and each step can be read on its own without knowing what ran before it.

  digitalWrite(yellowLed, LOW);          // yellow LED: LOW = off
  digitalWrite(LED_RED,   LOW);          // RGB LED:    LOW = on
  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(LED_BLUE,  HIGH);
  Serial.println("Red");
  delay(500);

  digitalWrite(yellowLed, LOW);
  digitalWrite(LED_RED,   HIGH);
  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_BLUE,  HIGH);
  Serial.println("Green");
  delay(500);

  digitalWrite(yellowLed, LOW);
  digitalWrite(LED_RED,   HIGH);
  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(LED_BLUE,  LOW);
  Serial.println("Blue");
  delay(500);

  digitalWrite(yellowLed, HIGH);         // yellow LED: HIGH = on, and the RGB LED goes dark
  digitalWrite(LED_RED,   HIGH);
  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(LED_BLUE,  HIGH);
  Serial.println("Yellow LED only");
  delay(500);
}
