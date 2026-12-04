/*
  Motion & Orientation Monitor
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components : 10-axis IMU x1 (SH3001 six-axis + SPL06-001 + QMC6310)
  Library    : SunFounder_IMU   (Library Manager: "SunFounder_IMU")
  Wiring     : no breadboard - the supplied SH1.0 4-pin cable goes from the
               module into the Qwiic socket beside the camera connector. That
               socket carries 3V3, GND, SDA on D2 and SCL on D3 - the same bus
               the camera uses for its own control interface.

  Units: get_accel() returns m/s^2 - the library multiplies the raw value by
  9.80665 - so the sketch divides it back to g before printing or comparing.
  get_gyro() is already in deg/s.

  What this lesson teaches
    - one I2C module can deliver several measurements at once
    - a library's units are part of its interface: this one converts the
      accelerometer to m/s^2, and every threshold has to be written for that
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

const unsigned long INTERVAL = 500;       // ms between two readings
const unsigned long RETRY_PERIOD = 5000;   // ms between attempts once the bus fails
const float SHAKE_LIMIT = 120.0;           // deg/s that counts as "being moved"

uint16_t busErrors = 0;        // failed transactions since power-up
uint8_t  busErrorStreak = 0;   // consecutive failures, drives the backoff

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
  const unsigned long period = busErrorStreak ? RETRY_PERIOD : INTERVAL;
  if (millis() - lastRead < period) return;
  lastRead = millis();

  // The library prints one line per retry, five times per register, so a dead
  // bus buries the readings. Report once, then retry slowly and try to unstick
  // the bus instead of hammering it.
  if (!readMotion()) {
    busErrors++;
    busErrorStreak++;
    if (busErrorStreak == 1) {
      Serial.println();
      Serial.printf("[bus] no answer - retrying every %lu s until it recovers\n",
                    RETRY_PERIOD / 1000);
    }
    if (busErrorStreak % 3 == 0) busRecover();
    return;
  }
  if (busErrorStreak) {
    Serial.printf("[bus] recovered after %u failed attempts (%u in total)\n",
                  busErrorStreak, busErrors);
    busErrorStreak = 0;
  }
  Vector3f accel = inG(imu.get_accel());   // the library gives m/s^2
  Vector3f gyro  = imu.get_gyro();         // already deg/s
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

// imu.read() reads the motion sensor, the magnetometer and the barometer. This
// lesson needs only the motion sensor, and a failing bus answers three times
// slower than it has to - so it is read on its own.
bool readMotion() {
  if (imu.motion_sensor == nullptr) return false;
  return imu.motion_sensor->read();      // accel, gyro and temperature
}

// A slave can be left mid-byte holding SDA low, and then every transaction
// fails until it is clocked out. Nine clock pulses plus a STOP release it.
void busRecover() {
  Wire.end();
  pinMode(I2C_SCL, OUTPUT);
  pinMode(I2C_SDA, INPUT_PULLUP);
  for (uint8_t i = 0; i < 9; i++) {
    digitalWrite(I2C_SCL, LOW);
    delayMicroseconds(5);
    digitalWrite(I2C_SCL, HIGH);
    delayMicroseconds(5);
  }
  pinMode(I2C_SDA, OUTPUT);              // STOP: SDA low, SCL high, SDA high
  digitalWrite(I2C_SDA, LOW);
  delayMicroseconds(5);
  digitalWrite(I2C_SCL, HIGH);
  delayMicroseconds(5);
  digitalWrite(I2C_SDA, HIGH);
  delayMicroseconds(5);
  Wire.begin(I2C_SDA, I2C_SCL);
  Wire.setClock(100000);
}

// The library returns acceleration in m/s^2 (it multiplies by 9.80665). Every
// threshold in this sketch is written for g, so convert once, here.
//
// The constant is called GRAVITY and not G on purpose: the library header does
// "#define G 9.80665f", so a local variable named G is replaced by the number
// during preprocessing and the declaration stops compiling.
Vector3f inG(Vector3f a) {
  const float GRAVITY = 9.80665f;
  a.x /= GRAVITY;
  a.y /= GRAVITY;
  a.z /= GRAVITY;
  return a;
}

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
