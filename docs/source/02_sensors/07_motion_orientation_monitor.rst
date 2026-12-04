.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _motion_orientation_monitor:

07 Motion & Orientation Monitor
===============================

*You will print the module's acceleration, its rotation and a plain word for how it is lying, all over
one cable.*

Every sensor before this one needed a breadboard and a resistor. This one is a **module that plugs into
the expansion board**: four wires in a ribbon cable carry power and one shared bus, and the module does
the rest. What comes back is not one number but six axes plus a compass, and the lesson is about reading
two of them as two different questions — *which way is it lying* and *is it moving*.

In this lesson, you will build:

* connect a module with a single four-pin cable, and know which pins it occupies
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

    *   - Arduino Nano ESP32 + Nano ESP32 Expansion Board
        - \-
    *   - :ref:`cpn_10_axis_imu`
        - \-

The module comes with its cable already attached: **SH1.0 4-pin, reversed, black, 20 cm, 28 AWG**. No
breadboard, no jumper wires, no resistor.

**Software Requirements**

Install **SunFounder_IMU** from **Tools > Manage Libraries**. :doc:`/get_start/libraries` lists every
library the course uses.

**Connecting the module**

The cable is the **same at both ends**: two four-pin SH1.0 plugs, no small end and no large one. Push
one plug into the module and the other into the **4-pin socket on the expansion board, right next to the
camera connector**. The plug housing is shaped, so it only goes in one way round; push it straight in
until it sits flush with the socket.

There is **no click** when it seats, so do not listen for one: look at the gap instead. A plug that is
half out leaves a visible gap and loses contact when the cable is moved, which is exactly the kind of
fault that comes and goes mid-lesson.

.. list-table::
    :widths: 22 22 56
    :header-rows: 1

    *   - Cable wire
        - Signal
        - What it reaches on the board
    *   - one
        - ``3V3``
        - the module's supply
    *   - one
        - ``GND``
        - shared ground
    *   - one
        - ``SDA``
        - ``D2`` — the data line of the I²C bus
    *   - one
        - ``SCL``
        - ``D3`` — the clock line of the same bus

.. note::

    **Two pins are now taken, and they are not the analog ones.** The socket is the board's **Qwiic**
    connector, wired to ``D2`` (SDA) and ``D3`` (SCL) — the same bus the camera uses to control its own
    sensor. ``A4`` and ``A5`` are a *different* I²C bus on this board, which is why a sketch that opens
    the wrong pair finds nothing: the scan runs, the module stays silent, and every chip reports itself
    missing.

    **The cable is 20 cm, and that matters for the experiment.** The accelerometer reports how **the
    module** lies, not how the board lies: hold the module in your hand and it answers about your hand.
    Lay the module down and it answers about the desk.

2. Code
-------

#. Open ``07_motion_orientation_monitor.ino`` (**File > Open**, folder
   ``02_sensors/07_motion_orientation_monitor``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud**.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, start the I²C bus on D2/D3,
                           imu.begin(); if it fails, print the hint and stop
                           print whether a calibration file was found
   loop      ->  once every 500 ms: imu.read()
             ->  motion sensor answering?  otherwise print a hint and return
             ->  print acceleration in g, rotation in deg/s, the movement verdict
             ->  print the orientation word computed from the acceleration

**Two sensors, two different questions.** The accelerometer measures acceleration, which on a module
lying still is simply gravity: one axis reads close to +1 g or −1 g, and *which* axis tells you how the
module is lying. The gyroscope measures rotation rate in degrees per second, which is zero when the
module is still:

.. code-block:: cpp

   Vector3f accel = inG(imu.get_accel());   // the library gives m/s^2
   Vector3f gyro  = imu.get_gyro();         // already deg/s
   float    speed = vectorLength(gyro);

**The unit is part of the interface.** ``get_accel()`` does not return g: the library multiplies
the raw value by 9.80665 and hands back **m/s²**, while ``get_gyro()`` is already in deg/s. The
sketch converts once, in one small helper, and every threshold in the file is then written for g:

.. code-block:: cpp

   Vector3f inG(Vector3f a) {
     const float GRAVITY = 9.80665f;
     a.x /= GRAVITY;
     a.y /= GRAVITY;
     a.z /= GRAVITY;
     return a;
   }

The constant is called ``GRAVITY`` and not ``G`` on purpose. The library's header contains
``#define G 9.80665f``, so a local variable named ``G`` is replaced by the number before the compiler
ever sees it, and the declaration turns into ``const float 9.80665f = 9.80665f;``. A macro does not
respect scope.

