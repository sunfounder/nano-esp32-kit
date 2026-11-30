.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _blink_an_led:

02 Blink an LED
===============

In the first project the LED was already on the board. This time you build the circuit yourself: one LED, one resistor, two jumper wires and the breadboard. Everything you learn here — a pin that drives a component, a resistor that protects it, a sketch that repeats forever — comes back in every later project of this kit.

In this lesson, you will learn to:

* Build your first circuit on the breadboard
* Tell the anode and the cathode of an LED apart
* Switch a component on and off with ``digitalWrite()``
* Give a project its rhythm with ``delay()``
* Explain why the LED needs a resistor

1. Setup
--------

**What You Need**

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
    *   - :ref:`cpn_led`
        - \-

**Software Requirements**

The same setup as in the first project of this chapter: **Arduino IDE 2.x** with the **Arduino ESP32 Boards** package, the board **Arduino Nano ESP32** selected, and the Serial Monitor at **115200 baud**.

**Wiring**

Push the resistor and the LED into the breadboard and connect them between the ``D2`` pin and the ``GND`` pin of the expansion board header, exactly as in this table.

.. note::

    The rows of sockets on the two sides of the expansion board are its **pin headers**.
    Every pin of the Nano ESP32 is available there and labelled with its name —
    ``D2``, ``GND``, ``3V3`` and so on — so this is where the jumper wires are plugged in.
    The screw terminals next to the headers carry exactly the same signals; they are useful
    when a wire has to stay in place for a long time.
    In the picture the LED is marked with ``+`` (the **anode**, its long leg, facing the
    resistor) and ``-`` (the **cathode**, its short leg, facing ``GND``), and the resistor
    is marked with its value, ``220 Ω``.

.. list-table::
    :widths: 24 30 46
    :header-rows: 1

    *   - Nano ESP32
        - Component
        - Note
    *   - ``D2``
        - 220 ohm resistor
        - either leg of the resistor
    *   - other leg of the resistor
        - LED anode — the **long** leg
        - the resistor may sit on either side of the LED
    *   - LED cathode — the **short** leg
        - ``GND``
        - use a GND pin of the expansion board header

.. image:: /img/wiring/wiring_led.png
    :width: 100%
    :align: center

2. Code
-------

#. Open ``02_blink_an_led.ino`` from the code package (**File > Open**, folder ``01_basic/02_blink_an_led``).
#. Connect the board with the USB-C cable and check the board and the port in the **Tools** menu.
#. Compare your wiring with the table above one last time, then click **Upload**.
#. Open the **Serial Monitor** and set it to **115200 baud**.

.. literalinclude:: ../_code/01_basic/02_blink_an_led/02_blink_an_led.ino
   :language: cpp
   :linenos:

**How It Works**

* The current leaves the board at ``D2``, passes the resistor and the LED, and returns to the board at ``GND``. A pin can only drive a component when the current has a way back, which is why every circuit in this course is connected to ``GND`` as well.
* The **anode** is the long leg of an LED and must point towards the pin; the **cathode** is the short leg and must point towards ``GND``. An LED only conducts in this direction, so a reversed LED simply stays dark.
* The resistor limits the current. With a red LED the calculation is ``(3.3 V - 1.8 V) / 220 ohm = 7 mA``. That is bright enough for the eye and far below the 20 mA that the pin may deliver. Without the resistor the current would only be limited by the LED itself, and both the LED and the pin could be destroyed.
* ``digitalWrite(LED_PIN, HIGH)`` puts 3.3 V on the pin, so current flows and the LED lights up. ``digitalWrite(LED_PIN, LOW)`` puts 0 V on the pin and the LED goes dark.
* ``delay(500)`` makes the board do nothing for 500 milliseconds — half a second. Two of those delays make up one full on/off cycle of one second.

3. Experiment
-------------

**Make it yours.** One value at a time, then upload again.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``BLINK_INTERVAL`` ``500`` → ``100``
        - five blinks a second: the interval is the visible change
    *   - ``BLINK_INTERVAL`` ``500`` → ``2000``
        - a slow, unmistakable two second rhythm
    *   - ``LED_PIN`` ``D2`` → ``D3``
        - the same blink moves to the next pin - only the LED moves
    *   - add a second LED on ``D3`` and blink both
        - two LEDs in step; each ``digitalWrite`` is one pin


.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Try this
        - What happens
    *   - Change ``BLINK_INTERVAL`` to ``100``
        - The LED blinks five times per second
    *   - Change ``BLINK_INTERVAL`` to ``2000``
        - A slow, calm blink — useful for a status light
    *   - Change ``LED_PIN`` from ``D2`` to ``D8`` and move the wire to the ``D8`` pin
        - Exactly the same blink: any digital pin can drive an LED
    *   - Replace the 220 ohm resistor with a 1 kohm resistor
        - The LED still blinks, but noticeably dimmer
    *   - Make the two delays different, for example ``delay(100)`` and ``delay(900)``
        - The LED is short on and long off, which reads as a pulse

**Challenge.** Program the LED to blink the international distress signal: three short flashes, three long flashes, three short flashes, then a pause — and repeat. The Serial Monitor should announce the start of every group.

4. Troubleshooting
------------------

**The LED never lights up**

* **Cause:** The LED is in the wrong way round, or one of its legs does not really touch the metal strip inside the breadboard.
* **Solution:** Check that the long leg (anode) points towards the resistor and the short leg (cathode) towards ``GND``. Then press both legs and both resistor legs firmly into the breadboard, and try a row that is not at the very edge of the board.

**The LED is always on, or it flickers when you touch the wires**

* **Cause:** Two neighbouring rows are bridged, or a jumper wire sits in the same row as another one.
* **Solution:** Rebuild the circuit on a fresh part of the breadboard and keep one free row between the components. Remember that the two long rails on the sides of the breadboard are connected along their whole length.

**The IDE refuses to upload and mentions the file name**

* **Cause:** An Arduino sketch must live in a folder with exactly the same name as the ``.ino`` file.
* **Solution:** Always open the ``.ino`` file from the code package instead of copying it out. If you save your own version, let the IDE create the matching folder for it.

**Nothing is printed in the Serial Monitor**

* **Cause:** The Serial Monitor is set to a speed other than 115200 baud.
* **Solution:** Set the baud rate to **115200** in the drop-down menu of the Serial Monitor and press the reset button of the board.

5. Summary
----------

Your first self-built circuit works: a resistor, an LED and two lines of code. From now on you only have to add to this pattern — more LEDs, other components, other pins.

* An LED has a direction: anode (long leg) towards the pin, cathode (short leg) towards ``GND``
* Every LED needs a current limiting resistor; 220 ohm is the right value for the 3.3 V of this board
* ``digitalWrite()`` switches a pin between 3.3 V and 0 V, and ``delay()`` decides how long each state lasts
* The Serial Monitor lets you follow the rhythm of a sketch in text as well

One LED that blinks is nice; three LEDs that blink in the right order are a traffic light. That is the next project.
