.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _hello_nano_esp32:

01 Hello Nano ESP32
===================

Just as printing *Hello, world!* is the first step in learning a programming language, making an LED
light up is the first step in learning hardware. For this project you do not have to wire anything:
the Nano ESP32 already carries two LEDs, and they are enough to show that a sketch you wrote is
running on your board.

Two LEDs are already on the board: a single **yellow LED**, and a small **RGB LED** — one package with
three LEDs inside it, red, green and blue. This project uses all four of those lights, so you can watch
the board work without connecting a single wire.

In this lesson, you will learn to:

* Install the Arduino IDE and the board package for the Arduino Nano ESP32
* Upload a sketch to the board and watch it run
* Follow what a sketch is doing in the Serial Monitor
* Control the two LEDs that are built into the board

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
    *   - USB-C data cable
        - \-
    *   - A computer with the Arduino IDE installed
        - \-

No wiring is needed for this project: the LEDs used here are already on the board.

.. figure:: img/board_overview.png
    :width: 100%
    :align: center

    The board with the Nano ESP32 fitted, and the four controls this project uses.

**Before you start**

This project needs the one-time setup, and nothing else:

#. :doc:`/get_start/first_run` — the Arduino IDE, the board package, the two Tools options and the
   serial port.
#. :doc:`/get_start/download_code` — the lesson code, and how to open a sketch from it.

2. Code
-------

A **sketch** is the program the board runs; every lesson of this course is one sketch.

#. Open the sketch: **File > Open**, then
   ``01_basic/01_hello_nano_esp32/01_hello_nano_esp32.ino`` in the code you downloaded.
#. Click **Upload** — the arrow in the toolbar — and wait for **Done uploading**. If the Nano sits on
   the expansion board, switch the expansion board off before the upload and on again afterwards,
   then press **RESET**.
#. Open the **Serial Monitor** (the magnifier icon, top right) and set the speed to **115200 baud**.

.. literalinclude:: ../_code/01_basic/01_hello_nano_esp32/01_hello_nano_esp32.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 1.5 s, the three colours off,
                           print the three intro lines
   loop      ->  set all four LEDs, then "Red"                0.5 s
             ->  set all four LEDs, then "Green"              0.5 s
             ->  set all four LEDs, then "Blue"               0.5 s
             ->  set all four LEDs, then "Yellow LED only"    0.5 s
             ->  back to red

.. figure:: img/leds_and_sequence.png
    :width: 100%
    :align: center

    The two LEDs, the level that switches each one on, and the four steps of the loop.
    The colours are what you watch on the board; the lines under them are what you read in
    the Serial Monitor.

**How It Works**

* Every Arduino sketch has two functions. ``setup()`` runs **once** after the board starts or is reset,
  and ``loop()`` runs **again and again** until the board is switched off. Everything that has to happen
  only once — such as opening the Serial port or choosing the direction of a pin — belongs in
  ``setup()``.
* ``delay(1500)`` at the top of ``setup()`` is there for the Serial Monitor: the USB connection needs a
  moment before the first line can be sent. Without it the first line often disappears.
* ``Serial.begin(115200)`` opens the connection to the Serial Monitor and declares a speed of 115200
  bits per second. This board talks to the computer through its own USB port, so the number is mostly a
  convention here — what matters is that the monitor is open and connected to this board.
* ``pinMode(pin, OUTPUT)`` tells the board that a pin will *drive* something. The sketch sets this for
  the yellow LED and for all three colour pins, so all four lights can be switched on and off.
* ``digitalWrite(pin, HIGH)`` puts 3.3 V on a pin and ``digitalWrite(pin, LOW)`` puts 0 V on it. For the
  yellow LED, ``HIGH`` means on.
* The RGB LED behaves the other way round: it is **active low**, so ``LOW`` switches a colour **on**.
  That is why the sketch starts by writing ``HIGH`` to all three colours — to make sure the LED is dark
  at the beginning.
