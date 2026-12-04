.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

Chapter 2: Sensors & Smart Devices
==================================

In this chapter, you'll turn sensor readings into smart devices. Every lesson is the same shape: a
sensor produces a number, one threshold turns the number into a decision, and an output acts on it —
an LED, a buzzer, a pump, a fan, a bar of eight LEDs, a servo. Along the way the sensors get harder:
temperature and humidity, passive infrared motion, ultrasonic distance, capacitive soil moisture, a
thermistor, a phototransistor, and an inertial measurement unit (IMU) that reports how a module is
lying and how it is moving.

By the end of this chapter, you will be able to:

* Read temperature, humidity, light, motion, distance, and soil moisture
* Use threshold logic to automate a response — an alarm, a parking aid, watering, a fan speed, a light
  bar and a dial
* Drive a motor and a servo, and know which pin state means "off"
* Read orientation and motion data from the IMU
* Combine sensing, decision, and action into a complete smart device

.. toctree::
   :maxdepth: 1

   01_temp_humidity_monitor
   02_motion_alarm
   03_parking_assistant
   04_soil_moisture_monitor
   05_smart_plant_watering
   06_smart_fan
   07_motion_orientation_monitor
   08_light_bar
   09_servo_dial
