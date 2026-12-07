.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
06 Sensor Gauge
===============

*You will read the light sensor and the room temperature, and show them as one big number, a
bar that changes colour, and a line of small print.*

**What is new here.** A number on the Serial Monitor is data; a gauge is information. One
reading becomes a percentage, a length and a colour, and each says something the others do
not.

In this lesson, you will build:

* read the light sensor on ``A2`` and the DHT11 on ``D4``
* turn a raw reading into a percentage with ``map`` and ``constrain``
* draw a bar whose colour changes at 30 and 70 percent

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the 2.4 inch TFT panel that plugs into it
* phototransistor and a 5.1 kΩ resistor
* DHT11 temperature and humidity sensor

**Three steps to see it**

#. Install **SunFounder Nano ESP32 Extension** from *Tools → Manage Libraries*. It brings
   the graphics library the panel needs with it. Then install **DHT sensor library** for the
   temperature and humidity sensor.
#. Board: **Arduino Nano ESP32**, and **Tools → Pin Numbering → By Arduino pin**.
#. Light sensor: **short** leg to ``3V3``, **long** leg to ``A2`` and to the 5.1 kΩ
   resistor, whose other end goes to ``GND``.
   DHT11: ``VCC`` to ``3V3``, ``GND`` to ``GND``, ``DATA`` to ``D4``.

Then switch the expansion board **off**, upload, switch it **on**, and press **RESET**.

You should get a blue title bar, a big percentage, a bar and a line with the temperature.

.. note::

   ``A0`` and ``A1`` belong to the panel from this chapter on, which is why the light sensor
   sits on ``A2``. Any sensor from an earlier chapter that was on ``A0`` has to move too.

.. note::

   **Why A2 and not A4.** ``A4`` and ``A5`` are wired to the I²C bus, and they are also
   the chip's second analog unit, which stops working once Wi-Fi is on — a radio lesson would
   read zero from them. ``A2`` and ``A3`` stay usable next to both the panel and the radio.

2. Code
-------

Open the sketch of this lesson, ``03_tft/06_sensor_gauge/06_sensor_gauge.ino``,
and upload it.

**One thing to notice.** A raw reading needs two functions, not one. ``map`` stretches the
range and ``constrain`` clamps it, because a sensor at the end of its travel can read
slightly outside what you assumed:

.. code:: cpp

   int percent = constrain(map(raw, 0, 4095, 0, 100), 0, 100);

.. note::

   **Going deeper — only if you are curious.** The bar is a rectangle whose **width** is the
   value: ``map(percent, 0, 100, 0, barW)``. The colour is a separate rule on the same
   number, which is why length and colour can disagree on purpose. And
   ``readTemperature`` returns ``NAN`` when the DHT11 does not answer - printing ``NAN`` is
   worse than printing a message, so the sketch checks first.

.. literalinclude:: ../_code/03_tft/06_sensor_gauge/06_sensor_gauge.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - cover the light sensor with your hand
        - the number drops, the bar shortens and turns red below 30
    *   - the colour thresholds ``30`` and ``70`` → ``10`` and ``20``
        - almost everything is yellow now: the rule is yours
    *   - ``barH`` (the bar's height) ``30`` → ``60``
        - a fatter bar, and the labels below may collide with it
    *   - ``delay(2000)`` at the end of ``loop`` → ``200``
        - ten updates a second; the DHT11 cannot keep up and starts returning ``NAN``

**Then try a challenge.** Add a small tick at yesterday's average, so the bar shows not only
the value but whether it is above or below usual. One ``drawLine`` and one stored number.

4. Troubleshooting
------------------

**The light reading barely changes.**
 * *Cause:* the 5.1 kΩ resistor is missing, so the sensor does not form a divider.
 * *Solution:* short leg to ``3V3``, long leg to ``A2``, and 5.1 kΩ from ``A2`` to ``GND``.

**DHT11 not answering every time.**
 * *Cause:* the data pin is not ``D4``, or the sensor is powered from 5 V.
 * *Solution:* check the wiring; the DHT11 works at 3.3 V here.

**The bar has a white outline but no colour inside.**
 * *Cause:* the percentage is 0, so the filled width is 0.
 * *Solution:* that is correct; hold a light to the sensor to see the rest.

5. Summary
----------

You can now turn a sensor reading into something a person can read at a glance:

* ``map`` and ``constrain`` turn a raw number into a value the screen can use
* a bar is a rectangle; a colour is a rule about that value
* check for ``NAN`` before drawing a sensor reading

Next the same reading is kept over time: a chart that scrolls, with a peak marker and a grid.
