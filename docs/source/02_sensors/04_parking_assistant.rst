.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

04 Parking Assistant
====================

*You will measure distance with an ultrasonic sensor and make the beeping speed up
as your hand gets closer.*

In this lesson, you will build:

* measure a distance with a pulse: send a chirp, time the echo
* turn one number into four behaviours, without a long chain of if-statements
* keep a rhythm going with ``millis()``, so the sketch never sits in ``delay()``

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

**Software Requirements**

No library is needed. The distance comes from a pulse, not from a driver.

**Wiring**

Connect the ultrasonic module to ``3V3``, ``GND``, ``TRIG`` on ``D9`` and
``ECHO`` on ``D10``. The buzzer goes to ``D8`` — through the S8050 transistor if
yours draws more than a GPIO pin should — and the LED to ``D6`` with its 220 ohm
resistor.

2. Code
-------


Open the sketch of this lesson, ``nanoesp32code/02_sensors/04_parking_assistant/04_parking_assistant.ino``, and
upload it.
The sketch is about one hundred lines, and it has three parts worth reading
separately.

**Sending and timing the pulse.** ``TRIG`` gets a ten-microsecond pulse, and
``ECHO`` then stays high until the echo comes back:

The timeout of 30 ms is not decoration: without it a missing echo would block the
sketch for a full second. A return value of ``-1`` means "nothing came back", and
the loop prints a hint instead of a distance.

**Making the decision.** Four bands, four intervals. The middle threshold stays
inline because it is the one you are most likely to move:

**Keeping the rhythm.** The loop must keep measuring, so the beeping may not use
``delay()``. It compares ``millis()`` with the moment of the last toggle instead.
An interval of ``0`` means silent, and that is handled first:

The sketch of this lesson is listed below in full. Read it top to bottom once, then
come back to the experiment.

.. literalinclude:: ../_code/02_sensors/04_parking_assistant/04_parking_assistant.ino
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
    *   - move your palm slowly towards the sensor
        - the tone changes as the distance falls, and the LED comes on close by
    *   - ``NEAR_DISTANCE`` ``20.0`` → ``40.0``
        - the alarm starts twice as far away
    *   - ``CLEAR_DISTANCE`` ``100.0`` → ``50.0``
        - it goes quiet much sooner, as if the wall were nearer
    *   - tilt the sensor against a wall
        - the reading jumps: ultrasound wants a flat surface in front of it


.. list-table::
    :widths: 40 60
    :header-rows: 1

    *   - Try this
        - What to watch for
    *   - move your hand slowly towards the sensor
        - the four words appear in order, and the beeps speed up
    *   - change ``CLEAR_DISTANCE`` to ``60``
        - the "notice" stage starts earlier
    *   - change the ``700`` to ``300``
        - the slow stage becomes a fast stage; only that one band changes
    *   - block the sensor with a flat hand
        - the reading settles, because a flat surface reflects better than a hand

**Challenge.** Add a second condition: when the distance stays under 20 cm for
three readings in a row, keep the buzzer on steadily instead of pulsing. That is
how a real parking sensor stops nagging.

4. Troubleshooting
------------------

**The Serial Monitor prints** ``no echo``.
 * *Cause:* ``TRIG`` and ``ECHO`` swapped, or the module is not powered.
 * *Solution:* check ``TRIG`` on ``D9``, ``ECHO`` on ``D10``, ``VCC`` on ``3V3``.

**The buzzer is barely audible, or the board resets when it sounds.**
 * *Cause:* the buzzer draws more current than a GPIO pin should supply.
 * *Solution:* drive it through the S8050, with the buzzer between ``5V`` and the
   collector and the emitter to ``GND``.

**Readings jump around by tens of centimetres.**
 * *Cause:* soft or angled targets, and too little quiet time between pings.
 * *Solution:* aim at something flat, keep the 60 ms delay, and remember that the
   sensor is specified from about 2 cm to 4 m.

5. Summary
----------

* A distance is a pulse length divided by the speed of sound and by two.
* Four thresholds beat one: the same measurement drives silence, notice, warning
  and stop.
* ``millis()`` lets the beeping and the measuring live in the same loop.

Next you will use the same pattern on a different physical quantity: a moisture
sensor that decides when a plant needs water.