The unit mistake itself is invisible in the output: a threshold of 0.85 written for g but compared
against m/s² is satisfied by *every* value, so the orientation word would always answer ``flat, top
side up`` — and a module lying on its side would still print it.

**Turning the values into a word.** A module lying flat has its acceleration on the z axis, near
±1 g. One standing on an edge has it on x or y. Four cases and a fallback are enough:

.. code-block:: cpp

   String orientationText(float ax, float ay, float az) {
     if (fabs(az) > 0.85) return az > 0 ? "flat, top side up" : "flat, top side down";
     if (fabs(ax) > 0.85) return ax > 0 ? "on one edge (X)" : "on the other edge (X)";
     if (fabs(ay) > 0.85) return ay > 0 ? "on one edge (Y)" : "on the other edge (Y)";
     return "tilted";
   }

The threshold is 0.85 g rather than 1.0 g because real sensors are never exact, and because a module
lying on a slightly uneven desk is still "flat".

**Reading one sensor out of three, and checking the answer.** ``imu.read()`` reads the motion
sensor, the magnetometer *and* the barometer. This lesson only uses the motion sensor, so it calls that
one directly — a bus that is unwell then answers once instead of three times. The module's pointers are
public, which is what makes that possible:

.. code-block:: cpp

   bool readMotion() {
     if (imu.motion_sensor == nullptr) return false;
     return imu.motion_sensor->read();      // accel, gyro and temperature
   }

``read()`` returns a ``bool``, and a failed transaction leaves the previous values in place — so the
sketch checks the result before printing. It also stops hammering a bus that is down: the library
retries every transaction five times and prints a line per retry, which buries the readings in a real
fault. One report, then one attempt every five seconds:

.. code-block:: cpp

   if (!readMotion()) {
     busErrors++;
     busErrorStreak++;
     if (busErrorStreak == 1) {
       Serial.printf("[bus] no answer - retrying every %lu s until it recovers\n",
                     RETRY_PERIOD / 1000);
     }
     if (busErrorStreak % 3 == 0) busRecover();
     return;
   }

**A bus that is stuck gets unstuck, not just waited out.** A slave interrupted mid-byte can hold the
data line low, and then no transaction ever succeeds again. Nine clock pulses plus a STOP condition
make it let go, after which the bus is set up again:

.. code-block:: cpp

   void busRecover() {
     Wire.end();
     for (uint8_t i = 0; i < 9; i++) {      // let the slave finish its byte
       digitalWrite(I2C_SCL, LOW);  delayMicroseconds(5);
       digitalWrite(I2C_SCL, HIGH); delayMicroseconds(5);
     }
     ...                                    // STOP, then Wire.begin() and 100 kHz
   }

The sketch calls it every third consecutive failure, and prints ``[bus] recovered after N failed
attempts`` when the readings come back. If they never come back, the problem is the cable or the
supply, and the next section is the place to look.

**Nothing in this sketch is calibrated by hand.** The module's own library holds the defaults; if you
want the last few percent, run the calibration sketch that ships with the library, copy the numbers it
writes into ``calibration_data.h`` next to this sketch, and the sketch will pick them up on the next
build — the ``#if __has_include`` block at the top is what makes that optional.

.. literalinclude:: ../_code/02_sensors/07_motion_orientation_monitor/07_motion_orientation_monitor.ino
   :language: cpp
   :linenos:

**Expected result**

.. code-block:: text

   Motion & Orientation Monitor
   no calibration_data.h - the defaults are good enough for this lesson
   -----------------------------------------
   accel    x  +0.02  y  -0.01  z  +0.99  g
   gyro     x    +0.3  y    -0.2  z    +0.1  deg/s
   movement 0 deg/s -> still
   position: flat, top side up

The first two lines come from ``setup()``. Then a block every half second — and, if the bus ever
drops out, a single ``[bus]`` line instead of a screenful of retries: the three acceleration axes,
the three rotation rates, a verdict on movement, and one word for the orientation. The numbers are
illustrative — lay the module on its side and the ``+0.99`` moves from ``z`` to ``x`` or ``y``, and the
word changes with it.

3. Experiment
-------------

**Vary one thing at a time.** Change one value or one position, then watch the monitor.

