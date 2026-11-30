.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _traffic_light:

03 Traffic Light
================

A traffic light is nothing but three LEDs that are never allowed to be on at the same time. Building it teaches you something that every smart device needs: a **sequence** — the idea that a project moves through a fixed order of states, one after the other.

In this lesson, you will learn to:

* Drive three LEDs from three pins
* Keep the code readable with one function per phase
* Build a sequence of states with ``delay()``
* Reuse a helper function instead of repeating lines of code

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

Same as in the first project of this chapter: **Arduino IDE 2.x**, the **Arduino ESP32 Boards** package, the board **Arduino Nano ESP32**, Serial Monitor at **115200 baud**.

**Wiring**

Place the red, the yellow and the green LED next to each other and connect them to ``D2``, ``D3`` and ``D4``, each through its own 220 ohm resistor.

.. list-table::
    :widths: 24 30 46
    :header-rows: 1

    *   - Nano ESP32
        - Component
        - Note
    *   - ``D2``
        - 220 ohm resistor -> red LED
        - red LED anode (long leg) at the resistor
    *   - ``D3``
        - 220 ohm resistor -> yellow LED
        - yellow LED anode at the resistor
    *   - ``D4``
        - 220 ohm resistor -> green LED
        - green LED anode at the resistor
    *   - ``GND``
        - all three cathodes
        - the three short legs share one GND connection

.. The wiring diagram of this project is not drawn yet. When the picture is ready,
.. save it as /img/wiring/wiring_traffic_light.png and replace this comment with:
..
.. image:: /img/wiring/wiring_traffic_light.png
    :width: 100%
    :align: center

2. Code
-------

#. Open ``03_traffic_light.ino`` (**File > Open**, folder ``01_basic/03_traffic_light``).
#. Check the board and the port in the **Tools** menu, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud**.

.. literalinclude:: ../_code/01_basic/03_traffic_light/03_traffic_light.ino
   :language: cpp
   :linenos:

**How It Works**

* Each LED has its own pin, and each pin is declared as an ``OUTPUT`` in ``setup()``. Three LEDs therefore need three pins — and three resistors, one per LED.
* ``allLedsOff()`` switches every LED off. It is called before every new phase, so a single line guarantees that exactly one LED is on.
* ``showPhase()`` is a **function you wrote yourself**. It takes the name of the phase, the pin to switch on and how long the phase lasts. Calling it three times in ``loop()`` produces the whole cycle: red, green, yellow, then red again.
* Writing your own functions is not decoration. If the traffic light later needs a fourth LED, you only change ``showPhase()`` once instead of every phase.
* Real traffic lights are not just a sequence of delays: they check detectors in the road while they wait. That idea — *wait, but keep looking at the world* — appears again when you use ``millis()`` instead of ``delay()`` later in this course.

3. Experiment
-------------

**Make it yours.** One value at a time, then upload again.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``RED_TIME`` ``3000`` → ``6000``
        - red lasts twice as long, and you notice the wait
    *   - ``GREEN_TIME`` ``3000`` → ``800``
        - the fast change makes the yellow phase feel long
    *   - swap ``RED_LED`` and ``GREEN_LED``
        - the cycle runs backwards: colours in code, colours on the board must agree
    *   - watch the gap when yellow changes
        - there is none - three ``digitalWrite`` calls, one after another


.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Try this
        - What happens
    *   - Change ``RED_TIME`` and ``GREEN_TIME`` to ``1000``
        - The cycle becomes much faster, as if the crossing were empty
    *   - Add a second red LED on ``D5`` and switch it on together with the first one
        - Both directions of the crossing get their own red light
    *   - Swap the colours in ``showPhase()`` calls, so the order becomes red, yellow, green
        - A sequence that no driver would expect — a good way to see how much the order matters
    *   - Print the phase name with ``Serial.print()`` **before** the ``delay()``
        - The Serial Monitor shows each phase while the LEDs are still showing it

**Challenge.** Build a pedestrian crossing: the normal cycle runs, but a push button (``D5``, wired to ``GND``) requests a red phase. Read the button at the start of every phase and shorten the green time when it is pressed.

4. Troubleshooting
------------------

**Only one or two LEDs light up**

* **Cause:** The dark LED is reversed, or its resistor is not connected to the same row as the LED.
* **Solution:** Check the direction of every LED (long leg to the resistor) and follow each connection row by row. It helps to build one LED first, test it, and only then add the next one.

**The LEDs light up in the wrong order**

* **Cause:** The wires of two LEDs are swapped on the board, or the pin numbers in the sketch do not match the wiring.
* **Solution:** Compare the colour of each LED with ``RED_LED``, ``YELLOW_LED`` and ``GREEN_LED`` in the sketch. If you changed the wiring on purpose, change the pin numbers in the sketch instead of moving the wires.

**The cycle is much faster or slower than expected**

* **Cause:** One of the three time constants was changed, or a delay is missing so a phase is skipped.
* **Solution:** Look at ``RED_TIME``, ``GREEN_TIME`` and ``YELLOW_TIME`` at the top of the sketch; they are the only places that decide the timing.

5. Summary
----------

You built a device with a state machine: three outputs, a fixed order and its own timing. This is the same structure that a washing machine, a coffee maker or a robot arm uses.

* Several outputs are driven by several pins, and every LED keeps its own resistor
* Your own functions — ``allLedsOff()`` and ``showPhase()`` — keep a growing sketch readable
* A sequence is built from states and durations, and ``delay()`` is the simplest way to time them
* The Serial Monitor shows which state the device is in, which is how you debug a device that runs too fast to watch

The next project takes the opposite direction: instead of only switching things on, the board will start **listening** to a push button.
