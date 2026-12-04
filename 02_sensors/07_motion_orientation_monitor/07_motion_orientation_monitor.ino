/*
  Motion & Orientation Monitor
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components : 10-axis IMU x1 (SH3001 six-axis + SPL06-001 + QMC6310)
  Library    : SunFounder_IMU   (Library Manager: "SunFounder_IMU")
  Wiring     : no breadboard - the supplied SH1.0 4-pin cable goes from the
               module into the Qwiic socket beside the camera connector. That
               socket carries 3V3, GND, SDA on D2 and SCL on D3 - the same bus
               the camera uses for its own control interface.

  What this lesson teaches
    - one I2C module can deliver several measurements at once
    - an accelerometer tells you how the board lies, a gyroscope tells you how it
      moves; together they answer "flat, on its side, tilted, being moved"
    - the compass and the barometer of this module are not printed here - see the
      note at the bottom of loop() if a project needs them

  Optional: the library ships a calibration sketch. Run it, copy the numbers into
  a file called calibration_data.h next to this sketch, and it is picked up here.

  Serial : 115200 baud
*/

#include <Wire.h>
#include "SunFounder_IMU.hpp"

// the bus pins of the Qwiic socket, as the expansion board wires them
const uint8_t I2C_SDA = D2;
const uint8_t I2C_SCL = D3;

const unsigned long INTERVAL = 500;    // ms between two readings
const float SHAKE_LIMIT = 120.0;       // deg/s that counts as "being moved"

// optional calibration, written by the library's calibration sketch
#if __has_include("calibration_data.h")
  #include "calibration_data.h"
  #define HAVE_CALIBRATION 1
#else
  #define HAVE_CALIBRATION 0
#endif

SunFounder_IMU imu(&Wire);
unsigned long lastRead = 0;

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate: setup() prints at once
  Serial.println("Motion & Orientation Monitor");

  Wire.begin(I2C_SDA, I2C_SCL);

  // begin() scans the bus and prints a warning for every chip it cannot find,
  // but it still returns true in that case - so ask what was actually found.
  imu.begin();
  if (!imu.is_motion_sensor_found()) {
    Serial.println("nothing found on the bus - is the cable in the Qwiic socket?");
    Serial.println("D2 is SDA and D3 is SCL on that socket; A4/A5 are a different bus");
    return;
  }

#if HAVE_CALIBRATION
  imu.set_accel_bias(ACCEL_BIAS);
  imu.set_accel_scale(ACCEL_SCALE);
  imu.set_gyro_bias(GYRO_BIAS);
  imu.set_gyro_scale(GYRO_SCALE);
  imu.set_magnetometer_bias(MAG_BIAS);
  imu.set_magnetometer_scale(MAG_SCALE);
  Serial.println("calibration_data.h loaded");
#else
  Serial.println("no calibration_data.h - the defaults are good enough for this lesson");
#endif
}

void loop() {
  if (millis() - lastRead < INTERVAL) return;
  lastRead = millis();

  imu.read();
  if (!imu.is_motion_sensor_found()) {
    Serial.println("the motion sensor does not answer");
    return;
  }

  Vector3f accel = imu.get_accel();      // in g
  Vector3f gyro  = imu.get_gyro();       // in deg/s
  float    speed = vectorLength(gyro);

  Serial.println("-----------------------------------------");
  Serial.printf("accel    x %+6.2f  y %+6.2f  z %+6.2f  g\n", accel.x, accel.y, accel.z);
  Serial.printf("gyro     x %+6.1f  y %+6.1f  z %+6.1f  deg/s\n", gyro.x, gyro.y, gyro.z);
  Serial.printf("movement %.0f deg/s -> %s\n", speed, speed > SHAKE_LIMIT ? "being moved" : "still");
  Serial.printf("position: %s\n", orientationText(accel.x, accel.y, accel.z).c_str());

  // Not printed, but there when a project needs them:
  //   imu.get_magnetometer()  imu.get_azimuth()      compass
  //   imu.get_temperature()   imu.get_pressure()     barometer
  //   imu.get_altitude()
}

// ------------------------------------------------------------------ helpers

// A flat module has its acceleration on one axis, near +1 g or -1 g. Which axis
// carries it tells you how the board lies, which is all this function needs.
String orientationText(float ax, float ay, float az) {
  if (fabs(az) > 0.85) return az > 0 ? "flat, top side up" : "flat, top side down";
  if (fabs(ax) > 0.85) return ax > 0 ? "on one edge (X)" : "on the other edge (X)";
  if (fabs(ay) > 0.85) return ay > 0 ? "on one edge (Y)" : "on the other edge (Y)";
  return "tilted";
}

float vectorLength(Vector3f v) {
  return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}
