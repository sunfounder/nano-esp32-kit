.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
07 Real-Time Data Chart
=======================

*You will plot the light sensor as a line that scrolls across the screen, with a grid to read
it against and a dot on the highest value so far.*

**What is new here.** A gauge shows one moment; a chart shows a history. History needs a place
to keep the last readings, and redrawing from that memory is what makes the chart cheap.

In this lesson, you will build:

* keep the last 120 readings in an array
* draw them as a line with a percentage grid
* mark the peak, and watch it move as the light changes

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the 2.4 inch TFT panel that plugs into it
* phototransistor and a 5.1 kΩ resistor

**Three steps to see it**

#. Install **SunFounder Nano ESP32 Extension** from *Tools → Manage Libraries*. It brings
   the graphics library the panel needs with it.
#. Board: **Arduino Nano ESP32**, and **Tools → Pin Numbering → By Arduino pin**.
#. Light sensor: **short** leg to ``3V3``, **long** leg to ``A2`` and to the 5.1 kΩ
   resistor, whose other end goes to ``GND``.

.. image:: /img/wiring/wiring_realtime_chart.png
    :width: 100%
    :align: center
    :alt: Phototransistor on the breadboard: short leg to 3V3, long leg to A2 and through the 5.1 kohm resistor to GND

Then switch the expansion board **off**, upload, switch it **on**, and press **RESET**.

You should get a titled grid, and a green line that creeps in from the right.

2. Code
-------

Open the sketch of this lesson, ``03_tft/07_realtime_chart/07_realtime_chart.ino``,
and upload it.

**One thing to notice.** History is just an array. One reading per column, oldest first, and
when the array is full every new sample shifts it down by one. That shift **is** the scroll:

.. code:: cpp

   for (int i = 1; i < SAMPLES; i++) history[i - 1] = history[i];
   history[SAMPLES - 1] = percent;

.. note::

   **Going deeper — only if you are curious.** One function, ``valueToY``, converts a value to
   a pixel, so the grid, the line and the peak dot cannot disagree about where 50 percent is.
   The line itself is 119 short ``drawLine`` calls - there is no polyline in this library and
   there does not need to be. And the frame is redrawn whole each pass: erasing one pixel of
   an old line is harder than clearing the plot area and drawing again.

.. literalinclude:: ../_code/03_tft/07_realtime_chart/07_realtime_chart.ino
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
    *   - ``SAMPLES`` 120 → ``30``
        - the same history fills the same width, so it scrolls four times faster
    *   - ``delay(200)`` → ``20``
        - ten times the data per second, and a much smoother line
    *   - the grid's ``ST77XX_GREEN`` → ``ST77XX_MAGENTA``
        - the line changes colour; the grid and the peak dot do not
    *   - ``i <= 4`` (the grid loop) → ``i <= 1``
        - only the top and bottom lines are drawn, and the chart is harder to read

**Then try a challenge.** Add a second line for the DHT11 temperature, in a second colour,
scaled onto the same chart. That is the moment you find out why real charts label their axes.

4. Troubleshooting
------------------

**The chart is empty for the first few seconds.**
 * *Cause:* ``count`` starts at zero, so there is nothing to draw yet.
 * *Solution:* wait; the line appears as samples arrive.

**The line jumps to the top in spikes.**
 * *Cause:* a reading outside 0 to 100, usually a loose sensor leg.
 * *Solution:* the sketch clamps with ``constrain``; check the divider on ``A2`` if it stays.

**The chart flickers while it scrolls.**
 * *Cause:* the grid and the line are both redrawn every sample.
 * *Solution:* draw the grid once in ``setup`` and redraw only the plot area.

5. Summary
----------

You can now keep and show a short history of a sensor:

* a chart is an array of values plus a rule for turning each into a pixel
* one conversion function keeps the grid, the line and the markers in agreement
* redraw the frame, not the differences, when the frame is cheap enough

Next the screen and the joystick meet: a menu you move through, with one action per entry.
