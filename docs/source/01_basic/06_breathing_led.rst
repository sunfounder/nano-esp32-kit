.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _breathing_led:

06 Breathing LED
================

An LED has more than two states. By switching a pin on and off very quickly, the board can make an LED look half lit, almost dark or fully bright — the same trick that dims the screen of your phone. This project uses it to make an LED "breathe".

In this lesson, you will learn to:

* Generate a PWM signal with ``analogWrite()``
* Understand the difference between a digital and a PWM output
* Build a smooth fade with a ``for`` loop
* Recognise why the eye sees a brightness instead of a flicker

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

The circuit is the same as in the blinking LED project: the LED hangs on ``D2`` with its 220 ohm resistor.

.. list-table::
    :widths: 24 30 46
    :header-rows: 1

    *   - Nano ESP32
        - Component
        - Note
    *   - ``D2``
        - 220 ohm resistor -> LED anode
        - long leg of the LED at the resistor
    *   - LED cathode
        - ``GND``
        - short leg of the LED

.. The wiring diagram of this project is not shared with the blinking LED project yet.
.. When the two pictures exist, use /img/wiring/wiring_led.png here as well:
..
.. image:: /img/wiring/wiring_led.png
    :width: 100%
    :align: center

2. Code
-------

#. Open ``06_breathing_led.ino`` (**File > Open**, folder ``01_basic/06_breathing_led``).
#. Check the board and the port, then click **Upload**.
#. Watch the LED: it fades up and down once every few seconds.

.. literalinclude:: ../_code/01_basic/06_breathing_led/06_breathing_led.ino
   :language: cpp
   :linenos:

**How It Works**

* ``digitalWrite()`` knows only two states. ``analogWrite(pin, value)`` knows 256: ``0`` means always off, ``255`` means always on, and everything in between is a **duty cycle**, the percentage of each period in which the pin is high.
* The pin does not output a lower voltage. It still switches between 0 V and 3.3 V, but it does so about a thousand times per second. Half of the time on and half of the time off delivers half of the energy, and your eye averages that into "half as bright".
* The ``for`` loop counts ``duty`` from 0 up to 255 and writes each value to the pin. ``STEP_DELAY`` is the pause between two steps: 8 ms times 256 steps is about two seconds for one fade, which is exactly the calm rhythm of a breath.
* The second loop counts backwards, so the LED fades out again. Two loops and one variable are all it takes.
* Only the **average** energy matters, not the shape of the signal. That is why the same code works for dimming a lamp, controlling the speed of a motor or setting the position of a servo.

3. Experiment
-------------

**Make it yours.** One value at a time, then upload again.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``STEP_DELAY`` ``8`` → ``30``
        - one breath takes much longer; the same 255 steps, spread out
    *   - ``STEP_DELAY`` ``8`` → ``1``
        - the breathing becomes a fast flicker you cannot follow
    *   - ``MAX_DUTY`` ``255`` → ``80``
        - the LED never reaches full brightness: a dimmer breath
    *   - watch the Serial Monitor
        - it prints the duty value: that number is the brightness


.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Try this
        - What happens
    *   - Change ``STEP_DELAY`` to ``2``
        - The breathing becomes much faster and starts to look nervous
    *   - Change ``STEP_DELAY`` to ``40``
        - A slow, deep breath of about ten seconds
    *   - Change the loop to count only from ``0`` to ``100``
        - The LED never reaches full brightness, because the duty cycle stops at about 40 %
    *   - Add a second LED on ``D3`` and let it fade in while the first one fades out
        - Two PWM channels that are the mirror image of each other
    *   - Replace ``analogWrite()`` with ``digitalWrite(pin, HIGH)`` inside the loop
        - The fading disappears; the LED is simply on all the time

**Challenge.** Make the LED breathe like a real heartbeat: two fast, bright pulses followed by a long pause. Keep the fading code in a function of its own and call it twice per beat.

4. Troubleshooting
------------------

**The LED does not fade, it only switches between bright and dark**

* **Cause:** ``analogWrite()`` was replaced by ``digitalWrite()``, or the value written is always ``0`` or ``255``.
* **Solution:** Check that the sketch writes ``duty`` — the counting variable — and not a fixed number.

**The fade is not smooth but jumps in steps**

* **Cause:** Every duty cycle value is visible as a small jump when the steps follow each other too slowly.
* **Solution:** Lower ``STEP_DELAY``. Around 4 to 10 ms per step the 256 steps blend into one movement.

**The LED is dim all the time, even at the top of the fade**

* **Cause:** A resistor with too high a value is in the circuit, or the LED is a blue or white type with a forward voltage close to 3.3 V.
* **Solution:** Use a 220 ohm resistor for red, yellow and green LEDs. Blue and white LEDs need a little more forward voltage, so they are naturally dimmer on a 3.3 V board — that is normal and not a fault.

**The board seems to pause at the start of the fade**

* **Cause:** The first values of the fade are simply not bright enough to be visible.
* **Solution:** Start the loop at a value around 20 instead of 0, or leave the first steps out of the fade.

5. Summary
----------

You have turned a two-state pin into a dimmer. This one function, ``analogWrite()``, is behind brightness, speed and volume in almost every project of this course.

* ``analogWrite(pin, 0…255)`` controls the average energy on a pin, not its voltage
* A ``for`` loop with a small delay turns a list of values into a smooth movement
* The eye averages fast changes, which is why PWM looks like an analogue value
* Only five PWM signals can be generated at the same time on this board — enough for this course, but worth remembering

The next project puts three PWM channels side by side, one for each colour of an RGB LED, and mixes them into every colour you can think of.
