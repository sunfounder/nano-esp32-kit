.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _servo_dial:

09 Servo Dial
=============

*You will turn the temperature into a needle position — a dial you can read from across the room.*

A servo is not a lamp. It does not take a brightness, it takes a **position**, and it holds that
position against your hand. The trick is a pulse train of 50 Hz whose **width** is the angle, and the
library hides that behind one call. The reading from a thermistor becomes a number of degrees, and
that number becomes an angle.

In this lesson, you will build:

* drive a servo with the ESP32Servo library
* turn a temperature into an angle with ``map()`` again, this time with 180 on the output side
* keep a motor from browning out the board
* stop a servo from twitching by moving it only when the reading really changed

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
    *   - :ref:`cpn_breadboard`
        - \-
    *   - :ref:`cpn_wires`
        - \-
    *   - :ref:`cpn_resistor`
        - \-
    *   - :ref:`cpn_thermistor`
        - \-
    *   - :ref:`cpn_servo`
        - \-

The **9G servo** with its horn, the **10 kohm NTC thermistor** and a 10 kohm resistor. The kit also
contains a **100 nF** capacitor, which goes across the servo's supply — the strip's noise problem and
the servo's current spikes are the same problem.

**Software Requirements**

Install **ESP32Servo** from **Tools > Manage Libraries**. :doc:`/get_start/libraries` lists every
library the course uses.

**Wiring**

The thermistor is the lower leg of a divider, exactly as in the thermistor project of chapter 1. The
servo has three wires and they carry **two** supplies: the signal from the board, the current from the
5 V rail.

.. list-table::
    :widths: 26 30 44
    :header-rows: 1

    *   - From
        - To
        - Note
    *   - ``3V3``
        - 10 kohm resistor, first leg
        - the fixed leg of the divider, on top
    *   - other leg of the resistor
        - ``A1`` **and** the thermistor
        - all three in the same row
    *   - other leg of the thermistor
        - a ``GND`` socket
        - no polarity on a thermistor
    *   - ``5V``
        - servo, **red** wire
        - the motor's supply — never ``3V3``
    *   - a ``GND`` socket
        - servo, **brown** or **black** wire
        - shared ground, or the pulse has no reference
    *   - ``D10``
        - servo, **orange** or **yellow** wire
        - the control pulse

.. image:: /img/wiring/wiring_servo_dial.png
    :width: 100%
    :align: center
    :alt: Breadboard with a thermistor divider on A1 and a 9G servo on 5V, GND and D10

.. note::

    **Wire colours are not a standard.** Nearly every 9G servo uses red for supply, brown or black
    for ground and orange or yellow for signal, but check a data sheet if yours differs. Reversing
    supply and ground destroys the servo immediately; the signal wire is the only one that tolerates
    a mistake.

    **Why 5 V.** A 9G servo draws a few hundred milliamps when it starts and stalls near 700 mA holding
    a load. The board's 3.3 V regulator cannot supply that, and a servo on ``3V3`` browns out the
    ESP32 — which looks like random resets, not like a servo problem. The ``5V`` pin comes straight
    from USB and can.

2. Code
-------

#. Open ``09_servo_dial.ino`` (**File > Open**, folder ``02_sensors/09_servo_dial``).
#. Fit the horn on the servo **before** the first upload, so the sweep has something to point with.
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud** and warm the thermistor with your fingers.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

**Expected result**

.. code-block:: text

   Servo Dial - the needle follows the temperature
   scale: 15.0 C at 0 deg, 35.0 C at 180 deg
   24.8 C  angle 88
   25.4 C  angle 94
   28.9 C  angle 125

The prompt lines come from ``setup()``. After that one line only when the needle moves by at least two
degrees: the temperature, then the angle. Hold the thermistor between your fingers and the needle
climbs; let it go and it walks back down. The numbers are illustrative — your room is probably not
24.8 °C, and the two calibration points are a choice, not a fact.

.. literalinclude:: ../_code/02_sensors/09_servo_dial/09_servo_dial.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, attach the servo,
                           print the prompt and the two calibration points
   loop      ->  average four readings of A1
             ->  turn the ADC value into a resistance and then into degrees Celsius
             ->  map 15 ... 35 C onto 0 ... 180 degrees
             ->  moved by at least ANGLE_STEP?  write the new angle and print it
             ->  wait 500 ms, read again

**A servo is told where to go, not how fast to turn.** The fan of the previous lesson took a duty
cycle and spun at a speed; when the duty went to zero it stopped wherever it happened to be. A
servo is the opposite: inside it there is a small motor *and* a feedback circuit, so you name a
position, it drives itself there, and it holds that position — push the horn with your finger and
it pushes back.

**The position travels as the width of a pulse.** The board sends one pulse every 20 ms — fifty of
them a second — and only the *width* changes:

.. list-table::
    :widths: 28 22 50
    :header-rows: 1

    *   - Pulse width
        - Angle
        - Where the horn ends up
    *   - about 0.5 ms
        - 0°
        - one end of the travel
    *   - about 1.5 ms
        - 90°
        - the middle
    *   - about 2.5 ms
        - 180°
        - the other end

The 20 ms rhythm never varies; only the width does. The servo measures how long each pulse lasted
and turns its motor until the horn matches, which is the entire protocol. That is why the library
can hide it behind one call, and why what you write is an angle and not a duty cycle:

