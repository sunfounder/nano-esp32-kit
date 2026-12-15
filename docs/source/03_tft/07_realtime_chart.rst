.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _realtime_chart:

07 Real-Time Data Chart
=======================

*You will plot the light sensor as a line that scrolls across the screen, with a grid to read it
against and a dot on the highest value so far.*

**What is new here.** A gauge shows one moment; a chart shows a history. History needs a place to
keep the last readings, and redrawing from that memory is what makes the chart cheap.

In this lesson, you will build:

* keep the last 320 readings in an array, oldest first - a minute of light at five samples a second
* turn each reading into a pixel with one function, so the grid, the line and the peak agree
* mark the peak, and watch it move as the light changes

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

One **5.1 kohm** resistor. The light projects before this one use the same part and the same value,
so a reader who did them already has the circuit.

**Software Requirements**

Install **SunFounder Nano ESP32 Extension** from **Tools > Manage Libraries**. It brings the
graphics library the panel needs with it, and this lesson needs nothing else.
:doc:`/get_start/libraries` lists every library the course uses.

The rest of the one-time setup, the board package and the pin numbering, is on
:doc:`/get_start/first_run`.

**Pins the panel occupies**

The panel is part of the expansion board, so nothing is wired to it. It keeps these four pins, which
are therefore not available to anything else in this chapter:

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

The phototransistor is the sensor of the light projects: the **short** leg is the collector and goes
to ``3V3``, the **long** leg goes to ``A2`` and to the 5.1 kohm resistor, whose other end reaches
``GND``.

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
        - ``A2`` **and** the 5.1 kohm resistor
        - the emitter; all three in the same row
    *   - other leg of the resistor
        - a ``GND`` socket
        - turns the light-driven current into a voltage

.. image:: /img/wiring/wiring_realtime_chart.png
    :width: 100%
    :align: center
    :alt: Phototransistor on the breadboard: short leg to 3V3, long leg to A2 and through the 5.1 kohm resistor to GND

.. note::

    **Why not A0 or A1.** Those two carry the panel's data/command and clock lines, and every sketch
    in this chapter sets the panel up, so the light sensor cannot sit there. The sketch uses ``A2``.

2. Code
-------

#. Open the sketch: **File > Open**, then ``03_tft/07_realtime_chart/07_realtime_chart.ino`` in the
   code you downloaded.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**, then cover the light sensor with your hand.

**Expected result**

.. code-block:: text

   Real-Time Chart
   sampling every 200 ms
   52 %
   51 %
   49 %
   23 %

.. figure:: img/realtime_chart.png
    :width: 100%
    :align: center

    The chart after a minute of sampling, reconstructed from the sketch's own coordinates:
    one point per column, the grid every 25 percent, and the peak dot with its value.

The panel shows a blue title bar reading ``Light over time``, five horizontal grid lines labelled 100
down to 0 on the left, a green line that enters from the right edge and creeps leftwards, and a
yellow dot on the highest sample with ``peak`` and its value beside it. The plot is mostly empty at
first on purpose: the line enters from the right edge and needs 320 samples - a minute at five a
second - to reach the left one. The percentages belong to your room, so the
numbers above are illustrative.

.. literalinclude:: ../_code/03_tft/07_realtime_chart/07_realtime_chart.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, panel in landscape,
                           the title bar and the grid drawn once
   loop      ->  read A2, map it to 0 ... 100 % and clamp it
             ->  append it to the history array, dropping the oldest when the array is full
             ->  wipe the line that is on the panel, then draw the new one and the peak dot
             ->  print the percentage, wait 200 ms

**The history array is the chart.** One reading per pixel column, oldest first, so a full array is
one pixel wide for every column of the plot. When the array is full, every new sample shifts the
whole thing down by one, and that shift is the scroll:

.. code-block:: cpp

   if (count < SAMPLES) {
     history[count++] = percent;
   } else {
     for (int i = 1; i < SAMPLES; i++) history[i - 1] = history[i];
     history[SAMPLES - 1] = percent;
   }

**One function decides where a value goes.** ``valueToY`` converts a percentage into a pixel row, and
the grid, the line and the peak dot all go through it. That is why they cannot disagree about where
50 percent is:

