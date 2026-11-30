/*
  thingProperties.h - the two cloud variables of the Arduino Cloud Dashboard

  The Arduino Cloud web editor normally generates this file. It is written out
  by hand here so that the whole lesson can live in this folder. The three
  values that identify your own Thing come from arduino_secrets.h.
*/

#include <ArduinoIoTCloud.h>
#include <Arduino_ConnectionHandler.h>

#include "arduino_secrets.h"

// the callback that the sketch implements
void onLedChange();

// the two variables that appear in the dashboard
bool led;      // Read & Write: the dashboard switch
int  light;    // Read Only:    the light sensor of the board

void initProperties() {
  ArduinoCloud.addProperty(led, Permission::Write).onUpdate(onLedChange);
  ArduinoCloud.addProperty(light, Permission::Read).publishOnChange(20);

  ArduinoCloud.setBoardId(DEVICE_LOGIN_NAME);
  ArduinoCloud.setSecretDeviceKey(DEVICE_KEY);
  ArduinoCloud.setThingId(THING_ID);
}

// the Nano ESP32 talks to the cloud over Wi-Fi
WiFiConnectionHandler ArduinoIoTPreferredConnection(SECRET_SSID, SECRET_PASS);
