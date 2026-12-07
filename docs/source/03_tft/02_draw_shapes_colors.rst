.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

02 Draw Shapes & Colours
========================

*You will fill the screen with rectangles, circles and lines, and build a colour ladder out
of sixteen-bit numbers.*

**What is new here.** The panel is not a test card any more. Every shape goes where you put
it, and every colour is a number you can compute.

In this lesson, you will build:

* a filled rectangle, a hollow rectangle, a filled circle and an outlined circle
* a row of lines, to see what a diagonal costs
* a colour ladder, and one colour mixed by hand

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the 2.4 inch TFT panel that plugs into it

**Three steps to see it**

#. Install **SunFounder Nano ESP32 Extension** from *Tools → Manage Libraries*. It brings
   the graphics library the panel needs with it.
#. Board: **Arduino Nano ESP32**, and **Tools → Pin Numbering → By Arduino pin**.
#. Switch the expansion board **off**, upload, switch it **on**, then press **RESET**.

You should get a blue title bar, three rectangles, two circles, a fan of lines, a colour
ladder and a red dot sliding along the bottom.

2. Code
-------

Open the sketch of this lesson, ``03_tft/02_draw_shapes_colors/02_draw_shapes_colors.ino``,
and upload it.

**One thing to notice.** A shape call paints once and takes a corner, a size and a colour.
There is nothing to keep, nothing to update - draw it and it stays:

.. code:: cpp

   ext.display.fillRect(10, 40, 90, 50, ST77XX_RED);      // x, y, width, height
   ext.display.fillCircle(240, 65, 26, ST77XX_GREEN);     // centre, radius
   ext.display.drawLine(0, 0, 319, 239, ST77XX_YELLOW);   // two points

.. note::

   **Going deeper — only if you are curious.** A colour on this panel is **16 bits**:
   five bits red, six green, five blue. The named colours (``ST77XX_RED`` and friends) are
   already in that form, so ``fillScreen(ST77XX_RED)`` just works. ``ext.display.color565(r, g, b)``
   builds the same 16 bits from three ordinary 0 to 255 values, which is what the sketch
   does three times in its colour ladder - look for ``ext.display.color565(0, 0, 128)``,
   ``ext.display.color565(255, 105, 180)`` and ``ext.display.color565(30, 90, 200)`` near the bottom of the
   sketch. Green gets six bits because the eye is most sensitive to it, which is also why
   ``color565(0, 255, 0)`` is a slightly different green from ``color565(0, 252, 0)``.

   ``fillRect`` beats ``drawRect`` for an outline: two fills are both faster and easier to
   reason about.

.. literalinclude:: ../_code/03_tft/02_draw_shapes_colors/02_draw_shapes_colors.ino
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
    *   - the first rectangle's ``ST77XX_RED`` → ``ST77XX_GREEN``
        - that one shape changes; nothing else moves
    *   - ``ext.display.fillRect(128, 48, 74, 34, ST77XX_BLACK)`` → ``(140, 60, 50, 10, ...)``
        - the yellow frame gets thicker; that call is the hole in it
    *   - ``ext.display.fillCircle(240, 65, 26, ...)`` radius ``26`` → ``10``
        - the green circle shrinks on the same centre
    *   - the ladder's ``ext.display.color565(30, 90, 200)`` → ``(200, 30, 30)``
        - the bottom bar turns red: those three numbers are all a colour is

**Then try a challenge.** Draw a seven-segment digit: seven rectangles, lit or dark, chosen
by a number. No font, no text call - only ``fillRect`` and a lookup.

4. Troubleshooting
------------------

**The shapes are there but the colours are wrong.**
 * *Cause:* the panel's colour order does not match what the sketch asked for — a panel from a
   different batch, not the one the kit ships.
 * *Solution:* report it with a photo rather than editing the sketch. ``display.begin()``
   inherits the panel settings from the board support, so a colour fix belongs there, once, and
   not in every lesson.

**The bottom of the picture is missing.**
 * *Cause:* a shape was placed beyond ``height()``, which is 240 in landscape, not 320.
 * *Solution:* use ``ext.display.height()`` instead of a number.

**The picture flickers while the dot moves.**
 * *Cause:* the dot is erased and redrawn over the whole strip it travels along.
 * *Solution:* that is the price of drawing straight on the panel; the game lessons show
   how to redraw only what changed.

5. Summary
----------

You can now place shapes and colours anywhere on the panel:

* a shape is one call with a corner, a size and a colour; nothing is remembered
* an outline is two fills, and a layout is a set of coordinates you chose
* a colour is 5-6-5, and ``color565`` lets you compute any of them

Next the same surface learns to talk: five text sizes, measured alignment, and an icon drawn
from a byte array.
