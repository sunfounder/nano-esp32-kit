.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _parking_assistant:

03 Parking Assistant
====================

*You will measure distance with an ultrasonic sensor and make the beeping speed up as your hand gets
closer.*

Every sensor so far reported a property of the air or of the light. This one measures **distance**, the
way a bat does: it shouts and times the echo.

The reading is the easy half. What the lesson builds is the reaction to it: the distance selects one of
four bands, each with its own word and its own beep rate, and the buzzer never stops the sketch from
measuring the next one.

In this lesson, you will build:

* measure a distance from the length of a pulse
* split one measurement into four bands with a chain of ``else if``
* give the beeping its own rhythm, so it never stops the measuring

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
    *   - :ref:`cpn_buzzer`
        - \-
    *   - :ref:`cpn_transistor`
        - \-
    *   - :ref:`cpn_ultrasonic_sensor`
        - \-

The ultrasonic module, the **active** buzzer with its S8050 and 1 kohm base resistor, and one LED with
its 220 ohm resistor.

**Software Requirements**

No library is needed: the distance comes from a pulse, not from a driver.

**Wiring**

.. list-table::
    :widths: 26 26 48
    :header-rows: 1

    *   - From
        - To
        - Note
    *   - ``3V3``
        - module ``VCC``
        - this module is specified from 3.3 V, so its ``ECHO`` stays inside the ESP32's range
    *   - a ``GND`` socket
        - module ``GND``
        - shared ground
    *   - ``D9``
        - module ``TRIG``
        - the pin that sends the chirp
    *   - ``D10``
        - module ``ECHO``
        - stays high until the echo returns
    *   - ``D8``
        - 1 kohm resistor, then S8050 **base**
        - the buzzer is driven through the transistor
    *   - ``5V``
        - buzzer ``+`` leg
        - the buzzer is louder on 5 V and the transistor can switch it
    *   - buzzer ``-`` leg
        - S8050 **collector**
        - flat side facing you: right leg
    *   - S8050 **emitter**
        - a ``GND`` socket
        - left leg, marked with the arrow
    *   - ``D6``
        - 220 ohm resistor, then LED anode
        - the LED blinks with the buzzer
    *   - LED cathode
        - a ``GND`` socket
        - the short leg

.. note::

    **A 5 V-only HC-SR04 needs more than a wire change.** The common blue module is specified at 5 V,
    and its ``ECHO`` then drives 5 V into a pin that tolerates 3.3 V. If your module says 5 V only,
    power it from ``5V`` and put a divider on ``ECHO`` — 1 kohm to ``GND`` and 2 kohm in series — so
    the pin sees about 3.3 V. The module in this kit is specified from 3.3 V, which is why the sketch
    and the table use ``3V3``.

2. Code
-------

#. Open ``03_parking_assistant.ino`` (**File > Open**, folder ``02_sensors/03_parking_assistant``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud** and move your hand towards the sensor.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, TRIG as output, ECHO as input,
                           buzzer and LED as outputs, both off, print the prompt
   loop      ->  send a 10 us pulse on TRIG and time how long ECHO stays high
             ->  no echo?  print the hint, silence the buzzer, wait 300 ms, try again
             ->  turn the distance into one of four bands: clear, notice, warning, STOP
             ->  toggle the buzzer and the LED on that band's rhythm
             ->  print the distance and the word, wait 60 ms

**Sending and timing the pulse.** ``TRIG`` gets a ten-microsecond pulse. The module sends a chirp and
raises ``ECHO`` for exactly as long as the sound takes to come back, so the pin is a stopwatch:

.. code-block:: cpp

   digitalWrite(TRIG_PIN, HIGH);
   delayMicroseconds(10);
   digitalWrite(TRIG_PIN, LOW);

   unsigned long us = pulseIn(ECHO_PIN, HIGH, 30000UL);
   if (us == 0) return -1.0;
   return us * 0.0343 / 2.0;

The 30 ms timeout is not decoration. Without it, a missing echo would block the sketch for a full
second. The factor ``0.0343`` is the speed of sound in centimetres per microsecond, and the division
by two is there because the sound travelled to the wall **and back**. A return value of ``-1`` means
"nothing came back", and the loop prints a hint instead of a distance.

**One number, four bands.** The distance decides both an interval and a word. Four ``else if`` lines
are enough, and each band owns its interval, so changing one band cannot disturb the others:

.. code-block:: cpp

   if (cm > CLEAR_DISTANCE)      { interval = 0;   word = "clear"; }
   else if (cm > MID_DISTANCE)   { interval = 700; word = "notice"; }
   else if (cm > NEAR_DISTANCE)  { interval = 200; word = "warning"; }
   else                          { interval = 80;  word = "STOP"; }

All three thresholds are constants at the top of the sketch. The middle one used to be a bare ``50``
inside the comparison, which is exactly the number a reader wants to change first — so it became
``MID_DISTANCE``.

