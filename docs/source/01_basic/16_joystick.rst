.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _joystick:

16 Joystick
===========

*You will move a small stick and watch two numbers slide from zero to 4095, then press it down and see
one more word appear.*

The potentiometer project gave you one analogue input; this module packages **two** of them with a
push button in the same plastic case. It is the first input that reports a *direction* rather than a
level, and the first one that is meant to be held.

In this lesson, you will learn to:

* Read both axes and the button of a joystick module
* Turn the raw numbers into a direction word, with a dead zone around the centre
* Explain why the centre is never exactly 2048
* Choose which of two axes wins when the stick is pushed diagonally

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
    *   - :ref:`cpn_wires`
        - \-
    *   - :ref:`cpn_joystick`
        - \-

The module comes with a small cap that is pressed onto the stick.

**Software Requirements**

None: ``analogRead()`` and ``digitalRead()`` are part of the board package, and the module has no
library. The one-time setup itself is on :doc:`/get_start/first_run`.

**Wiring**

Five wires, all of them on the expansion board header:

.. list-table::
    :widths: 26 26 48
    :header-rows: 1

    *   - Module pin
        - To
        - Note
    *   - ``VCC``
        - ``3V3``
        - the module works from 3.3 V, which keeps the readings in the ADC's range
    *   - ``GND``
        - a ``GND`` socket
        - shared ground
    *   - ``VRx``
        - ``A4``
        - the horizontal axis — **not** ``A0``, see the note below
    *   - ``VRy``
        - ``A5``
        - the vertical axis
    *   - ``SW``
        - ``D5``
        - the button; the sketch provides the pull-up

The module does not go on the breadboard: five jumper wires take its pins straight to the
header, VCC and GND to the supply and the two axes plus the button to A4, A5 and D5.

.. image:: /img/wiring/wiring_joystick.png
    :width: 100%
    :align: center
    :alt: Joystick module beside the expansion board, its five pins on jumper wires to 3V3, GND, A4, A5 and D5

.. note::

    **Why not A0 and A1?** Those two pins belong to the display from chapter 3 on, and this
    kit keeps analogue inputs off them from that chapter onwards. ``A4`` and ``A5`` belong to the
    chip's second analogue unit (ADC2), which stops working while Wi-Fi is on — and this chapter uses
    no Wi-Fi, so they are free here. The full table is in :ref:`the board section <board_overview>`
    of the components.

2. Code
-------

Open ``16_joystick.ino`` (**File > Open**, folder ``01_basic/16_joystick``), check the board and the
port, and click **Upload**. Then open the **Serial Monitor** at **115200 baud**.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

**Expected result**

.. code-block:: text

   Joystick
   move the stick, then press it down
   x 2044  y 2052  centre
   x 2044  y 2052  centre
   x  940  y 2048  left
   x 2048  y 3310  down
   x 2048  y 2050  centre  PRESSED

The two prompt lines come from ``setup()``. After that one line five times per second: two raw
numbers, one direction word, and ``PRESSED`` while the stick is held down. The numbers are
illustrative — your module will rest within a few dozen counts of 2048 on each axis, and the exact
resting values are what you type into ``CENTRE_X`` and ``CENTRE_Y`` if the directions feel off.

.. literalinclude:: ../_code/01_basic/16_joystick/16_joystick.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, D5 as input with the
                           internal pull-up, print the two prompt lines
   loop      ->  read A4 and A5      0 ... 4095 each
             ->  read D5            LOW = the stick is pressed down
             ->  how far is each axis from its own centre?  the further one decides the word
             ->  within the dead zone of both: "centre"
             ->  print one line, wait 200 ms

**Two potentiometers at right angles.** Moving the stick slides a wiper along one of two resistive
tracks, so each axis is the same circuit as the dimmer you already built. The reading is 0 to 4095,
and neither axis rests exactly at 2048:

.. code-block:: cpp

   int x = analogRead(PIN_X);
   int y = analogRead(PIN_Y);

**The button is a plain switch to ground.** The module therefore needs a pull-up, and pressing it
reads ``LOW``:

.. code-block:: cpp

   pinMode(PIN_SW, INPUT_PULLUP);
   bool pressed = digitalRead(PIN_SW) == LOW;

**A dead zone is what makes a direction readable.** Without one, a stick that rests at 2010 would
report "left" all the time. Four hundred counts is roughly a tenth of the travel, and it is enough to
ignore both the mechanical slack and the sensor's noise:

.. code-block:: cpp

   int dx = x - CENTRE_X;
   int dy = y - CENTRE_Y;
   if (abs(dx) >= abs(dy)) {
     if (dx < -DEAD_ZONE)      direction = "left";
     else if (dx > DEAD_ZONE)  direction = "right";
   }

