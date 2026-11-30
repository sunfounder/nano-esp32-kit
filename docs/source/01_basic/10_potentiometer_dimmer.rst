.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _potentiometer_dimmer:

10 Potentiometer Dimmer
=======================

A button tells the board *yes* or *no*. A potentiometer tells it *how much* — it is the first component in this course that produces a value instead of a state, and reading it opens the door to every sensor you will use later.

In this lesson, you will learn to:

* Wire a potentiometer as a voltage divider
* Read a voltage with ``analogRead()``
* Understand the 12-bit resolution of the Nano ESP32 (0 to 4095)
* Convert one value range into another with ``map()``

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

The two outer legs of the potentiometer go to ``3V3`` and ``GND``, and the middle leg — the wiper — goes to ``A0``. The LED stays on ``D2`` with its 220 ohm resistor.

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
        - the wiper, which follows the knob
    *   - ``D2``
        - 220 ohm resistor -> LED anode
        - as in the previous projects
    *   - LED cathode
        - ``GND``
        - short leg of the LED

.. The wiring diagram of this project is not drawn yet. When the picture is ready,
.. save it as /img/wiring/wiring_potentiometer_led.png and replace this comment with:
..
.. image:: /img/wiring/wiring_potentiometer_led.png
    :width: 100%
    :align: center

2. Code
-------

#. Open ``10_potentiometer_dimmer.ino`` (**File > Open**, folder ``01_basic/10_potentiometer_dimmer``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud** and turn the knob slowly from one end to the other.

.. literalinclude:: ../_code/01_basic/10_potentiometer_dimmer/10_potentiometer_dimmer.ino
   :language: cpp
   :linenos:

**How It Works**

* A potentiometer is a resistor with a moving contact. Between the two outer legs there is always the full resistance, and the wiper picks a point along it. The result is a **voltage divider**: the wiper sits somewhere between 0 V and 3.3 V, depending on the position of the knob.
* The Nano ESP32 does not measure a voltage directly. An **ADC** (analogue to digital converter) compares the voltage on the pin with the 3.3 V reference and returns a number. ``analogReadResolution(12)`` selects 12 bits, so the result runs from ``0`` (0 V) to ``4095`` (3.3 V) and every step is about 0.8 mV.
* ``map(adcValue, 0, 4095, 0, 255)`` rescales the reading. ``analogWrite()`` expects 0 to 255, while the ADC returns 0 to 4095 — the same physical position has to be expressed in two different scales.
* The sketch uses **A0**. The analogue pins ``A0`` to ``A3`` belong to the ADC1 unit of the ESP32-S3 and always work, while ``A4`` to ``A7`` belong to ADC2, which cannot be used while Wi-Fi is active. This is why the kit uses ``A0`` to ``A3`` for analogue inputs throughout the course.
* ``delay(100)`` at the end of ``loop()`` is a compromise: fast enough for the eye to see the LED follow the knob, slow enough for the Serial Monitor to remain readable.

3. Experiment
-------------

**Make it yours.** One value at a time, then upload again.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - turn the knob slowly from one end to the other
        - the LED goes from off to full over the whole turn
    *   - ``PWM_MAX`` ``255`` → ``80``
        - full brightness at only a third of the turn: the top of the range is wasted
    *   - watch the Serial Monitor
        - it prints the raw 0 to 4095 value and the 0 to 255 duty side by side
    *   - turn it fast
        - the LED follows at once - reading and writing happen in one loop


.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Try this
        - What happens
    *   - Print the value of ``duty`` instead of ``adcValue``
        - The numbers now run from 0 to 255, the scale that ``analogWrite()`` uses
    *   - Change ``LED_PIN`` from ``D2`` to ``D3`` and move the wire
        - Exactly the same behaviour on a different pin
    *   - Turn the knob to the middle and read the Serial Monitor
        - The value sits around 2048 — half of 4095, which is half of 3.3 V
    *   - Remove the ``GND`` connection of the potentiometer
        - The readings become random, because the wiper is no longer part of a divider
    *   - Replace ``map()`` with ``adcValue / 16``
        - Nearly the same result, because 4096 divided by 16 is 256 — a good way to see what ``map()`` does

**Challenge.** Use the potentiometer as a time control: let the LED blink, and let the knob set the interval between 50 ms and 1000 ms. Print the current interval in the Serial Monitor.

4. Troubleshooting
------------------

**The LED flickers instead of following the knob smoothly**

* **Cause:** The ADC reading is never perfectly still; the last digits jump by a few counts.
* **Solution:** Average a few readings before you use them — read the pin eight times in a loop, add the values up and divide by eight. The PWM Control project of this chapter shows the code.

**The LED is always on, or always off**

* **Cause:** The wiper is connected to ``3V3`` or ``GND`` instead of ``A0``, or the two outer legs are not connected to the rails at all.
* **Solution:** Compare your wiring with the table: the outer legs carry the fixed voltage, only the middle leg goes to the pin.

**The readings jump to 4095 when I touch the wires**

* **Cause:** Your body carries a small charge and the wiper input is very sensitive. A wire that is only loosely pushed in picks that up.
* **Solution:** Press the legs firmly into the breadboard and keep your fingers away from the wiper connection while you turn the knob.

**The value changes in the wrong direction**

* **Cause:** The two outer legs are swapped, so turning clockwise reduces the voltage instead of raising it.
* **Solution:** Swap the two outer legs, or invert the value in the sketch with ``4095 - adcValue``.

5. Summary
----------

You can now read the world instead of only switching it. This is the difference between a lamp and a device that reacts to its environment.

* A potentiometer is a voltage divider: the wiper delivers a voltage between 0 V and 3.3 V
* ``analogRead()`` turns that voltage into a number; with 12 bits it is 0 to 4095
* ``map()`` moves a value from one range to another — from the ADC scale to the PWM scale here
* Use ``A0`` to ``A3`` for analogue inputs; ``A4`` to ``A7`` fail as soon as Wi-Fi is switched on

The next project replaces your hand on the knob with light: the same reading technique, but the voltage now comes from a photoresistor.
