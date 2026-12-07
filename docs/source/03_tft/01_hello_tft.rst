.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

01 Hello TFT
============

*You will fill the little screen with red, green and blue, draw on it, and print a line
of text exactly where you want it.*

**What is new here.** Everything until now reported through the Serial Monitor, which only
you can see while the board is plugged in. This chapter gives the board a face.

In this lesson, you will build:

* light the panel that is already wired to the expansion board
* fill it with a colour, then draw lines and text at coordinates you chose
* change one value at a time and see the picture change

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the 2.4 inch TFT panel that plugs into that board

**Three steps to see it**

#. Install **SunFounder Nano ESP32 Extension** from *Tools → Manage Libraries*. It brings
   the graphics libraries the panel needs with it, so there is nothing else to fetch.
#. Board: **Tools → Board → Arduino Nano ESP32**, then set
   **Tools → Pin Numbering → By Arduino pin**.
#. Switch the expansion board **off**, upload, press **RESET**, then switch the expansion
   board **on** again.

The panel should now show red, then green, then blue, then a black screen with four corner
labels and an X. If it does, everything below is about making it *yours*.

**Pins it occupies**

The panel is plugged into the expansion board; nothing is wired by hand. It uses these four
pins, so they are not free for anything else:

.. list-table::
    :widths: 30 30 40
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

2. Code
-------

Open the sketch of this lesson, ``03_tft/01_hello_tft/01_hello_tft.ino``,
and upload it.

**One thing to notice.** The whole panel setup is one call, and after it the panel is a
surface whose origin is the **top left corner**. Its size comes back from the panel itself, so
nothing has to be typed twice:

.. code:: cpp

   #include <SunFounder_NanoESP32_Extension.h>

   SNE_Ext ext;                                   // the expansion board

   ext.display.begin(1);                          // bus, size, speed, orientation
   ext.display.fillScreen(ST77XX_RED);            // a colour, by name
   ext.display.setCursor(30, ext.display.height() / 2);   // x, y from the top left
   ext.display.print("RED");                      // text at that spot

**What the colour names are.** ``ST77XX_RED`` looks like a variable, but it is a name the
graphics library gives to one **number**: the sixteen bits this panel uses for red. So
``fillScreen(ST77XX_RED)`` and ``fillScreen(0xF800)`` are the same call, and the name is there
only so the line can be read. ``ST77XX_BLACK``, ``ST77XX_GREEN`` and the rest work the same way.
A colour that has no name is built with ``color565(r, g, b)``, which the next lesson uses — and
that lesson also lists the number behind each name.

**Draw once, and it stays.** The panel keeps the pixels you send it. A call paints *now*, and
nothing in the sketch has to remember the picture or send it again — the screen shows your last
paint until you paint over it. Leave ``loop()`` doing nothing for an hour and the picture is still
there.

So this sketch paints the whole screen in ``setup()``, and in ``loop()`` it repaints only the one
thing that changes: a 20 by 20 square. A moving picture is not a different mode, it is the same
calls made again over the parts that changed. Repainting the whole screen every half second would
work too, and the square would flicker.

.. note::

   **Going deeper — only if you are curious.** Coordinates start at the **top left** corner, and y
   grows **downwards**. ``(0, 0)`` is the top left; ``(0, ext.display.height() - 1)`` is the bottom
   left; ``(ext.display.width() - 1, 0)`` is the top right. A maths graph is the other way round:
   there a bigger y means higher up.

   The sketch asks the panel for ``width()`` and ``height()`` instead of typing 320 and 240. That
   is what keeps the four labels in the four corners when the orientation changes.

.. literalinclude:: ../_code/03_tft/01_hello_tft/01_hello_tft.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.** Change one value, upload, and look. Nothing here can break the board.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``ST77XX_RED`` → ``ST77XX_ORANGE``
        - the first screen turns orange, the other two do not move
    *   - ``setTextSize(4)`` → ``6``
        - the word grows and may run off the right edge
    *   - ``setCursor(30, 140)`` → ``(100, 140)``
        - the same word, further right
    *   - ``millis() - last > 500`` → ``> 100``
        - the small square blinks five times faster
    *   - ``(0, 0)`` in the first ``drawLine`` → ``(0, 240)``
        - the diagonal changes direction

**Then try a challenge.** Fill a rectangle that grows a little every loop, so it looks like
a progress bar. It is the same ``fillRect`` and ``millis`` you just changed, arranged
differently.

4. Troubleshooting
------------------

**The screen stays white, and the Serial Monitor looks normal.**
 * *Cause:* the expansion board's power switch is off, or the panel never received its
   ``init``.
 * *Solution:* switch the expansion board on first. If it is already on, press RESET, and
   if that changes nothing, power-cycle the board: a panel keeps its last picture until a
   sketch re-initialises it.

**The picture is there, but red and blue are swapped.**
 * *Cause:* the colour order the driver uses does not match the panel — a board-support
   setting, not something the sketch chose.
 * *Solution:* report it with a photo. Do not edit the colour order in the sketch: the panel
   setup is shared, so every later lesson inherits whatever you change.

**The picture is upside down or mirrored.**
 * *Cause:* the orientation does not match how the panel is mounted — usually because the panel
   was replaced, not because the sketch changed.
 * *Solution:* pass a rotation to the call instead of taking the default: ``ext.display.begin(1)``,
   ``begin(2)`` or ``begin(3)``. The four corner labels say which one is right.

**The picture is noisy or striped.**
 * *Cause:* the panel's bus speed does not suit the panel in your hands — a support setting, not
   something the sketch changed.
 * *Solution:* report it with a photo. The speed is chosen inside the library for the panel the
   kit ships, so it is not a value a lesson asks you to tune.

5. Summary
----------

You can now put text and colour anywhere on the panel, and you know how to change them
without breaking anything:

* ``ext.display.begin()`` gives you the whole panel as a surface with the origin at the top left.
* A drawing call paints once and stays; there is no redraw loop to worry about.
* ``setCursor`` and ``fillRect`` take the same coordinates, so a layout is just numbers.

Next the screen stops being a test card and becomes a palette: rectangles, circles, lines
and a colour ladder, each at a coordinate you chose.
