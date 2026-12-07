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

.. list-table::
    :widths: 30 20
    :header-rows: 1

    *   - COMPONENT
        - PURCHASE LINK

    *   - Arduino Nano ESP32 + Nano ESP32 Expansion Board
        - \-
    *   - the 2.4 inch TFT panel, already mounted on that board
        - \-
    *   - :ref:`cpn_breadboard`
        - \-
    *   - :ref:`cpn_wires`
        - \-
    *   - :ref:`cpn_resistor`
        - \-
    *   - Phototransistor
        - \-
    *   - :ref:`cpn_humiture_sensor`
        - \-

One **5.1 kohm** resistor for the light sensor. The DHT11 module carries its own pull-up on
the little board, so nothing else goes on the breadboard.

**Software Requirements**

Install **SunFounder Nano ESP32 Extension** from *Tools → Manage Libraries*; it brings the
graphics library the panel needs with it. Then install **DHT sensor library** by Adafruit,
which is what talks to the temperature and humidity sensor.

**Pins the panel occupies**

The panel is part of the expansion board, so nothing is wired to it. It keeps these four pins,
which are therefore not available to anything else in this chapter:

.. list-table::
    :widths: 26 26 48
    :header-rows: 1

    *   - Silkscreen
        - Arduino pin
        - Role
    *   - ``D13``
        - 13
        - chip select
    *   - ``A0``
        - 17
        - data / command
    *   - ``A1``
        - 18
        - SPI clock
    *   - ``B0``
        - 14
        - SPI data out

**Wiring**

.. list-table::
    :widths: 26 26 48
    :header-rows: 1

    *   - From
        - To
        - Note
    *   - ``3V3``
        - phototransistor, **short** leg
        - the collector
    *   - phototransistor, **long** leg
        - ``A2`` **and** the 5.1 kΩ resistor
        - the emitter; all three in the same row
    *   - other leg of the resistor
        - a ``GND`` socket
        - turns the light-driven current into a voltage
    *   - DHT11 ``VCC``
        - ``3V3``
        - this module reads happily at 3.3 V
    *   - DHT11 ``GND``
        - a ``GND`` socket
        - shared ground
    *   - DHT11 ``DATA``
        - ``D4``
        - one wire, no resistor needed

.. note::

    **Why A2 and not A0 or A4.** ``A0`` and ``A1`` belong to the panel from this
    chapter on. ``A4`` and ``A5`` are wired to the I²C bus *and* are the chip's second analog
    unit, which stops working once Wi-Fi is on - the IoT chapter would read zero from them.
    ``A2`` and ``A3`` are the two analog pins that survive both.

**Running it**

#. Install the two libraries above.
#. Board: **Arduino Nano ESP32**, and **Tools → Pin Numbering → By Arduino pin**.
#. Switch the expansion board **off**, upload, switch it **on**, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**, then cover the sensor with your hand.

2. Code
-------

Open the sketch of this lesson, ``03_tft/06_sensor_gauge/06_sensor_gauge.ino``, and upload it.

**Program flow**

.. code-block:: text

   setup()  ->  serial, bring up the panel, clear it
            ->  start the DHT11 on D4
   loop()   ->  read A2, map it to 0 ... 100 % and clamp it
            ->  read temperature and humidity from the DHT11
            ->  draw the gauge: title bar, big number, bar, colour, ticks
            ->  print the temperature and humidity, or a message if the sensor is silent
            ->  wait 2 s and do it again

**Two functions, not one.** ``map`` stretches the range and ``constrain`` clamps it, because a
sensor at the end of its travel can read slightly outside what you assumed:

.. code-block:: cpp

   int raw = analogRead(LIGHT_PIN);
   int percent = constrain(map(raw, 0, 4095, 0, 100), 0, 100);

**The bar is a rectangle whose width is the value.** The colour is a second rule on the same
number, which is why length and colour can disagree on purpose:

.. code-block:: cpp

   int filled = map(percent, 0, 100, 0, barW);
   uint16_t colour = percent < 30 ? ST77XX_RED : (percent < 70 ? ST77XX_YELLOW : ST77XX_GREEN);
   ext.display.fillRect(barX, barY, filled, barH, colour);

**A silent sensor is a case, not an error.** ``readTemperature`` returns ``NAN`` when the
DHT11 does not answer, and printing ``NAN`` on a gauge is worse than printing a message:

.. code-block:: cpp

   if (isnan(humidity) || isnan(celsius)) {
     ext.display.print("DHT11 not answering");
   } else {
     ext.display.printf("%.0f C   %.0f %%RH", celsius, humidity);
   }

.. literalinclude:: ../_code/03_tft/06_sensor_gauge/06_sensor_gauge.ino
   :language: cpp
   :linenos:

**Expected result**

.. code-block:: text

   Sensor Gauge
   reading every 2 seconds
   light 2140 raw = 52 %, 23.4 C, 46.0 %RH
   light 980 raw = 23 %, 23.4 C, 46.0 %RH

The panel shows a blue title bar, ``52%`` in a large font, a yellow bar filled a little past
half, and the temperature and humidity in small print underneath. Cover the sensor and the
number falls, the bar shortens and turns red below 30; uncover it and it climbs back. The
numbers here are illustrative - your room decides the light percentage, and the DHT11 decides
the rest.

3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and watch the panel.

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
    *   - ``delay(2000)`` at the end of ``loop()`` → ``200``
        - ten updates a second; the DHT11 cannot keep up and starts returning ``NAN``
    *   - unplug the DHT11 ``DATA`` wire while the sketch runs
        - the gauge keeps drawing, and the small print says ``DHT11 not answering``

**Try it yourself.** No upload needed. Breathe on the DHT11 and watch the humidity line move
while the light percentage does not - two sensors, two independent numbers, one screen. That is
the whole reason a gauge beats a Serial Monitor: both values are visible at once.

**Challenge.** Add a small tick at yesterday's average, so the bar shows not only the value but
whether it is above or below usual. One ``drawLine`` and one stored number.

4. Troubleshooting
------------------

**The light reading barely changes.**

* **Cause:** the 5.1 kΩ resistor is missing, so the sensor does not form a divider.
* **Solution:** short leg to ``3V3``, long leg to ``A2``, and 5.1 kΩ from ``A2`` to ``GND``.

**The small print says DHT11 not answering.**

* **Cause:** the data wire is not on ``D4``, or the module has no supply - ``readTemperature`` returns ``NAN`` in both cases.
* **Solution:** check ``DATA`` on ``D4``, ``VCC`` on ``3V3`` and a shared ground. The DHT11 works at 3.3 V here, so 5 V is not the fix.

**The bar has a white outline but no colour inside.**

* **Cause:** the percentage is 0, so the filled width is 0.
* **Solution:** that is correct behaviour, not a fault; hold a light to the sensor to see the rest of the bar.

**The gauge redraws but the number never changes.**

* **Cause:** the reading is stuck at one end - the sensor is either in the dark or the divider is open.
* **Solution:** wave your hand over the sensor and watch the raw value in the monitor. A raw value that never moves is a wiring problem, not a drawing one.

5. Summary
----------

You can now turn a sensor reading into something a person can read at a glance:

* ``map`` and ``constrain`` turn a raw number into a value the screen can use
* a bar is a rectangle; a colour is a rule about that value
* check for ``NAN`` before drawing a sensor reading

Next the same reading is kept over time: a chart that scrolls, with a peak marker and a grid.
