.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _push_button:

04 Push Button
==============

Until now the board only talked. In this project it starts to listen: a push button tells the board what *you* want, and the LED follows. This is the moment a circuit becomes an **input** device.

In this lesson, you will learn to:

* Wire a push button and read it with ``digitalRead()``
* Use a pull-up resistor that holds an input at 3.3 V
* Understand why a released button reads ``HIGH`` and a pressed button reads ``LOW``
* Act only when something changes, so the Serial Monitor stays readable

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
    *   - :ref:`cpn_button`
        - \-

**Software Requirements**

Same as in the first project of this chapter: **Arduino IDE 2.x**, the **Arduino ESP32 Boards** package, the board **Arduino Nano ESP32**, Serial Monitor at **115200 baud**.

**Wiring**

Keep the LED on ``D2`` and add the push button between ``D5`` and ``GND``. Add a **10 kohm** resistor between ``D5`` and ``3V3`` as a pull-up: it holds the pin at 3.3 V while the button is released, and the button pulls the pin down to ``GND`` when it is pressed. The sketch also switches on the internal pull-up, so the input is held high by both resistors.

.. list-table::
    :widths: 24 30 46
    :header-rows: 1

    *   - Nano ESP32
        - Component
        - Note
    *   - ``D2``
        - 220 ohm resistor -> LED anode
        - as in the previous project
    *   - LED cathode
        - ``GND``
        - short leg of the LED
    *   - ``3V3``
        - 10 kohm resistor, first leg
        - pull-up for the button pin
    *   - 10 kohm resistor, second leg
        - ``D5``
        - same node as the button
    *   - ``D5``
        - push button, first leg
        - the button sits across the middle of the breadboard
    *   - push button, second leg
        - ``GND``
        - any of the two remaining legs works

.. The wiring diagram of this project is not drawn yet. When the picture is ready,
.. save it as /img/wiring/wiring_button_led.png and replace this comment with:
..
.. image:: /img/wiring/wiring_button_led.png
    :width: 100%
    :align: center

2. Code
-------

#. Open ``04_push_button.ino`` (**File > Open**, folder ``01_basic/04_push_button``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud** and press the button a few times.

.. literalinclude:: ../_code/01_basic/04_push_button/04_push_button.ino
   :language: cpp
   :linenos:

**How It Works**

* A push button is a simple switch: its two legs are connected to each other only while you keep it pressed.
* ``pinMode(BUTTON_PIN, INPUT_PULLUP)`` does two things at once. It makes the pin an input, and it connects a resistor **inside** the chip between the pin and 3.3 V. That resistor is the reason the pin reads a defined value at all: without it, a pin that is connected to nothing would pick up noise and give random readings.
* Because of the pull-up, the pin reads ``HIGH`` while the button is released, and the button pulls it down to ``LOW`` when it is pressed. This is the opposite of what most beginners expect, which is why the sketch writes the comparison as ``digitalRead(BUTTON_PIN) == LOW``.
* ``digitalWrite(LED_PIN, pressed ? HIGH : LOW)`` is a short form of an ``if``/``else``. The LED simply follows the button, which is called a **level** control.
* The sketch prints only when ``pressed`` is different from the value of the previous pass. Printing on every pass would fill the Serial Monitor with hundreds of identical lines per second and hide the interesting moment.

3. Experiment
-------------

**Make it yours.** One value at a time, then upload again.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - hold the button down
        - the LED stays on while you press and off when you let go
    *   - ``delay(10)`` → ``200``
        - a quick tap can be missed: the loop reads the button less often
    *   - ``delay(10)`` → ``0``
        - the LED is steadier, because it is read more often
    *   - ``BUTTON_PIN`` ``D5`` → ``D4``
        - nothing happens: the code reads a different pin than your wire


.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Try this
        - What happens
    *   - Remove ``Serial.println`` from the ``if`` block
        - The LED still works; only the text disappears — the LED and the text are independent
    *   - Change the comparison to ``== HIGH``
        - The LED is now on while the button is **released**, because the pull-up resistor keeps the pin high
    *   - Add a second button on ``D6`` and light a second LED on ``D3``
        - Two independent inputs, which is how a game console starts
    *   - Hold the button and count the lines in the Serial Monitor
        - Only one line for the whole press: the sketch really acts on the change, not on the level

**Challenge.** Make the LED light up only when **both** buttons are pressed at the same time. Combine the two readings with ``&&`` and print which of the two buttons is missing.

4. Troubleshooting
------------------

**The LED is on all the time and goes off when I press the button**

* **Cause:** This is exactly what the pull-up does. A released button leaves the pin at 3.3 V, which the sketch reads as ``HIGH``.
* **Solution:** Nothing is broken — swap the branches in the sketch if you prefer the other behaviour: turn the LED on with ``LOW`` instead of ``HIGH`` in the pressed case.

**The reading jumps between pressed and released**

* **Cause:** The metal contacts of a button bounce against each other for a few milliseconds when they close, so the pin sees several fast changes.
* **Solution:** Ignore changes that arrive too quickly. Read ``millis()`` before you accept a new state and require, for example, 50 ms since the last accepted change. For a level control like this project, ``delay(10)`` at the end of ``loop()`` is usually enough.

**The button seems to do nothing at all**

* **Cause:** The button is plugged in across the trench of the breadboard, so its two legs are never connected to each other, or the second leg is not on ``GND``.
* **Solution:** Place the button so that two of its legs are on one side of the trench and the other two on the other side, then check with a jumper wire that one leg really reaches the ``GND`` pin of the expansion board header.

**The project works, but the Serial Monitor is full of text**

* **Cause:** The ``if`` statement that compares the state with the previous one was removed.
* **Solution:** Keep the ``lastPressed`` variable and print inside the ``if`` block only.

5. Summary
----------

Your board can now listen. This one small change — an input that changes the behaviour of an output — is the basis of every interactive device you will build.

* ``pinMode(pin, INPUT_PULLUP)`` makes a pin an input that is held at 3.3 V by an internal resistor, and this project adds an external 10 kohm pull-up as well
* A button to ``GND`` therefore reads ``LOW`` when it is pressed, while the pull-up (internal and external) keeps it ``HIGH`` when it is released
* ``digitalRead()`` returns the state of a pin, and ``? :`` turns that state into an output in one line
* Comparing the new reading with the previous one keeps a project and its log quiet

A button that controls an LED is already useful, but a button that *remembers* what happened — that is a switch. The tilt switch in the next project does exactly that.
