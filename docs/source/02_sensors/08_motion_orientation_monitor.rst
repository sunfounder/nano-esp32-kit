.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

08 Motion & Orientation Monitor
===============================

*You will print the board's acceleration, rotation and a plain word for how it is
lying, all from one I2C module.*

In this lesson, you will build:

* read a multi-sensor module over I²C, with two wires and a library
* tell orientation from the accelerometer and movement from the gyroscope
* turn raw numbers into a sentence a person can read

1. Setup
--------

**What You Need**

.. list-table::
    :widths: 30 20
    :header-rows: 1

    *   - COMPONENT
        - PURCHASE LINK

    *   - Arduino Nano ESP32
        - \-
    *   - Nano ESP32 Expansion Board
        - \-
    *   - :ref:`cpn_wires`
        - \-
    *   - :ref:`cpn_10_axis_imu`
        - \-

**Software Requirements**

Install **SunFounder_IMU** from *Tools → Manage Libraries*. The module carries a
six-axis motion sensor, a barometer and a magnetometer; the library talks to all
three, but this lesson only uses the motion sensor.

**Wiring**

``VCC`` to ``3V3``, ``GND`` to ``GND``, ``SDA`` to ``A4`` and ``SCL`` to ``A5``.
Two signal wires are enough because I²C puts the clock and the data on a shared
bus, and every device on that bus has its own address.

2. Code
-------


Open the sketch of this lesson, ``nanoesp32code/02_sensors/08_motion_orientation_monitor/08_motion_orientation_monitor.ino``, and
upload it.
**Two sensors, two different questions.** The accelerometer measures acceleration,
which on a still board is simply gravity — one axis reads close to +1 g or -1 g,
and which axis that is tells you how the board lies. The gyroscope measures rotation
rate in degrees per second, which is zero when the board is still:

**Turning the raw values into a sentence.** A flat board has its acceleration on
the z axis, near ±1 g. A board standing on an edge has it on x or y. Four cases and
a fallback are enough for a readable answer:

The threshold is 0.85 g rather than 1.0 g because real sensors are never exact, and
because a board lying on a slightly uneven desk is still "flat".

**Reading on a rhythm, not as fast as possible.** One read every 500 ms is plenty
for a monitor, and it keeps the Serial Monitor readable:

The sketch also checks ``imu.is_motion_sensor_found()`` after ``begin()``. A module
that is not answering should say so once, not print nonsense forever.

The sketch of this lesson is listed below in full. Read it top to bottom once, then
come back to the experiment.

.. literalinclude:: ../_code/02_sensors/08_motion_orientation_monitor/08_motion_orientation_monitor.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.** One value at a time, then upload again.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - wave the board gently
        - the axes change in the Serial Monitor: it is an accelerometer, not a compass
    *   - lay the board flat and leave it
        - one axis settles near 1 g and the other two near zero
    *   - ``SHAKE_LIMIT`` ``120.0`` → ``40.0``
        - a small knock now counts as being moved
    *   - shake it hard and stop
        - the message latches for a moment: the sketch keeps the last event, not the instantaneous value


.. list-table::
    :widths: 40 60
    :header-rows: 1

    *   - Try this
        - What to watch for
    *   - lay the board flat on the desk
        - one axis reads about ±1 g, the other two about 0, the word is "flat"
    *   - stand it on its long edge
        - the 1 g moves to another axis, and the word changes to "on one edge"
    *   - shake it gently
        - the gyro values jump, ``movement`` crosses the threshold and says "being
          moved"
    *   - turn it slowly about a vertical axis
        - the gyro shows the rotation while the accelerometer barely moves — the
          clearest demonstration of why the two sensors are different

**Challenge.** Print an angle instead of a word: with the board tilted about the y
axis, ``atan2(ax, az)`` gives the tilt in radians. Convert it to degrees and watch
it reach 90 when the board stands on its edge.

4. Troubleshooting
------------------

**The Serial Monitor prints** ``the IMU does not answer``.
 * *Cause:* the I²C wires are swapped, or the module is not powered.
 * *Solution:* check ``SDA`` on ``A4``, ``SCL`` on ``A5``, ``VCC`` on ``3V3``.

**The reading is there but the values are nonsense.**
 * *Cause:* the module was never calibrated, or it is a different module than the
   library expects.
 * *Solution:* run the calibration sketch that ships with the library and place the
   generated ``calibration_data.h`` next to the sketch; the lesson picks it up
   automatically. Without the file the defaults still work well enough for this
   lesson.

**The orientation word flickers between "flat" and "tilted" while the board sits still.**
 * *Cause:* the readings sit right at the 0.85 g threshold.
 * *Solution:* that is a property of a single threshold, not a bug: hold the board
   still, or raise the threshold slightly in ``orientationText()``.

5. Summary
----------

* Two wires and one library open up a module that reports several measurements.
* The accelerometer describes orientation, the gyroscope describes motion; the two
  answers are different, and both are useful.
* Raw numbers become teachable once a small function turns them into words.

That is the end of the sensor chapter: every part of the kit that measures something has
now been read once. Next the board gets a face — the 2.4-inch TFT panel, where these
readings stop being numbers in the Serial Monitor and become gauges, charts and menus.