.. code-block:: cpp

   #include <ESP32Servo.h>

   Servo dial;

   dial.attach(SERVO_PIN);
   dial.write(90);            // the middle; 0 and 180 are the ends

``write()`` is absolute, not incremental. Calling it with the same angle again costs nothing visible,
which is exactly why the sketch can be so simple — but it is also why a sketch that calls
``write()`` with a jittering value makes a servo buzz all day.

The three widths above are the usual ones; the exact endpoints differ slightly between servos.
``attach()`` accepts a minimum and maximum pulse width if a servo of yours disagrees.

**A temperature becomes an angle.** The thermistor maths is the one from chapter 1: solve the divider
for the resistance, then the Beta equation for the temperature. Only the output side is new:

.. code-block:: cpp

   int tenths = (int)(celsius * 10.0f);
   int angle = map(constrain(tenths, (int)(TEMP_AT_ZERO * 10), (int)(TEMP_AT_FULL * 10)),
                   (int)(TEMP_AT_ZERO * 10), (int)(TEMP_AT_FULL * 10), 0, 180);

``map()`` only counts whole numbers, so the sketch works in tenths of a degree and multiplies the two
calibration points by ten. Without that, 15.4 °C and 15.9 °C would both become 15 and the needle
would move in visible jumps.

**Move only when it is worth moving.** A servo that is ordered to a new angle every 500 ms twitches,
draws current and wears its gears. Two lines fix it:

.. code-block:: cpp

   if (lastAngle < 0 || abs(angle - lastAngle) >= ANGLE_STEP) {
     dial.write(angle);
     lastAngle = angle;
   }

This is the same *change detection* as the toggle switch of chapter 1, applied to an output instead of
an input: act when something changed, not on every pass.

**The capacitor is not decoration.** A motor that starts draws a spike, and a breadboard's thin power
wires turn that spike into a voltage dip that the ESP32 sees. A 100 nF capacitor across the servo's
``5V`` and ``GND``, as close to the servo as possible, absorbs it.



3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and watch the needle.

.. list-table::
    :widths: 44 56
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``TEMP_AT_ZERO`` / ``TEMP_AT_FULL`` ``15`` / ``35`` → ``20`` / ``30``
        - the needle uses its whole travel for a ten-degree window, and swings hard when you breathe on the sensor
    *   - ``ANGLE_STEP`` ``2`` → ``1``
        - the needle moves for every tenth of a degree and buzzes quietly all the time
    *   - ``ANGLE_STEP`` ``2`` → ``15``
        - coarse steps: the dial becomes a three-position gauge
    *   - ``SAMPLES`` ``4`` → ``1``
        - the angle jumps by several degrees between readings, and the servo twitches with it
    *   - ``dial.write(angle)`` → ``dial.write(180 - angle)``
        - the dial reads backwards: warmer now means further left
    *   - ``dial.write(angle)`` → ``dial.writeMicroseconds(1500)``
        - the needle parks in the middle and stays there, whatever the temperature: the position is now a fixed pulse width

**Try it yourself.** No upload needed. Watch the servo while the monitor is silent: a silent monitor
means the needle did not move, and that is the sketch working. Then put the thermistor in front of a
window and count how many lines appear per minute — that is how often the temperature really changed
enough to be worth a motor movement.

**Challenge.** Add a second servo as a needle for the **humidity** from the DHT11 of lesson 01, so the
front panel has two dials. You need a second pin, a second ``Servo`` object and the same three lines;
the interesting part is deciding where the two dials sit so the cables do not pull them over.

4. Troubleshooting
------------------

**The servo does not move at all**

* **Cause:** The signal wire is not on ``D10``, ``attach()`` was never called, or the servo has no supply — red on ``5V``, brown on ``GND``.
* **Solution:** Check the three wires against the table, then listen: a powered servo that receives no signal buzzes faintly and holds nothing.

**The board resets when the servo starts**

* **Cause:** The servo draws its current from the board instead of the 5 V rail, or from ``3V3``.
* **Solution:** Red wire to ``5V``, never ``3V3``, and the 100 nF capacitor across the servo's supply. A USB port that cannot give 500 mA shows the same symptom with a bigger servo.

**The needle trembles while the reading is steady**

* **Cause:** ``ANGLE_STEP`` is too small, or ``write()`` is called on every pass.
* **Solution:** Keep the change detection and raise ``ANGLE_STEP``. A servo that is ordered to hold the angle it already holds still creeps.

**The needle points the wrong way**

* **Cause:** The scale is inverted, or the horn was fitted at the wrong end of the travel.
* **Solution:** Use ``180 - angle``, or take the horn off and fit it where you want zero.

**The angle jumps by ten degrees at a time**

* **Cause:** The temperature is being rounded to whole degrees before ``map()``.
* **Solution:** Work in tenths, as the sketch does. A 180-degree output from a 20-degree input needs the fraction.

5. Summary
----------

* A servo takes a **position**, not a brightness: a 50 Hz pulse train whose width is the angle
* The library turns degrees into that pulse, so the code keeps reading like the dial it drives
* ``map()`` from a sensor range to 0–180 makes a gauge out of a thermistor
* A motor belongs on the 5 V rail with a capacitor next to it, never on ``3V3``
* Change detection keeps a servo still — the same rule as the toggle switch, seen from the output side

That closes the sensor chapter. Every lesson in it ended in the same shape: read a value, decide
something, and make a device act — a lamp, a bar, a needle or a motor.
