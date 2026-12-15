.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _sensor_gauge:

06 Sensor Gauge
===============

*You will read the light sensor and the room temperature, and show them as one big number, a
bar that changes colour, and a line of small print.*

**What is new here.** A number on the Serial Monitor is data; a gauge is information. One
reading becomes a percentage, a length and a colour, and each says something the others do not.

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

    *   - Arduino Nano ESP32 + Nano ESP32 Camera Extension Board
        - \-
    *   - the 2.4-inch TFT panel, already mounted on that board
        - \-
    *   - :ref:`cpn_breadboard`
        - \-
    *   - :ref:`cpn_wires`
        - \-
    *   - :ref:`cpn_resistor`
        - \-
    *   - :ref:`cpn_phototransistor`
        - \-
    *   - :ref:`cpn_humiture_sensor`
        - \-

Two resistors: **5.1 kΩ** for the light divider, and **10 kΩ** as the DHT11's pull-up. The DHT11
in this kit is the **bare four-pin sensor**, not a breakout board, so that pull-up is part of the
circuit.

**Software Requirements**

Install **SunFounder Nano ESP32 Extension** and **DHT sensor library** (Adafruit) from
**Tools > Manage Libraries**. The first brings the graphics library the panel needs, the second is
what talks to the temperature and humidity sensor. :doc:`/get_start/libraries` lists every library
the course uses.

The rest of the one-time setup — the board package, the board selection and pin numbering — is on
:doc:`/get_start/first_run`.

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

Hold the DHT11 with the grille facing you and the pins pointing down; pin 1 is then on the left.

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
    *   - DHT11 pin 1 (VDD)
        - ``3V3``
        - the sensor reads happily at 3.3 V
    *   - DHT11 pin 2 (DATA)
        - ``D4`` **and** the 10 kΩ resistor
        - the pull-up runs from this point to ``3V3``
    *   - DHT11 pin 3
        - nothing
        - not connected - leave it alone
    *   - DHT11 pin 4 (GND)
        - a ``GND`` socket
        - shared ground

.. image:: /img/wiring/wiring_sensor_gauge.png
    :width: 100%
    :align: center
    :alt: Phototransistor on A2 with its 5.1 kohm resistor, and the DHT11 with a 10 kohm pull-up on D4, both on the breadboard beside the expansion board

.. note::

    **Why not A0 or A1.** Those two carry the panel's data/command and clock lines, and every
    sketch in this chapter sets the panel up, so the light sensor cannot sit there. The sketch
    uses ``A2``.

2. Code
-------

#. Open the sketch: **File > Open**, then ``03_tft/06_sensor_gauge/06_sensor_gauge.ino`` in the
   code you downloaded.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**, then cover the light sensor with your hand.

**Expected result**

.. code-block:: text

   Sensor Gauge
   reading every 2 seconds
   light 2140 raw = 52 %, 23.4 C, 46.0 %RH
   light 980 raw = 23 %, 23.4 C, 46.0 %RH

.. figure:: img/sensor_gauge.png
    :width: 100%
    :align: center

    The gauge at 52 percent, reconstructed from the sketch's own coordinates: yellow because the
    reading is between 30 and 70, and the ticks at 25, 50 and 75.

The monitor carries the raw value, the percentage, and both sensor readings; the panel keeps only
what a person can read at a glance. Cover the sensor and the number falls, the bar shortens and
turns red below 30; uncover it and it climbs back. The light percentage belongs to your room, and
the DHT11 decides the rest.

.. literalinclude:: ../_code/03_tft/06_sensor_gauge/06_sensor_gauge.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, panel in landscape,
                           cleared to black, DHT11 started on D4
   loop      ->  read A2, map it to 0 ... 100 % and clamp it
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
number, which is why length and colour can disagree on purpose. The three white ticks are
``drawLine`` calls at 25, 50 and 75 percent, drawn after the fill so they stay visible over the
colour:

.. code-block:: cpp

   int filled = map(percent, 0, 100, 0, barW);
   uint16_t colour = percent < 30 ? ST77XX_RED : (percent < 70 ? ST77XX_YELLOW : ST77XX_GREEN);
   ext.display.fillRect(barX, barY, filled, barH, colour);

**A silent sensor is a case, not an error.** ``readTemperature`` returns ``NAN`` when the DHT11
does not answer, and printing ``NAN`` on a gauge is worse than printing a message:

.. code-block:: cpp

   if (isnan(humidity) || isnan(celsius)) {
     ext.display.print("DHT11 not answering");
   } else {
     ext.display.printf("%.0f C   %.0f %%RH", celsius, humidity);
   }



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
        - the light bar keeps moving ten times a second, but the temperature and humidity stop
          changing: the library hands back the last reading until two seconds have passed
    *   - unplug the DHT11 pin 2 wire while the sketch runs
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

* **Cause:** the 10 kΩ pull-up is missing, ``DATA`` is not on ``D4``, or the sensor has no supply -
  ``readTemperature`` returns ``NAN`` in all three cases.
* **Solution:** pin 1 to ``3V3``, pin 2 to ``D4`` with 10 kΩ from that same point to ``3V3``, pin 4
  to a ``GND`` socket, pin 3 left alone. The sensor works at 3.3 V here, so 5 V is not the fix.

**The bar has a white outline but no colour inside.**

* **Cause:** the percentage is 0, so the filled width is 0.
* **Solution:** that is correct behaviour, not a fault; hold a light to the sensor to see the rest
  of the bar.

**The gauge redraws but the number never changes.**

* **Cause:** the reading is stuck at one end - the sensor is either in the dark or the divider is
  open.
* **Solution:** wave your hand over the sensor and watch the raw value in the monitor. A raw value
  that never moves is a wiring problem, not a drawing one.

5. Summary
----------

You can now turn a sensor reading into something a person can read at a glance:

* ``map`` and ``constrain`` turn a raw number into a value the screen can use
* a bar is a rectangle; a colour is a rule about that value
* check for ``NAN`` before drawing a sensor reading

Next the same reading is kept over time: a chart that scrolls, with a peak marker and a grid.
