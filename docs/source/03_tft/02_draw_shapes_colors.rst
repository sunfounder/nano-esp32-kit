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

* a filled rectangle, a rectangle with a hole in it, a filled circle and an outlined circle
* a fan of lines, all drawn with the same call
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

**Program flow**

.. code-block:: text

   setup()  ->  serial, then bring up the panel in landscape and clear it
            ->  ask the panel for its width and height, print them
            ->  title bar, three rectangles, two circles, eight lines
            ->  colour ladder, then one colour mixed by hand
   loop()   ->  erase the dot where it was, draw it where it is, move it 4 px
            ->  wrap at the right edge, 40 ms per step

**One thing to notice.** Every shape is one call, and each call paints immediately and keeps
nothing: a rectangle takes a corner, a size and a colour; a circle takes a centre and a radius;
a line takes two points.

.. code-block:: cpp

   ext.display.fillRect(10, 40, 90, 50, ST77XX_RED);       // x, y, width, height
   ext.display.fillRect(128, 48, 74, 34, ST77XX_BLACK);     // a hole: fill it again
   ext.display.fillCircle(240, 65, 26, ST77XX_GREEN);       // centre, radius
   ext.display.drawCircle(290, 65, 20, ST77XX_WHITE);       // outline only
   for (int i = 0; i < 8; i++)
     ext.display.drawLine(10 + i * 12, 100, 10 + i * 12 + 90, 130, ST77XX_CYAN);

.. note::

   **Going deeper — only if you are curious.** A colour on this panel is **16 bits**:
   five bits red, six green, five blue. The named colours (``ST77XX_RED`` and friends) are
   already in that form, so ``fillScreen(ST77XX_RED)`` just works. ``ext.display.color565(r, g, b)``
   builds the same 16 bits from three ordinary 0 to 255 values, which is what the sketch does
   twice - look for ``ext.display.color565(0, 0, 128)`` in the ladder and
   ``ext.display.color565(30, 90, 200)`` in the band at the bottom.

   Green gets six bits because the eye is most sensitive to it, and that is also the price of
   packing: the green channel keeps steps of four, so 252 and 255 arrive as the same green.

   A name is nothing more than one of those sixteen-bit numbers. They lie side by side: five
   bits of red, then six of green, then five of blue - which is why red is the top field
   (``0xF800``), green the middle one (``0x07E0``) and blue the bottom one (``0x001F``). The
   nine names the course uses are these:

   .. list-table::
       :widths: 30 20 30 20
       :header-rows: 1

       *   - Name
           - Value
           - Name
           - Value
       *   - ``ST77XX_BLACK``
           - ``0x0000``
           - ``ST77XX_CYAN``
           - ``0x07FF``
       *   - ``ST77XX_WHITE``
           - ``0xFFFF``
           - ``ST77XX_MAGENTA``
           - ``0xF81F``
       *   - ``ST77XX_RED``
           - ``0xF800``
           - ``ST77XX_YELLOW``
           - ``0xFFE0``
       *   - ``ST77XX_GREEN``
           - ``0x07E0``
           - ``ST77XX_ORANGE``
           - ``0xFC00``
       *   - ``ST77XX_BLUE``
           - ``0x001F``
           - \-
           - \-

   Those values are the library's, not the panel's: any display that takes 16-bit colour
   understands them, and a sketch that writes the number instead of the name draws the same
   thing. The name is the version a reader can edit without a lookup.

   ``fillRect`` beats ``drawRect`` for an outline: two fills are both faster and easier to
   reason about.

.. literalinclude:: ../_code/03_tft/02_draw_shapes_colors/02_draw_shapes_colors.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and look.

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
 * *Cause:* the colour order the panel uses does not match the sketch's idea of red, green and
   blue - a board-support setting, not something the sketch chose.
 * *Solution:* report it with a photo rather than editing the sketch. ``ext.display.begin()``
   takes the panel settings from the board support, so a colour fix belongs there, once, and
   not in every lesson.

**The bottom of the picture is missing.**
 * *Cause:* a shape was placed beyond ``height()``, which is 240 in landscape, not 320.
 * *Solution:* use ``ext.display.height()`` instead of a number.

**The dot leaves a trail behind it.**
 * *Cause:* the dot was erased at its new position instead of the old one, so the previous dot
   stays on the panel.
 * *Solution:* keep the last position and erase that, which is what ``last`` is for in the sketch.
   Erasing the position you are about to draw leaves the one behind it.

5. Summary
----------

You can now place shapes and colours anywhere on the panel:

* a shape is one call with a corner, a size and a colour; nothing is remembered
* an outline is two fills, and a layout is a set of coordinates you chose
* a colour is 5-6-5, and ``color565`` lets you compute any of them

Next the same surface learns to talk: five text sizes, measured alignment, and an icon drawn
from a byte array.
