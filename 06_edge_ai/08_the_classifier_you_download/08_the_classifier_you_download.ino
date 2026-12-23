/*
  The Classifier You Download
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  SKELETON - this sketch is a placeholder for lesson 08 of chapter 6.
  It compiles, prints a title and does nothing else yet.

  What the finished sketch will do:
    - include the Arduino library that Edge Impulse Studio exports for the trained impulse
    - take one frame from the camera on the expansion board
    - feed that frame to the model
    - print the score of each label, together with the library's inference time

  The screen names, the generated header name and the real numbers are written
  into the page once the Edge Impulse deploy screen has been walked through.

  Camera : sits on the expansion board, no wiring - the extension library starts it
  Libraries : SunFounder Nano ESP32 Extension, and the Edge Impulse Arduino library once it exists
*/
#include <SunFounder_NanoESP32_Extension.h>

SNE_Ext ext;

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("The Classifier You Download");
  Serial.println("skeleton - the Edge Impulse library goes in here");
}

void loop() {
  delay(1000);
}
