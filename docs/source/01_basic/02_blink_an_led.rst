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
* Use a resistor to keep the current through an LED safe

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
    *   - :ref:`cpn_led`
        - \-

**Software Requirements**

The one-time setup is described on :doc:`/get_start/first_run`: the Arduino IDE, the board
package, the board **Arduino Nano ESP32** selected in the **Tools** menu and the Serial Monitor at
**115200 baud**. This project needs nothing beyond it.

**Wiring**

The resistor and the LED form one chain from ``D2`` to ``GND``. The current leaves the board at
``D2``, passes the resistor and then the LED, and returns to the board at ``GND``:

.. code-block:: text

   D2  ->  220 ohm resistor  ->  LED anode (long leg)
   LED cathode (short leg)  ->  GND

.. list-table::
    :widths: 30 32 38
    :header-rows: 1

    *   - From
        - To
        - Note
    *   - ``D2`` socket of the expansion board
        - one leg of the 220 ohm resistor
        - either leg — a resistor has no direction
    *   - the other leg of the resistor
        - LED **anode**, the **long** leg
        - the longer of the two legs
    *   - LED **cathode**, the **short** leg
        - ``GND`` socket of the expansion board
        - the shorter of the two legs

.. note::

    **Where the sockets are.** The expansion board has two rows of pin sockets; every pin of the
    Nano ESP32 is broken out there and labelled — ``D2``, ``D3``, ``GND``, ``3V3`` and so on.
    ``D2`` sits in the **left-hand row**, and a ``GND`` socket is at the bottom of that same row.
    The screw terminals beside the rows carry exactly the same signals, so a wire may also go
    there; the picture shows the sockets.

    **Which way round the LED goes.** The **anode** is the long leg and goes towards the
    resistor, the **cathode** is the short leg and goes to ``GND``. An LED only conducts in this
    direction, so a reversed LED simply stays dark — nothing breaks.

    **A second way to tell them apart, if you want to be sure.** Most 5 mm LEDs have a small flat
    facet on one side of the round plastic base — as if a sliver had been sliced off the circle.
    That facet is on the **cathode** side, the same side as the short leg. On a clear or a very
    small LED the facet can be almost invisible, so the leg length stays the main clue; the facet
    only confirms it.

    **What the picture marks.** The LED carries ``+`` at its anode and ``-`` at its cathode, and
    the resistor is labelled with its value, ``220 Ω``.

.. image:: /img/wiring/wiring_led.png
    :width: 100%
    :align: center
    :alt: Breadboard, LED, 220 ohm resistor and two jumper wires, the chain running from D2 through the resistor and the LED to GND

Both parts straddle the middle of the breadboard: each has one leg in a row above the trench and
one in a row below it. Two legs in the **same** row of five holes would short the part out — that
is the one mistake this layout makes possible.

2. Code
-------

#. Open ``02_blink_an_led.ino`` from the code package (**File > Open**, folder ``01_basic/02_blink_an_led``).
#. Connect the board with the USB-C cable and check the board and the port in the **Tools** menu.
#. Compare your wiring with the table above one last time, then click **Upload**.
#. Open the **Serial Monitor** and set it to **115200 baud**.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

.. literalinclude:: ../_code/01_basic/02_blink_an_led/02_blink_an_led.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 1.5 s, D2 becomes an output,
                           print the two intro lines
   loop      ->  D2 high   500 ms   prints "LED on"
             ->  D2 low    500 ms   prints "LED off"
             ->  back to D2 high

**How It Works**

* The current leaves the board at ``D2``, passes the resistor and the LED, and returns to the board at ``GND``. A pin can only drive a component when the current has a way back, which is why every circuit in this course is connected to ``GND`` as well.
* The **anode** is the long leg of an LED and sits on the side the current comes from — here, the resistor side. The **cathode** is the short leg and sits on the ``GND`` side. An LED only conducts in this direction, so a reversed LED simply stays dark.
* The resistor limits the current. With a red LED the calculation is ``(3.3 V - 1.8 V) / 220 ohm = 7 mA``. That is bright enough for the eye and well inside the 20 mA the pin is rated for. Without the resistor the current would only be limited by the LED itself, and both the LED and the pin could be destroyed.
* ``digitalWrite(LED_PIN, HIGH)`` puts 3.3 V on the pin, so current flows and the LED lights up. ``digitalWrite(LED_PIN, LOW)`` puts 0 V on the pin and the LED goes dark.
* ``delay(500)`` makes the board do nothing for 500 milliseconds — half a second. Two of those delays make up one full on/off cycle of one second.
* The LED blinks because ``loop()`` runs again and again. Nothing repeats the code inside it: the board simply returns to the first line as soon as the last one is done.