.. list-table::
    :widths: 44 56
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - lay the module flat on the desk
        - one axis reads about ±1 g and the other two about 0, the word is ``flat, top side up``
    *   - stand it on its long edge
        - the 1 g moves to another axis and the word becomes ``on one edge (X)`` or ``(Y)``
    *   - turn it top side down
        - the same axis, the opposite sign, and the word says ``top side down``
    *   - hold it still in your hand and turn your chair slowly
        - the gyro shows the rotation while the accelerometer barely changes: the clearest demonstration that the two sensors answer different questions
    *   - ``SHAKE_LIMIT`` ``120.0`` → ``40.0``
        - a gentle knock now counts as ``being moved``
    *   - ``INTERVAL`` ``500`` → ``50``
        - twenty blocks per second, and the numbers become hard to read: a monitor does not need to be fast
    *   - unplug the cable while the sketch runs
        - the next reading prints ``the motion sensor does not answer``, and the sketch keeps trying instead of freezing

**Try it yourself.** No upload needed. Tilt the module slowly through 45° and watch the three
acceleration values: none of them reaches 1 g, all three are non-zero, and the word stays ``tilted``.
That is the honest answer — a single axis only carries the full 1 g when the module is exactly flat or
exactly on edge.

**Challenge.** Print an angle instead of a word: with the module tilted about the y axis, ``atan2(ax,
az)`` gives the tilt in radians. Convert it to degrees and watch it reach 90 when the module stands on
its edge.

4. Troubleshooting
------------------

**Three [Warning] lines appear, then nothing found on the bus**

* **Cause:** The library scanned the bus and found no chip at all — usually because the sketch opened the wrong pin pair, or because the cable is not seated. ``begin()`` returns ``true`` even then, so the warnings come from the library and the verdict from the sketch.
* **Solution:** Check the two pins first: this socket is ``D2``/``D3``, **not** ``A4``/``A5``. Then look at both plugs — this connector does not click, so a plug can look inserted while the contacts are not touching. Push each one in until the housing sits flush, and check that the board end is in the Qwiic socket beside the camera connector, not in the camera socket itself.

**Only one or two of the three [Warning] lines appear**

* **Cause:** The bus works and some chips answer, so the wiring and the pins are right — one sensor inside the module is not responding.
* **Solution:** Unplug and reseat the cable once. If the same warning persists, it is a module fault rather than a wiring one, and the module needs replacing.

**The monitor prints `[Error] Length error on register ... reads 0` in bursts**

* **Cause:** An I²C transaction failed. The library retries each one five times and prints a line per
  retry, so a fault buries the readings. Failures on several chips at once mean the *bus*, not a chip —
  usually a connector that is not quite seated, or supply wires running beside the signal wires.
* **Solution:** The sketch already fights back: it reports once, retries every five seconds instead of
  twice a second, and clocks the bus free on every third failure. If it keeps printing ``[bus] no answer``
  and never ``recovered``, the cable or the supply is the problem — reseat both ends, keep the ribbon away
  from the motor and pump wires, and check that the module's 3V3 stays steady while it fails.

**The orientation word is always flat, top side up**

* **Cause:** The acceleration is being compared with a threshold written for g while the library
  returns m/s² — then every value passes the first test.
* **Solution:** Keep the ``inG()`` conversion. As a quick check, a module lying flat prints about
  ``z +0.99``; if it prints ``z +9.8``, the conversion is missing.

* **Cause:** The reading sits right at the 0.85 g threshold.
* **Solution:** That is a property of a single threshold, not a bug: let the module settle on a flat surface, or raise the threshold slightly in ``orientationText()``.

**The values look plausible but drift over minutes**

* **Cause:** The module is not calibrated, and its gyroscope in particular integrates small errors.
* **Solution:** Run the library's calibration sketch, put the generated ``calibration_data.h`` next to the sketch, and upload again. The monitor prints ``calibration_data.h loaded`` when it is in use.

**The readings are wrong as soon as I add another sensor**

* **Cause:** Something else was put on ``D2`` or ``D3``, which this socket's bus occupies — and those two are also the camera's control pins.
* **Solution:** Move that sensor to ``A0`` to ``A3``. The Qwiic bus needs ``D2``/``D3`` to itself, and the camera needs them too whenever a camera lesson runs.

5. Summary
----------

* One four-pin cable and one library open a module that reports several measurements at once
* The accelerometer describes orientation, the gyroscope describes motion; the two answers are different and both are useful
* A threshold turns raw axes into a word — and the threshold must match the unit the library chose
* ``get_accel()`` returns m/s² while the thresholds are written in g; one helper keeps them honest
* The module's bus owns ``D2`` and ``D3``; ``A4``/``A5`` are a different I²C bus on this board
* A 20 cm cable means the numbers describe the *module*, wherever you point it

That is the end of the sensor chapter: every part of the kit that measures something has now been read
once. Next the board gets a face — the 2.4-inch TFT panel, where these readings stop being numbers in
the Serial Monitor and become gauges, charts and menus.
