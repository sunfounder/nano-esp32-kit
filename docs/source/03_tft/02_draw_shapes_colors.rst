.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _draw_shapes_colors:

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

.. list-table::
    :widths: 30 20
    :header-rows: 1

    *   - COMPONENT
        - PURCHASE LINK

    *   - Arduino Nano ESP32 + Nano ESP32 Camera Extension Board
        - \-
    *   - the 2.4-inch TFT panel, already mounted on that board
        - \-

Nothing is wired by hand: the panel is already plugged into the expansion board. It keeps
``D13``, ``A0``, ``A1`` and ``B0``, so those four pins stay out of reach.

**Software Requirements**

Install **SunFounder Nano ESP32 Extension** from **Tools > Manage Libraries**. It brings the
graphics library the panel needs with it, and this lesson uses nothing else.

The rest of the one-time setup — the board package, the board selection and pin numbering — is on
:doc:`/get_start/first_run`.

2. Code
-------

#. Open the sketch: **File > Open**, then
   ``03_tft/02_draw_shapes_colors/02_draw_shapes_colors.ino`` in the code you downloaded.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**.

**Expected result**

.. code-block:: text

   Draw Shapes & Colours
   panel: 320 x 240
   done - every shape above is one call

.. figure:: img/shapes_layout.png
    :width: 100%
    :align: center

    Reconstructed from the sketch's own coordinates and the panel's 5 by 7 font, so your
    screen matches it shape for shape. The red dot is the one thing that moves.

All three lines come from ``setup()``: the first about three seconds after RESET, the last when
the picture is complete. ``loop()`` prints nothing, so from then on the only thing moving is the
dot, which crosses the width in about three seconds.

.. literalinclude:: ../_code/03_tft/02_draw_shapes_colors/02_draw_shapes_colors.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, panel in landscape,
                           cleared to black
                ->  ask the panel for its width and height, print them
                ->  title bar, three rectangles, two circles, eight lines
                ->  colour ladder, then one colour mixed by hand
   loop      ->  erase the dot where it was, draw it where it is, move it 4 px
             ->  wrap at the right edge, 40 ms per step

**One call, one shape.** Every shape is one call, and each call paints immediately and keeps
nothing: a rectangle takes a corner, a size and a colour; a circle takes a centre and a radius;
a line takes two points.

.. code-block:: cpp

   ext.display.fillRect(10, 40, 90, 50, ST77XX_RED);        // x, y, width, height
   ext.display.fillRect(120, 40, 90, 50, ST77XX_YELLOW);    // the same call, one more shape
   ext.display.fillRect(128, 48, 74, 34, ST77XX_BLACK);     // the hole: paint over it
   ext.display.fillCircle(240, 65, 26, ST77XX_GREEN);       // centre, radius
   ext.display.drawCircle(290, 65, 20, ST77XX_WHITE);       // outline only
   for (int i = 0; i < 8; i++)
     ext.display.drawLine(10 + i * 12, 100, 10 + i * 12 + 90, 130, ST77XX_CYAN);

**A frame is two fills.** The hollow rectangle is the yellow fill with a smaller black fill
painted over it, so a frame of any thickness costs two calls. The circle outline is one call,
because ``drawCircle`` already draws the shape you asked for.

**One dot, erased and redrawn.** ``loop()`` paints black over the dot's last position, paints the
dot at the new one, then moves it four pixels to the right. ``%`` is the wrap: at the right edge
the next position is 0 again.

.. code-block:: cpp

   static int x = 0;
   static int last = 0;
   ext.display.fillCircle(last, 232, 4, ST77XX_BLACK);   // erase the old dot
   ext.display.fillCircle(x, 232, 4, ST77XX_RED);        // draw the new one
   last = x;
   x = (x + 4) % ext.display.width();
   delay(40);

.. note::

   **Going deeper — only if you are curious.** A colour on this panel is **16 bits**:
   five bits red, six green, five blue. The named colours (``ST77XX_RED`` and friends) are
   already in that form, so ``fillScreen(ST77XX_RED)`` just works. ``ext.display.color565(r, g, b)``
   builds the same 16 bits from three ordinary 0 to 255 values, which is what the sketch does
   three times - look for ``ext.display.color565(0, 0, 128)`` and
   ``ext.display.color565(255, 105, 180)`` in the ladder, and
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



3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and look.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - the first rectangle's ``ST77XX_RED`` → ``ST77XX_GREEN``
        - that one shape changes; nothing else moves, and the dot stays red, because it has a
          ``ST77XX_RED`` of its own
    *   - ``ext.display.fillRect(128, 48, 74, 34, ST77XX_BLACK)`` → ``(140, 60, 50, 10, ...)``
        - the yellow frame gets thicker; that call is the hole in it
    *   - ``ext.display.fillCircle(240, 65, 26, ...)`` radius ``26`` → ``10``
        - the green circle shrinks on the same centre
    *   - the band's ``ext.display.color565(30, 90, 200)`` → ``(200, 30, 30)``
        - the bottom band turns red: those three numbers are all a colour is
    *   - the dot's ``x + 4`` → ``x + 20``
        - the dot crosses five times faster and the steps become visible jumps

**Try it yourself.** No upload needed. ``bars`` is 11, so ``barW`` is ``320 / 11`` — whole-number
division gives **29**, not 29.09. Each bar is drawn 28 wide, so the ladder stops two pixels short
of the right edge. That ``barW - 1`` is the gap you can see between two bars.

**Challenge.** Draw a seven-segment digit: seven rectangles, lit or dark, chosen by a number. No
font, no text call — only ``fillRect`` and a lookup table.

4. Troubleshooting
------------------

**The shapes are there but the colours are wrong**

* **Cause:** The colour order the panel uses does not match the sketch's idea of red, green and
  blue — a board-support setting, not something the sketch chose.
* **Solution:** Report it with a photo rather than editing the sketch. ``ext.display.begin()``
  takes the panel settings from the board support, so a colour fix belongs there, once, and not
  in every lesson.

**The bottom of the picture is missing**

* **Cause:** A shape was placed beyond ``height()``, which is 240 in landscape, not 320.
* **Solution:** Use ``ext.display.height()`` instead of a number.

**The dot leaves a trail behind it**

* **Cause:** The dot was erased at its new position instead of the old one, so the previous dot
  stays on the panel.
* **Solution:** Keep the last position and erase that, which is what ``last`` is for in the
  sketch. Erasing the position you are about to draw leaves the one behind it.

5. Summary
----------

You can now place shapes and colours anywhere on the panel:

* a shape is one call with a corner, a size and a colour; nothing is remembered
* a frame is a second fill, and a layout is a set of coordinates you chose
* a colour is 5-6-5, and ``ext.display.color565()`` computes any of them from three 0 to 255
  values

Next the same surface learns to talk: one built-in font, sizes that are multiples of it, and a
line of text measured against an edge.
