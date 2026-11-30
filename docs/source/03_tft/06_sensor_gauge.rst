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

* read the light sensor on ``A4`` and the DHT11 on ``D4``
* turn a raw reading into a percentage with ``map`` and ``constrain``
* draw a bar whose colour changes at 30 and 70 percent

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the 2.5 inch TFT panel that plugs into it
* light sensor (photoresistor) and a 10 kΩ resistor
* DHT11 temperature and humidity sensor

**Three steps to see it**

#. Install **Adafruit GFX Library**, **Adafruit ST7735 and ST7789 Library** and
   **DHT sensor library**.
#. Board: **Arduino Nano ESP32**, and **Tools → Pin Numbering → By Arduino pin**.
#. Light sensor: one leg to ``3V3``, the other to ``A4`` and to 10 kΩ to ``GND``.
   DHT11: ``VCC`` to ``3V3``, ``GND`` to ``GND``, ``DATA`` to ``D4``.

Then switch the expansion board **off**, upload, switch it **on**, and press **RESET**.

You should get a blue title bar, a big percentage, a bar and a line with the temperature.

.. note::

   ``A0`` and ``A1`` belong to the panel from this chapter on, which is why the light sensor
   moved to ``A4``. Any sensor from an earlier chapter that sat on ``A0`` has to move too.

.. note::

   **A pin that will bite later.** ``A0`` and ``A1`` belong to the panel, so the light sensor
   moved to ``A4``. That works here, but ``A4`` is on the chip's **second** analog unit, and
   that unit stops working once Wi-Fi is on - which is exactly what happens in the next
   chapter. A sensor that has to survive both the panel and the radio has only ``A2`` and
   ``A3`` left.

2. Code
-------

Open the sketch of this lesson, ``nanoesp32code/03_tft/06_sensor_gauge/06_sensor_gauge.ino``,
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
 * *Cause:* the 10 kΩ resistor is missing, so the sensor does not form a divider.
 * *Solution:* one leg to 3V3, the other to ``A4``, and 10 kΩ from ``A4`` to GND.

**``DHT11 not answering`` every time.**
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