**Expected result**

.. code-block:: text

   Blink an LED
   Change BLINK_INTERVAL to make the LED blink faster or slower.
   LED on
   LED off
   LED on
   LED off

The two first lines appear once, about 1.5 seconds after the board starts. Then one line every half
second, and the LED on the breadboard switches on and off in step with them: ``LED on`` is the lit
half second.

3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and watch what the LED does.

.. list-table::
    :widths: 42 58
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``BLINK_INTERVAL`` ``500`` → ``100``
        - five blinks a second — the interval is the visible change
    *   - ``BLINK_INTERVAL`` ``500`` → ``2000``
        - a slow, unmistakable two second rhythm, useful for a status light
    *   - ``LED_PIN`` ``D2`` → ``D8``, and move the wire from ``D2`` to ``D8``
        - exactly the same blink: any digital pin can drive an LED
    *   - make the two delays different, for example ``100`` and ``900``
        - short on, long off — the blink reads as a pulse
    *   - replace the 220 ohm resistor with a 1 kohm one
        - the LED still blinks, but noticeably dimmer
    *   - pull the wire out of ``GND`` while the sketch runs
        - the LED goes dark, but the Serial Monitor keeps printing: the code is fine, the circuit is not

**Try it yourself.** Add a second LED with its own 220 ohm resistor on ``D3``, and give it its own
``digitalWrite()`` and ``delay()`` in ``loop()``. Do the two blink together, or does one wait for
the other?

**Challenge.** Program the LED to blink the international distress signal: three short flashes, three long flashes, three short flashes, then a pause — and repeat. The Serial Monitor should announce the start of every group.

4. Troubleshooting
------------------

**The LED never lights up**

* **Cause:** The LED is in the wrong way round, or a leg or a resistor end does not really touch the metal strip inside the breadboard.
* **Solution:** Check that the long leg (anode) is on the resistor side and the short leg (cathode) on the ``GND`` side. Then press all four legs firmly into the breadboard, and use rows that are not at the very edge of the board.

**The LED is always on, or it flickers when you touch the wires**

* **Cause:** Two neighbouring rows are bridged, or both legs of a part sit in the same row of five holes.
* **Solution:** Move the part one row further apart. Two legs in one row are connected inside the breadboard, so the part is shorted out. Remember that the two long rails along the sides are connected along their whole length.

**The LED is bright, then gets dimmer over the first seconds, and the board feels warm**

* **Cause:** The resistor is missing, or it sits in a row that does not continue the chain — the current then runs through the LED alone.
* **Solution:** Switch the board off, put the 220 ohm resistor back into the chain between ``D2`` and the anode, and check that each of its legs is in a row that is not connected to the other leg.

**Nothing is printed in the Serial Monitor**

* **Cause:** The Serial Monitor is set to a speed other than 115200 baud, or it was open during the upload.
* **Solution:** Set the baud rate to **115200** in the drop-down menu of the Serial Monitor, then press **RESET** on the board. Uploading closes the monitor, so it has to be opened again afterwards.

**The IDE will not open the sketch and says the folder and the file name do not match**

* **Cause:** An Arduino sketch must live in a folder with exactly the same name as the ``.ino`` file.
* **Solution:** Open the ``.ino`` file from the code package instead of copying it out. If you save your own version, let the IDE create the matching folder for it.

5. Summary
----------

Your first self-built circuit works: a resistor, an LED and two lines of code. From now on you only have to add to this pattern — more LEDs, other components, other pins.

* An LED has a direction: anode (long leg) towards the resistor, cathode (short leg) towards ``GND``
* Every LED needs a current limiting resistor; 220 ohm is the right value for the 3.3 V of this board
* ``digitalWrite()`` switches a pin between 3.3 V and 0 V, and ``delay()`` decides how long each state lasts
* ``loop()`` runs again and again, which is what turns one on/off pair into a blink
* The Serial Monitor lets you follow the rhythm of a sketch in text as well

One LED that blinks is nice; three LEDs that blink in the right order are a traffic light. That is the next project.
