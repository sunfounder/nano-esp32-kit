.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

02 Automatic Night Light
========================

*You will make an LED switch itself on when the room gets dark, and stop it from
flickering at dusk.*

In this lesson, you will build:

* read a photoresistor in a divider, the same way chapter 1 did with the thermistor
* turn one number into an on/off decision, and make that decision stable
* set two thresholds so the lamp switches on and off at different brightness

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
    *   - :ref:`cpn_resistor`
        - \-
    *   - :ref:`cpn_led`
        - \-
    *   - :ref:`cpn_photoresistor`
        - \-

**Software Requirements**

No library is needed.

**Wiring**

The photoresistor sits in a divider with a 10 kohm resistor and the junction goes
to ``A0``. The LED goes to ``D2`` with its own 220 ohm resistor to ``GND``.

2. Code
-------


Open the sketch of this lesson, ``nanoesp32code/02_sensors/02_automatic_night_light/02_automatic_night_light.ino``, and
upload it.
**The sensor is the same idea as chapter 1.** Light changes a resistance, the
divider turns that into a voltage, and the ADC turns the voltage into a number.
Nothing new on the input side:

**One threshold is enough, but two make it behave.** With a single threshold a lamp
placed near a shadow flickers on and off as the light hovers around the value. Two
thresholds, a little further apart, remove that:

The gap between the two is called *hysteresis*. It costs nothing and it is the
difference between a demo and a device.

**A little averaging helps the ADC.** Four samples, then the decision:

The sketch of this lesson is listed below in full. Read it top to bottom once, then
come back to the experiment.

.. literalinclude:: ../_code/02_sensors/02_automatic_night_light/02_automatic_night_light.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.** One value at a time, then upload again.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - cup your hand over the light sensor
        - the LED comes on: that is the whole idea in one move
    *   - ``DARK_LEVEL`` ``1500`` → ``800``
        - the LED needs a much darker room before it lights
    *   - ``HYSTERESIS`` ``200`` → ``0``
        - at the exact threshold the LED flickers: that number exists to stop it
    *   - shine a phone torch at the sensor
        - the LED goes off, then comes back when you move the torch away


.. list-table::
    :widths: 40 60
    :header-rows: 1

    *   - Try this
        - What to watch for
    *   - cover the sensor with your hand
        - the number climbs, the lamp comes on
    *   - shine a phone light at it
        - the number drops, the lamp goes off — but only above ``LIGHT_OFF``
    *   - hover your hand so the light sits between the two thresholds
        - the lamp keeps its state: that is the whole point of hysteresis
    *   - set both thresholds equal
        - now it flickers, and you have reproduced the problem hysteresis solves

**Challenge.** Add a second LED and make the lamp fade in over two seconds instead
of switching: replace ``digitalWrite`` with a small loop of ``analogWrite`` values.

4. Troubleshooting
------------------

**The lamp never switches, although the numbers change.**
 * *Cause:* the thresholds are on the wrong side of the readings.
 * *Solution:* print the raw value in light and in shadow first; in this divider
   bright light gives the smaller number.

**The lamp switches on and off at almost the same brightness.**
 * *Cause:* the two thresholds are too close, or both were left equal.
 * *Solution:* keep them a few hundred counts apart — the difference between
   ``DARK_ON`` and ``LIGHT_OFF`` above.

**The readings jump by hundreds between samples.**
 * *Cause:* a bare ADC sample with a long wire.
 * *Solution:* keep the averaging loop, keep the wires short, and stay away from the
   motor and pump lessons while measuring light.

5. Summary
----------

* A photoresistor needs a divider, just like the thermistor: the ADC never sees a
  resistance directly.
* One threshold makes a switch; two thresholds make a device that behaves.
* Hysteresis is the cheapest robustness trick in this whole chapter.

Next you will apply the same threshold thinking to a sensor that reports *motion*
rather than light — and to the problem of a trigger that repeats too often.