* Every step writes **all four** LEDs before it prints, including the ones it leaves unchanged. A step
  that changed only one LED would inherit whatever the step before it left behind, and then you could
  not read a step on its own. Written out in full, each step is the same four lines: four
  ``digitalWrite()`` calls, one ``Serial.println()``, one ``delay()``.
* The print comes **after** the writes, so the line appears in the monitor at the moment the light
  changes, and text and light stay together for the whole half second. Printing first would announce a
  colour half a second before it appears.
* The last step leaves the yellow LED on for its whole half second, and the loop then goes straight
  back to red. There is no dark pause in between: one lit state follows the next.

**One LED at a time, and one name to learn.** Each step of the loop lights exactly one light, and the
Serial Monitor names it. The last step is the yellow LED on its own, and that step exists to explain a
name: ``LED_BUILTIN``. The board package defines it for the one LED that every Arduino board has, so a
sketch can blink "the board's LED" without knowing which pin it sits on. On this board that name is the
yellow LED, which is why the last step is how you confirm which physical light the name refers to.

**Expected result**

.. code-block:: text

   Hello Nano ESP32!
   The on-board yellow LED is on pin D13
   Watch the yellow LED and the RGB LED cycle through colours.
   Red
   Green
   Blue
   Yellow LED only
   Red
   ...

The three lines above the first ``Red`` come from ``setup()`` and appear once. After that one line
appears every half second, and the light on the board changes with it.

3. Experiment
-------------

**Make it yours.** Change one thing, then upload again.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - every ``delay(500)`` in ``loop`` → ``100``
        - the whole cycle runs five times faster
    *   - every ``delay(500)`` → ``2000``
        - one full cycle takes ten seconds, so you can count the steps
    *   - ``LED_BUILTIN`` → ``D2``
        - the yellow step disappears from the show: in this project nothing is wired to that pin yet
    *   - add ``digitalWrite(LED_GREEN, LOW);`` after the ``LED_GREEN`` line of the red step
        - red and green light up together, and the eye reads the result as yellow
    *   - delete every ``delay(500)`` line
        - the four names scroll past far too fast to follow and only a pale mix of colours is left: the
          delays are what make the steps visible

**Challenge.** Write a five-step pattern of your own — for example red, red and green together, green,
blue, then all three colours at once. The Serial Monitor should name every step, as it does now. Save
your version under a new file name before you change it back, so you can compare the two.

4. Troubleshooting
------------------

**The board does not show up, or the upload fails**

* **Cause:** The one-time setup is incomplete, or the expansion board is switched on during the
  upload.
* **Solution:** Work through :doc:`/get_start/first_run` once — the port, the two Tools settings and the
  expansion board switch are all covered there, together with the exact messages that come back.

**Nothing appears in the Serial Monitor**

* **Cause:** The wrong port is selected, or the monitor is set to another speed, or it was opened
  while the board was still starting.
* **Solution:** Check the port in **Tools > Port** and the speed in the monitor (115200), then press
  the reset button. The three lines of ``setup()`` should appear, followed by the colour names of
  ``loop()``.

**A single colour looks wrong — for example "green" shows as blue**

* **Cause:** On some boards the green and blue channel of the RGB LED are exchanged.
* **Solution:** Swap ``LED_GREEN`` and ``LED_BLUE`` in the sketch and upload it again.

5. Summary
----------

You have just programmed your first device! The board runs your sketch, and you can already watch it
working in two ways: with your eyes on the LEDs, and with the Serial Monitor.

* A sketch is built from ``setup()``, which runs once, and ``loop()``, which repeats forever
* ``pinMode()`` prepares a pin and ``digitalWrite()`` switches it on or off
* ``LED_BUILTIN`` is the name the board package gives the yellow LED of the board; the RGB LED is three
  colours in one package, and it is **active low**
* The Serial Monitor shows what the board is doing, which is how you will follow almost every project
  in this course

In the next project you will blink an LED that you wire yourself — the first step off the board and onto
the breadboard.
