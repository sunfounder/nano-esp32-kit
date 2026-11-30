.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _toggle_switch:

05 Toggle Switch
================

A push button only does something while you hold it. A real light switch is different: you touch it once and it *remembers*. In this project the tilt switch takes that role, and the sketch learns the trick that makes it work — watching for the **moment** a signal changes instead of looking at the signal itself.

In this lesson, you will learn to:

* Use a tilt switch as a digital input
* Detect a change of state — a falling edge — instead of a level
* Store a state in a variable that survives from one pass of ``loop()`` to the next
* Recognise why mechanical switches need a small delay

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
    *   - :ref:`cpn_tilt_switch`
        - \-

**Software Requirements**

Same as in the first project of this chapter: **Arduino IDE 2.x**, the **Arduino ESP32 Boards** package, the board **Arduino Nano ESP32**, Serial Monitor at **115200 baud**.

**Wiring**

Keep the LED on ``D2`` and connect the tilt switch between ``D5`` and ``GND``. The switch works exactly like the push button of the previous project, only it is operated by tilting instead of pressing.

.. list-table::
    :widths: 24 30 46
    :header-rows: 1

    *   - Nano ESP32
        - Component
        - Note
    *   - ``D2``
        - 220 ohm resistor -> LED anode
        - as in the previous projects
    *   - LED cathode
        - ``GND``
        - short leg of the LED
    *   - ``3V3``
        - 10 kohm resistor, first leg
        - pull-up for the switch pin
    *   - 10 kohm resistor, second leg
        - ``D5``
        - same node as the tilt switch
    *   - ``D5``
        - tilt switch, first leg
        - the switch closes while it is tilted
    *   - tilt switch, second leg
        - ``GND``
        - a 10 kohm pull-up to ``3V3``, the internal pull-up is on as well

.. The wiring diagram of this project is not drawn yet. When the picture is ready,
.. save it as /img/wiring/wiring_tilt_switch_led.png and replace this comment with:
..
.. image:: /img/wiring/wiring_tilt_switch_led.png
    :width: 100%
    :align: center

2. Code
-------

#. Open ``05_toggle_switch.ino`` (**File > Open**, folder ``01_basic/05_toggle_switch``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud** and tilt the switch back and forth.

.. literalinclude:: ../_code/01_basic/05_toggle_switch/05_toggle_switch.ino
   :language: cpp
   :linenos:

**How It Works**

* Inside the tilt switch a small metal ball rolls against two contacts when the switch is tilted. That makes it a digital input just like the push button, and the pull-up is used in the same way: the pin is held at 3.3 V through the 10 kohm resistor (and the internal pull-up), so ``LOW`` means tilted.
* ``ledState`` is a variable that is declared **outside** ``loop()``. If it were declared inside, it would be created from scratch on every pass and the LED would forget what it was doing.
* The ``if`` statement needs two conditions: the current reading is ``LOW`` **and** the previous reading was ``HIGH``. Only that combination means *the switch has just been tilted*. A single ``if (reading == LOW)`` would flip the LED thousands of times per second for as long as the switch stayed tilted.
* Inside the ``if`` block the sketch flips the stored state with ``ledState = !ledState`` and writes it to the LED. This is what makes the project a switch instead of a button.
* ``lastReading = reading`` at the end of every pass is what makes the comparison work on the next pass. Forgetting this line is the most common mistake in edge detection: the sketch then reacts to the same edge again and again.

3. Experiment
-------------

**Make it yours.** One value at a time, then upload again.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - tilt the switch and let it rest
        - the LED changes once and stays - that is a toggle, not a hold
    *   - tilt it and hold at an angle
        - still one change: the sketch acts on the moment it tilts
    *   - ``delay(50)`` → ``0``
        - the LED can change twice for one tilt: bouncing
    *   - ``delay(50)`` → ``400``
        - a quick tilt does nothing: the sketch is not looking


.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Try this
        - What happens
    *   - Delete the line ``lastReading = reading;``
        - Nothing works reliably any more — the sketch never sees a change, or reacts many times per tilt
    *   - Change the condition to ``reading == HIGH && lastReading == LOW``
        - The LED now flips when the switch is tilted **back**, on the other edge
    *   - Remove the ``delay(50)`` inside the ``if`` block
        - A single tilt sometimes flips the LED twice, because the contacts bounce
    *   - Add a second LED on ``D3`` and switch the two LEDs alternately
        - A two-state device, like a changeover switch

**Challenge.** Turn the tilt switch into a "shake counter": every tilt counts up, and the Serial Monitor prints the number. When the count reaches ten, let the LED blink twice and reset the counter.

4. Troubleshooting
------------------

**The LED flips twice for one tilt**

* **Cause:** The metal ball bounces on the contacts, so the pin sees several fast transitions in a row.
* **Solution:** Keep the short ``delay(50)`` after accepting an edge. It ignores everything that happens in the next 50 ms and is enough for a mechanical switch.

**The LED never changes**

* **Cause:** ``lastReading`` is updated too early, or it is initialised with the wrong value, so the sketch compares the reading with itself.
* **Solution:** Update ``lastReading`` at the end of ``loop()`` and initialise it with ``HIGH``, which is the state of a released, upright switch.

**The switch reacts even without being touched**

* **Cause:** The second leg of the switch is loose, or the switch is connected to 3.3 V instead of ``GND``.
* **Solution:** Check both legs against the wiring table. With the pull-up on the pin, the switch only has to connect the pin to ``GND``.

**The counter or the state seems to jump around**

* **Cause:** A variable that has to be remembered was declared inside ``loop()`` instead of outside it.
* **Solution:** Declare every value that has to survive until the next pass above ``setup()`` — the same place where the pin numbers are declared.

5. Summary
----------

You have built your first state machine that you control with your hand. The sketch does not follow the switch any more; it remembers what the switch did.

* A tilt switch is a digital input and is wired exactly like a push button
* A **falling edge** (``HIGH`` to ``LOW``) is detected by comparing the current reading with the previous one
* Variables declared outside ``loop()`` keep their value between passes — that is how a project remembers things
* A short delay after an edge suppresses the contact bounce of mechanical switches

So far every LED has been either on or off. The next project gives the board a dimmer, so that "on" becomes a value from completely dark to fully bright.