**A rhythm that does not stop the measurement.** The buzzer may not use ``delay()``, or the sketch
would stop measuring while it beeps. It compares ``millis()`` with the moment of the last toggle, and
an interval of ``0`` means silence:

.. code-block:: cpp

   void beepWithInterval(unsigned long interval) {
     if (interval == 0) {
       beep(false);
       return;
     }
     if (millis() - lastBeep >= interval) {
       lastBeep = millis();
       beep(!beepOn);
     }
   }

**The LED rides along.** ``beep()`` switches the buzzer and the LED together, which is one function for
one idea: this device signals with two senses at once. At the fastest rhythm the LED looks dim and
solid, exactly as the buzzer sounds almost continuous.

.. literalinclude:: ../_code/02_sensors/03_parking_assistant/03_parking_assistant.ino
   :language: cpp
   :linenos:

**Expected result**

.. code-block:: text

   Parking Assistant
   87.3 cm  clear
   61.8 cm  notice
   34.9 cm  warning
   12.4 cm  STOP
   12.1 cm  STOP
   no echo - check TRIG on D9, ECHO on D10, VCC on 3V3

The prompt comes from ``setup()``. After that one line about every 60 ms plus the measuring time: the
distance in centimetres and the word that goes with it. Above 100 cm the buzzer is silent; as you come
closer it starts with a slow tick, then a fast one, and at 20 cm it is almost a solid tone. The numbers
are illustrative — a hand reflects worse than a wall, so expect jumps of a few centimetres near a soft
target.

3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and watch the monitor and listen.

.. list-table::
    :widths: 44 56
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - move your palm slowly towards the sensor
        - the four words appear in order and the beeps speed up; at 20 cm the tone is nearly solid
    *   - ``NEAR_DISTANCE`` ``20.0`` → ``40.0``
        - the urgent band starts twice as far away, and the warning band disappears into it
    *   - ``CLEAR_DISTANCE`` ``100.0`` → ``50.0``
        - the device goes quiet much sooner — as if the wall were nearer than it is
    *   - ``MID_DISTANCE`` ``50.0`` → ``200.0``
        - the "notice" band swallows everything between 20 and 200 cm: one word, one rhythm
    *   - the ``700`` → ``300`` in the notice band
        - only that band speeds up; the other three are untouched, which is the point of one interval per band
    *   - tilt the sensor against a wall
        - the reading jumps or drops out: ultrasound needs a flat surface in front of it
    *   - cover the transmitter with your hand
        - every line says ``no echo``: the hint replaces the distance instead of printing nonsense

**Try it yourself.** No upload needed. Hold a book flat in front of the sensor at arm's length and then
tilt it away slowly. The distance reading stays steady while the surface faces the sensor and starts to
fail as it turns — a reminder that this sensor measures an echo, not a point.

**Challenge.** Add a **hold** stage: when the distance stays under 20 cm for three readings in a row,
keep the buzzer on steadily instead of pulsing. That is how a real parking sensor stops nagging when you
have actually stopped.

4. Troubleshooting
------------------

**The Serial Monitor prints no echo - check TRIG on D9, ECHO on D10, VCC on 3V3**

* **Cause:** ``TRIG`` and ``ECHO`` are swapped, the module has no supply, or nothing is in front of it within about 5 m.
* **Solution:** Check the four wires against the table, then put a flat object 30 cm in front of the sensor. If the message appears with a target in place, the module is the problem, not the code.

**The buzzer is barely audible, or the board resets when it sounds**

* **Cause:** The buzzer draws more current than a GPIO pin should supply, or it is powered from ``3V3``.
* **Solution:** Drive it through the S8050 with the buzzer between ``5V`` and the collector, the emitter to ``GND``, and the base through 1 kohm to ``D8``.

**Readings jump around by tens of centimetres**

* **Cause:** Soft or angled targets, a hand that is moving, or too little quiet time between two pings.
* **Solution:** Aim at something flat, keep the 60 ms delay, and remember the module is specified from about 2 cm to 4 m. A wall gives steadier numbers than a hand.

**The distance is about double what it should be**

* **Cause:** The division by two is missing, or the speed of sound was applied in metres per second to a value in microseconds.
* **Solution:** ``cm = us * 0.0343 / 2``. The sound travels out and back, so half the time belongs to each direction.

5. Summary
----------

* A distance is a pulse length times the speed of sound, divided by two
* ``pulseIn()`` needs a timeout, or a missing echo becomes a frozen sketch
* Four bands from one number: silence, notice, warning, stop — each with its own interval
* The buzzer's rhythm is a ``millis()`` comparison, so measuring continues while it beeps
* Thresholds belong in constants at the top, including the one you think you will keep inline

Next you measure something slower and messier: how wet the soil is, and whether a plant needs water.