**The axis that moved further wins.** A diagonal push changes both axes, and a menu cannot do anything
with two directions at once. Comparing ``abs(dx)`` with ``abs(dy)`` picks the axis the hand actually
pushed, and the four cases stay four cases instead of nine.

**Each axis has its own centre.** The two potentiometers inside the module are separate parts with
their own mechanical tolerance, so at rest one axis may read a few dozen counts above 2048 and the
other a few dozen below. One shared number would therefore be slightly wrong for both. ``CENTRE_X``
and ``CENTRE_Y`` are constants of their own:

.. code-block:: cpp

   const int CENTRE_X = 2048;        // measure yours: rest the stick, read the numbers
   const int CENTRE_Y = 2048;

Let the stick go, read the resting values in the Serial Monitor, and type them in. The dead zone
then absorbs the noise around each of the two numbers, and the four directions need the same
travel in every direction — with a single shared centre, pushing towards the offset side starts
earlier than pushing away from it.



3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and watch the monitor.

.. list-table::
    :widths: 44 56
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - move the stick slowly in a circle
        - the two numbers move independently, and the word changes only at the four edges
    *   - ``DEAD_ZONE`` ``400`` → ``1200``
        - the stick must travel much further before anything registers
    *   - ``DEAD_ZONE`` ``400`` → ``50``
        - the direction flickers between "centre" and a direction while nobody touches it — that
          band is what 400 was hiding
    *   - ``CENTRE_X`` ``2048`` → ``1900``
        - left and right both shift with it, while up and down keep working: each axis has its own
          centre
    *   - set both centres to the resting values you measured
        - the four directions need the same travel; before, one of them started earlier
    *   - hold the stick diagonally, up and right
        - exactly one word appears, and it is the axis you pushed harder
    *   - press the stick down while pushing it left
        - ``left`` and ``PRESSED`` appear in the same line: the button is independent of the axes

**Try it yourself.** No upload needed. Let go of the stick and watch a minute of readings: the numbers
wander by a few counts even when nobody touches it, and each axis wanders differently. That drift is
why a dead zone exists, and why it is a constant instead of a magic number inside the ``if``.

**Challenge.** Print a value from −100 to +100 for each axis instead of raw counts, with zero in the
middle — that is the shape a game needs, and it is one ``map()`` call per axis. Then use the button to
switch between "raw" and "percentage" output.

A second step, if you want the sketch to calibrate itself: in ``setup()``, read each axis a dozen
times while the stick rests, average the two, and store them in ``centreX`` and ``centreY`` — variables
instead of constants. The sketch then adapts to any module, and the constants become a fallback.

4. Troubleshooting
------------------

**The direction flickers between "centre" and a direction on its own**

* **Cause:** The dead zone is too small for this module, or the stick is not centred.
* **Solution:** Print the resting values and set ``CENTRE_X`` and ``CENTRE_Y`` to the averages you see, one per axis, then keep the dead zone at four hundred or more.

**One axis only ever reads 0 or 4095**

* **Cause:** ``VRx`` and ``VRy`` are swapped, or one jumper does not reach the header pin
  it is named for.
* **Solution:** Swap the two wires and watch which number now moves.

**PRESSED never appears**

* **Cause:** The ``SW`` wire is on a different pin than ``PIN_SW`` names, or the wire does not reach the module.
* **Solution:** Print ``digitalRead(PIN_SW)`` and short that pin to ``GND`` by hand — it should read ``LOW`` immediately.

**The numbers look inverted compared with the label**

* **Cause:** The module can be mounted either way round, and "up" is a convention, not a fact.
* **Solution:** Use ``4095 - value``, or swap the comparison in the sketch. What matters is that the word matches the direction you push.

**The readings stop working when I add Wi-Fi to the sketch**

* **Cause:** ``A4`` and ``A5`` belong to ADC2, which is disabled while the radio is active.
* **Solution:** Move the two axes to ``A2`` and ``A3`` (ADC1) for a project that needs Wi-Fi, and change ``PIN_X`` and ``PIN_Y`` with them.

5. Summary
----------

* A joystick is two potentiometers plus one switch, and it reads like both
* A dead zone turns a noisy analogue value into a stable direction
* Comparing the two offsets lets one word describe a diagonal push
* Each axis has its own centre, and both are properties of your module rather than universal constants
* These two axes sit on ADC2, which is the pin pair to move if a project ever needs Wi-Fi

This is the end of the chapter. You have built outputs, inputs, a sequence, a dimmer, a sensor that
measures a value and a device with a state — and the next chapter starts using them together: a
thermometer that talks on one wire, then light, motion, distance and soil, each turned into a device
that acts on its own.
