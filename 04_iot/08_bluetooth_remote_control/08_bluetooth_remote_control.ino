/*
  Bluetooth Remote Control
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 + expansion board
    - LED (red) x1
    - 220 ohm resistor x1
    - Breadboard and jumper wires
    - A phone with a BLE app (for example nRF Connect)

  Library
    ArduinoBLE (Library Manager: search for "ArduinoBLE", or
      arduino-cli lib install ArduinoBLE)
    Do not add the ESP32 core's own "BLE" library to the same sketch - both
    define a class called BLEDevice and the compiler then reports
    "redefinition of class BLEDevice".

  Wiring (use the 3V3 and GND pins of the expansion board header)
    D2 -> 220 ohm resistor -> LED anode (cathode -> GND)

  The board announces itself as "NanoESP32-LED" and offers the service of a
  Bluetooth serial port (the "Nordic UART" service), so any BLE app can drive
  the LED - no app of our own is needed.

  How to drive it from the phone:
    1. open the BLE app and scan, then connect to "NanoESP32-LED"
    2. find the service 6E400001-B5A3-F393-E0A9-E50E24DCCA9E
    3. write (UTF-8 text) to 6E400002-... one of these words:
         on      switch the LED on
         off     switch the LED off
         toggle  flip the current state
    4. subscribe to 6E400003-... to receive "led on" / "led off"

  The same three words can be typed into the Serial Monitor, which is handy
  while there is no phone around.

  Board  : Arduino Nano ESP32
  Serial : 115200 baud
*/

#include <ArduinoBLE.h>

const uint8_t LED_PIN = D2;
const char *DEVICE_NAME = "NanoESP32-LED";

BLEService ledService("6E400001-B5A3-F393-E0A9-E50E24DCCA9E");
BLEStringCharacteristic rxCharacteristic("6E400002-B5A3-F393-E0A9-E50E24DCCA9E",
                                         BLEWrite | BLEWriteWithoutResponse, 20);
BLEStringCharacteristic txCharacteristic("6E400003-B5A3-F393-E0A9-E50E24DCCA9E",
                                         BLERead | BLENotify, 20);

bool ledOn = false;

void applyLed() {
  digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
}

void reportState() {
  Serial.print("LED is now ");
  Serial.println(ledOn ? "on" : "off");

  if (txCharacteristic.subscribed()) {
    txCharacteristic.writeValue(ledOn ? "led on" : "led off");
  }
}

// run the "on" / "off" / "toggle" command, from Bluetooth or from the serial port
void handleCommand(String command) {
  command.trim();
  command.toLowerCase();

  if (command == "on") {
    ledOn = true;
  } else if (command == "off") {
    ledOn = false;
  } else if (command == "toggle") {
    ledOn = !ledOn;
  } else {
    Serial.println("unknown command - use on, off or toggle");
    return;
  }
  applyLed();
  reportState();
}

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate: setup() prints at once
  pinMode(LED_PIN, OUTPUT);
  applyLed();

  Serial.println("Bluetooth Remote Control");

  if (!BLE.begin()) {
    Serial.println("could not start Bluetooth - check that ArduinoBLE is installed");
    return;
  }

  BLE.setLocalName(DEVICE_NAME);
  BLE.setDeviceName(DEVICE_NAME);
  BLE.setAdvertisedService(ledService);

  ledService.addCharacteristic(rxCharacteristic);
  ledService.addCharacteristic(txCharacteristic);
  BLE.addService(ledService);

  rxCharacteristic.writeValue("");
  txCharacteristic.writeValue(ledOn ? "led on" : "led off");

  BLE.advertise();
  Serial.print("advertising as ");
  Serial.println(DEVICE_NAME);
  Serial.println("connect with a BLE app, or type on / off / toggle here");
}

void loop() {
  BLEDevice central = BLE.central();

  if (central) {
    Serial.print("a phone connected: ");
    Serial.println(central.address());

    while (central.connected()) {
      if (rxCharacteristic.written()) {
        Serial.print("Bluetooth command: ");
        Serial.println(rxCharacteristic.value());
        handleCommand(rxCharacteristic.value());
      }
      if (Serial.available() > 0) {
        handleCommand(Serial.readStringUntil('\n'));
      }
      delay(20);
    }
    Serial.println("the phone disconnected - advertising again");
  }

  if (Serial.available() > 0) {
    handleCommand(Serial.readStringUntil('\n'));
  }
  delay(50);
}