.. code-block:: cpp

   int valueToY(int value, int H) {
     int top = 34;
     int bottom = H - 8;
     return bottom - map(constrain(value, 0, 100), 0, 100, 0, bottom - top);
   }

**The line is a hundred short segments, and that is enough.** The library has no polyline, so the
line is one ``drawLine`` per adjacent pair of samples. The peak is found in the same pass, which is
why it costs no second loop:

.. code-block:: cpp

   int y1 = valueToY(history[i > 0 ? i - 1 : 0], H);
   int y2 = valueToY(history[i], H);
   ext.display.drawLine(x - 1, y1, x, y2, ST77XX_GREEN);
   if (history[i] > peak) { peak = history[i]; peakX = x; }

**Only the line is redrawn.** The frame - the title bar and the grid - is drawn once in ``setup``.
Each pass wipes the line that is on the panel and draws the new one over it, so nothing ever fills
the screen again. That fill was what made the whole panel blink five times a second:

.. code-block:: cpp

   for (int i = 1; i < drawnCount; i++) {
     int x = W - 1 - (drawnCount - 1 - i);
     ext.display.drawLine(x - 1, valueToY(drawn[i - 1], H), x, valueToY(drawn[i], H), ST77XX_BLACK);
   }
   drawGrid();                      // the wipe cut through it

**Two copies of the data, for one reason.** ``history`` is the chart; ``drawn`` is the line that is
on the glass right now. The panel cannot be read back, so without the second copy there would be
nothing to erase - which is also why the last thing each pass does is copy one into the other.



3. Experiment
-------------

**Vary one thing at a time.** Upload after each change and watch the panel rather than the monitor:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``SAMPLES`` ``320`` → ``60``
        - a twelve-second window instead of a minute: the line reaches the left edge in twelve seconds and scrolls five times faster
    *   - ``delay(200)`` → ``20``
        - ten times the data per second: the line is smoother, and the same 120 samples now cover 2.4 seconds instead of 24
    *   - ``ST77XX_GREEN`` → ``ST77XX_MAGENTA``
        - the line changes colour; the grid and the peak dot do not, because they are drawn by other calls
    *   - ``i <= 4`` (the grid loop) → ``i <= 1``
        - only the top and bottom lines remain, and a value in the middle is now hard to read
    *   - the peak dot's ``ST77XX_YELLOW`` → ``ST77XX_BLACK``
        - the dot disappears into the background and only the ``peak`` number is left

**Try it yourself.** No upload needed. Cover the sensor for a few seconds, then uncover it: the peak
stays where it was, because the array still holds the brighter samples until they scroll off the
left edge. Wait a full minute and watch the peak follow the current light instead. That lag is the
point of the lesson: what you see is a memory, not a measurement.

**Further exercise.** Add a second line for the DHT11 temperature, in a second colour, scaled onto
the same chart. Two values on one plot need their own scales or their own axes, and that is the
moment you find out why real charts label theirs.

4. Troubleshooting
------------------

**The chart is empty for the first few seconds.**

* **Cause:** ``count`` starts at zero, so there is nothing to draw yet.
* **Solution:** wait; the line appears as samples arrive.

**The line jumps to the top in spikes.**

* **Cause:** a reading outside 0 to 100, usually a loose sensor leg.
* **Solution:** the sketch clamps with ``constrain``; check the divider on ``A2`` if it stays.

**The old line stays on the panel and the chart smears.**

* **Cause:** ``drawn`` is not being updated, so each pass wipes a line that is no longer there.
* **Solution:** keep the bookkeeping at the end of ``redraw()`` - ``drawnCount``, ``drawnPeak``, ``drawnPeakX`` and the copy of ``history``.

**The peak number sits on top of the line.**

* **Cause:** ``peak`` is printed in the bottom right corner, which the newest samples pass through.
* **Solution:** move the ``setCursor`` call, or print it under the title bar instead.

5. Summary
----------

You can now keep and show a short history of a sensor:

* a chart is an array of values plus a rule for turning each into a pixel
* one conversion function keeps the grid, the line and the markers in agreement
* redraw the frame, not the differences, when the frame is cheap enough
* what the array holds is the past, so the peak is a memory and not a measurement

Next the screen and the joystick meet: a menu you move through, with one action per entry.
