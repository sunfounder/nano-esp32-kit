.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

16 Joystick
===========

*You will move a small stick and watch two numbers slide from zero to 4095, then press
it down and see one more line change.*

**What is new here.** The potentiometer lesson gave you one analog input; this module
packages two of them with a button in the same plastic case. It is the first input that
reports a direction rather than a level, and the first one that is meant to be held.

In this lesson, you will build:

* read both axes and the button of the joystick module
* turn the raw numbers into a direction word, with a dead zone around the centre
* prove that the centre is never exactly in the middle

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the expansion board
* joystick module **ST0001**, with its cap

**Software Requirements**

None: ``analogRead`` and ``digitalRead`` are part of the board package.

**Wiring**

``VCC`` to ``3V3``, ``GND`` to ``GND``, ``VRx`` to ``A0``, ``VRy`` to ``A1``, ``SW`` to
``D5``. Plug the cap on afterwards — the stick is uncomfortable without it.

2. Code
-------

Open the sketch of this lesson, ``nanoesp32code/01_basic/16_joystick/16_joystick.ino``,
and upload it.

**Two potentiometers at right angles.** Moving the stick slides a wiper along one of two
resistive tracks, so each axis is the same circuit as the dimmer you already built. The
reading is 0 to 4095, and the centre measures somewhere near 2048 but almost never
exactly:

.. code:: cpp

   int x = analogRead(PIN_X);
   int y = analogRead(PIN_Y);

**The button is a plain switch to ground.** The module therefore needs a pull-up, and
pressing it reads ``LOW``:

.. code:: cpp

   pinMode(PIN_SW, INPUT_PULLUP);
   bool pressed = digitalRead(PIN_SW) == LOW;

**A dead zone is what makes a direction readable.** Without one, a stick that rests at
2010 would report "left" all the time. Four hundred counts is roughly a tenth of the
travel, and it is enough to ignore both the mechanical slack and the sensor's noise:

.. code:: cpp

   if (x < CENTRE - DEAD_ZONE)      direction = "left";
   else if (x > CENTRE + DEAD_ZONE) direction = "right";

**One direction word, not two.** A diagonal move changes both axes; choose the one that
moved further and report a single word. That is exactly what the menu in the next
chapter needs, and it keeps four cases instead of nine.

.. literalinclude:: ../_code/01_basic/16_joystick/16_joystick.ino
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
    *   - move the stick slowly in a circle
        - the two numbers move independently: x and y are separate readings
    *   - ``DEAD_ZONE`` ``400`` → ``1200``
        - the stick must travel much further before anything registers
    *   - ``DEAD_ZONE`` ``400`` → ``50``
        - the reading drifts even at rest - that band is what 400 was hiding
    *   - press the stick down
        - the switch pin changes; ``PIN_SW`` is a plain button
    *   - change ``CENTRE`` ``2048``
        - everything drifts up or down: that number is the middle of the stick


.. list-table::
    :widths: 40 60
    :header-rows: 1

    *   - Try this
        - What to watch for
    *   - let go of the stick and read the numbers
        - they are close to 2048, but each axis sits at its own value
    *   - push all the way left, then all the way right
        - one number runs to about 0, the other to about 4095
    *   - hold it diagonally
        - both numbers move, but the sketch prints one direction only
    *   - press the stick down
        - ``PRESSED`` appears, and the numbers stay where they were

**Challenge.** Print a value from -100 to +100 for each axis instead of raw counts, with
zero in the middle. That is the shape a game needs, and it is one ``map`` call per axis.

4. Troubleshooting
------------------

**The direction flickers between "centre" and a direction on its own.**
 * *Cause:* the dead zone is too small for this module, or the stick is not centred.
 * *Solution:* print the resting values and set ``CENTRE`` to the average you see, then
   keep the dead zone at four hundred or more.

**One axis only ever reads 0 or 4095.**
 * *Cause:* ``VRx`` and ``VRy`` are swapped, or one leg is not in the breadboard.
 * *Solution:* swap the two wires and watch which number now moves.

**``PRESSED`` never appears.**
 * *Cause:* the switch leg is on the wrong pin, or the module's ``SW`` needs a pull-up
   that the sketch already provides on ``D5`` — check the pin number matches the sketch.
 * *Solution:* print ``digitalRead(PIN_SW)`` and short that pin to ``GND`` by hand.

**The numbers look inverted compared with the label.**
 * *Cause:* the module can be mounted either way round.
 * *Solution:* use ``4095 - value``, or swap the axis in the comparison.

5. Summary
----------

* A joystick is two potentiometers plus one switch, and it reads like both.
* A dead zone turns a noisy analog value into a stable direction.
* Reporting one direction instead of two is what will make the menu simple, once the
  screen arrives.

Next the board starts measuring instead of moving: a thermometer that talks on one wire,
then light, motion, distance and soil, each turned into a device that acts on its own.
