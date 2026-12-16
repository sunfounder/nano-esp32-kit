/*
  arduino_secrets.h - your own network and your own Thing

  Fill in the four values and keep this file out of any public repository: the
  Device Key is a password for your board.

  Where the values come from:
    SECRET_SSID / SECRET_PASS   your 2.4 GHz Wi-Fi network
    DEVICE_LOGIN_NAME           app.arduino.cc -> IoT Cloud -> Devices -> your board
                                ("Device ID", a long string of letters and digits)
    DEVICE_KEY                  the same page, "Secret Key" (click to reveal)
    THING_ID                    IoT Cloud -> Things -> your Thing -> "Thing ID"
*/

#define SECRET_SSID "your-network"
#define SECRET_PASS "your-password"

#define DEVICE_LOGIN_NAME "your-device-id"
#define DEVICE_KEY "your-secret-key"
#define THING_ID "your-thing-id"
