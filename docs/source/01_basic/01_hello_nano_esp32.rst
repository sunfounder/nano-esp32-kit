.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _hello_nano_esp32:

01 Hello Nano ESP32
===================

Just as printing *Hello, world!* is the first step in learning a programming language, making an LED light up is the first step in learning hardware. For this project you do not have to wire anything at all: the Nano ESP32 already carries two LEDs on the board, and they are enough to prove that your computer and your board are talking to each other.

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
    *   - :ref:`cpn_breadboard`
        - \-
    *   - :ref:`cpn_wires`
        - \-

**Software Requirements**

* **Arduino IDE 2.x** — download it from https://www.arduino.cc/en/software
* The **Arduino ESP32 Boards** package, installed with **Tools > Board > Boards Manager**
* Board selected: **Arduino Nano ESP32**
* Serial Monitor speed: **115200 baud**

**Wiring**

No wiring is needed for this project — the two LEDs used here are already on the board.

.. The wiring diagram of this project is not drawn yet. When the picture is ready,
.. save it as /img/wiring/wiring_hello_nano_esp32.png and replace this comment with:
..
.. .. image:: /img/wiring/wiring_hello_nano_esp32.png
..     :width: 80%
..     :align: center

2. Code
-------

#. Plug the Nano ESP32 into your computer with a USB-C cable. The on-board LEDs light up as soon as the board is powered.
#. Start the Arduino IDE and install the board package: open **Tools > Board > Boards Manager**, search for **Arduino ESP32 Boards** and install it.
#. Select the board: **Tools > Board > Arduino ESP32 Boards > Arduino Nano ESP32**.
#. Select the port of your board in **Tools > Port**.
#. Open the sketch of this project: **File > Open**, then pick ``01_hello_nano_esp32.ino`` inside the ``01_basic/01_hello_nano_esp32`` folder of the code package.
#. Click **Upload**. The IDE compiles the sketch, sends it to the board and resets the board.
#. Open the **Serial Monitor** (the magnifier icon in the top right corner) and set it to **115200 baud**.

.. literalinclude:: ../_code/01_basic/01_hello_nano_esp32/01_hello_nano_esp32.ino
   :language: cpp
   :linenos:

**How It Works**

* Every Arduino sketch has two functions. ``setup()`` runs **once** after the board starts or is reset, and ``loop()`` runs **again and again** until the board is switched off. Everything that has to happen only once — such as opening the Serial port or choosing the direction of a pin — belongs in ``setup()``.
* ``Serial.begin(115200)`` opens the connection to the Serial Monitor. The number is the speed in bits per second; the Serial Monitor must be set to the same value, otherwise you see scrambled characters.
* ``pinMode(pin, OUTPUT)`` tells the board that a pin will *drive* something. In this project the "something" is the yellow LED of the board.
* ``digitalWrite(pin, HIGH)`` puts 3.3 V on a pin and ``digitalWrite(pin, LOW)`` puts 0 V on it. For the yellow LED, ``HIGH`` means on.
* The RGB LED behaves the other way round: it is **active low**, so ``LOW`` switches a colour **on**. That is why the sketch starts by writing ``HIGH`` to all three colours — to make sure the LED is dark at the beginning.

**One LED at a time.** Each step lights exactly one LED, and the Serial Monitor
names it. The yellow LED gets its own turn at the end on purpose: it is ``LED_BUILTIN``,
so that step is how you confirm which physical LED that name refers to.

3. Experiment
-------------

**Make it yours.** One value at a time, then upload again.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``delay(500)`` in ``loop`` → ``100``
        - the built-in LED blinks five times faster - the number is the only timing
    *   - ``delay(500)`` → ``20``
        - it blinks so fast it looks dim: your eye averages it
    *   - ``delay(500)`` → ``2000``
        - a slow heartbeat, and you can count the seconds
    *   - change ``LED_BUILTIN`` → ``D2``
        - the on-board LED stops and a pin in the header blinks instead


.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Try this
        - What happens
    *   - Change the ``delay(500)`` values to ``100``
        - The colours cycle about five times faster
    *   - Change the last ``delay(500)`` to ``2000``
        - The yellow LED stays on for two seconds before the pattern starts again
    *   - Add ``digitalWrite(LED_GREEN, LOW);`` next to ``digitalWrite(LED_RED, LOW);``
        - Red and green light up together, which the eye sees as yellow
    *   - Delete every ``delay()`` line
        - The colour changes thousands of times per second, so you only see a pale mix

**Challenge.** Write a pattern that shows your own favourite colour, then let the yellow LED blink three times at the end. Save your version before you change it back, so you can compare the two sketches.

4. Troubleshooting
------------------

**The board does not show up under Tools > Port**

* **Cause:** The USB cable is a charge-only cable, or the board is in a state in which the USB port is busy.
* **Solution:** Use the USB-C cable that came with the kit and try another USB port on your computer. If the board is still not found, **double-tap the reset button**: the board then starts in bootloader mode (the green LED pulses slowly) and appears in the port list again.

**Nothing appears in the Serial Monitor**

* **Cause:** The Serial Monitor is set to a different speed than the sketch, or it was not open yet when the board was reset.
* **Solution:** Set the Serial Monitor to **115200 baud** and press the reset button of the board. The messages of ``setup()`` are printed again from the beginning.

**The colours of the RGB LED look wrong — green and blue are swapped**

* **Cause:** Boards of the first production batch were assembled with a different RGB LED that has the green and blue pins exchanged.
* **Solution:** Swap ``LED_GREEN`` and ``LED_BLUE`` in the sketch and upload it again.

**The upload stops with an error about the port or about a "DFU device"**

* **Cause:** Another program — the Serial Monitor of an earlier session, or a second IDE window — is using the port.
* **Solution:** Close the Serial Monitor and other programs that use the port, then upload again. If the error stays, double-tap the reset button and start the upload while the green LED is pulsing.

5. Summary
----------

You have just programmed your first device! The board runs your sketch, and you can already watch it working in two ways: with your eyes on the LEDs, and with the Serial Monitor.

* A sketch is built from ``setup()``, which runs once, and ``loop()``, which repeats forever
* ``pinMode()`` prepares a pin and ``digitalWrite()`` switches it on or off
* The yellow LED is on ``D13`` and is active high; the RGB LED is active low
* The Serial Monitor shows what the board is doing, which is how you will follow almost every project in this course

In the next project you will blink an LED that you wire yourself — the first step off the board and onto the breadboard.
