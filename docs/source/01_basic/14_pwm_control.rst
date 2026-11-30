.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _pwm_control:

14 PWM Control
==============

The potentiometer dimmer project already used PWM, but it treated ``analogWrite()`` as a black box. This project opens the box: what does a duty cycle of 128 really mean, how long is the pin actually high, and why does a jumping sensor value make an LED flicker?

In this lesson, you will learn to:

* Describe a PWM signal by its duty cycle and its frequency
* Convert a 12-bit ADC reading into an 8-bit PWM value
* Steady a noisy sensor reading by averaging several samples
* See the current state of a signal in the Serial Monitor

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
    *   - :ref:`cpn_potentiometer`
        - \-

**Software Requirements**

Same as in the first project of this chapter: **Arduino IDE 2.x**, the **Arduino ESP32 Boards** package, the board **Arduino Nano ESP32**, Serial Monitor at **115200 baud**.

**Wiring**

Exactly as in the potentiometer dimmer project: the potentiometer on ``A0``, the LED on ``D2``.

.. list-table::
    :widths: 24 30 46
    :header-rows: 1

    *   - Nano ESP32
        - Component
        - Note
    *   - ``3V3``
        - potentiometer, outer leg 1
        - either end works
    *   - ``GND``
        - potentiometer, outer leg 2
        - the other end
    *   - ``A0``
        - potentiometer, middle leg
        - the wiper
    *   - ``D2``
        - 220 ohm resistor -> LED anode
        - as in the previous projects
    *   - LED cathode
        - ``GND``
        - short leg of the LED

.. The wiring diagram of this project is the same as for the potentiometer dimmer:
.. /img/wiring/wiring_potentiometer_led.png

2. Code
-------

#. Open ``14_pwm_control.ino`` (**File > Open**, folder ``01_basic/14_pwm_control``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud** and turn the knob slowly.

.. literalinclude:: ../_code/01_basic/14_pwm_control/14_pwm_control.ino
   :language: cpp
   :linenos:

**How It Works**

* A PWM signal is described by two numbers. The **duty cycle** is the percentage of each period in which the pin is high; the **frequency** is how many periods fit into one second. ``analogWrite()`` keeps the frequency at about 1 kHz and lets you set the duty cycle between 0 and 255.
* At a duty cycle of 128 the pin is high for half of every period. With a period of 1000 µs that is 500 µs on and 500 µs off, which is exactly what the sketch prints as the on-time.
* The ADC and PWM use different scales: 12 bits on the input side (0 to 4095) and 8 bits on the output side (0 to 255). ``map()`` bridges the two, and the sketch shrinks the result into a percentage for the printout.
* The averaging loop reads the pin ``SAMPLES`` times with a short pause and divides the sum. Random noise cancels out while the real signal stays, so the LED stops flickering on the last digit of the ADC.
* The bar of ``#`` characters is a trick worth remembering: a series of readings is much easier to judge as a picture than as a column of numbers. Use it whenever you tune a threshold.

3. Experiment
-------------

**Make it yours.** One value at a time, then upload again.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - turn the knob and watch the Serial Monitor
        - the raw value and the duty are printed together: one is input, one is output
    *   - ``SAMPLES`` ``8`` → ``1``
        - the duty jumps around more: averaging is what steadied it
    *   - ``SAMPLES`` ``8`` → ``32``
        - smoother but slower to respond, like a knob with a heavy feel
    *   - ``PWM_MAX`` ``255`` → ``150``
        - the LED reaches only about half brightness at full turn


.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Try this
        - What happens
    *   - Set ``SAMPLES`` to ``1``
        - The duty cycle jumps between neighbouring values, and the LED flickers slightly
    *   - Set ``SAMPLES`` to ``64``
        - Very steady, but the LED now reacts noticeably late to the knob
    *   - Change the bar to 40 characters
        - A finer resolution of the same reading
    *   - Add a second LED on ``D3`` and write ``255 - duty`` to it
        - The two LEDs are always the mirror image of each other
    *   - Print ``onTimeUs`` instead of the percentage
        - The value in microseconds makes the meaning of the duty cycle very concrete

**Challenge.** Build a "smooth dimmer": the LED follows the knob, but never jumps. Keep the previous duty cycle in a variable and move it towards the new value by at most one step per pass. You have just written your first filter.

4. Troubleshooting
------------------

**The LED never reaches full brightness**

* **Cause:** The value is written as a percentage between 0 and 100 instead of the PWM range 0 to 255.
* **Solution:** Write ``duty`` — the value between 0 and 255 — to the pin. Only the printout should be a percentage.

**The brightness jumps in visible steps while turning the knob**

* **Cause:** 8-bit PWM has 256 steps over the full range, and a small turn of the knob covers many of them at once.
* **Solution:** Turn the knob more slowly, or average more samples — the jump comes from the knob, not from the PWM.

**The Serial Monitor cannot keep up with the output**

* **Cause:** Printing at full speed fills the buffer faster than the screen can display it, especially at 115200 baud.
* **Solution:** Increase the ``delay()`` at the end of ``loop()`` to 200 or 300 ms; the data are for reading, not for control.

**The value stays at 0 no matter how I turn the knob**

* **Cause:** The wiper is connected to ``GND`` instead of ``A0``, or the pin was written as a number that does not exist on this board.
* **Solution:** Use ``A0`` and check the wiring once more. Remember that this board has no pin called ``5`` for analogue input — the analogue pins are ``A0`` to ``A7``.

5. Summary
----------

You now know what happens inside ``analogWrite()``, and you know how to make a noisy reading usable.

* A PWM signal is described by its duty cycle (how long the pin is high) and its frequency (how often the period repeats)
* ``analogWrite()`` takes values from 0 to 255 and keeps the frequency at about 1 kHz
* Averaging several ADC samples removes noise, at the price of a slightly slower reaction
* A text bar in the Serial Monitor turns a stream of numbers into something you can judge at a glance

Only one project is left in this chapter, and it brings everything together: a sensor, an output, a state that the device remembers, and a case where something has to go wrong.


.. image:: /img/wiring/wiring_potentiometer_led.png
    :width: 100%
    :align: center