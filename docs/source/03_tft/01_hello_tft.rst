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
* the 2.5 inch TFT panel that plugs into that board

**Three steps to see it**

#. Install **Adafruit GFX Library** and **Adafruit ST7735 and ST7789 Library** from
   *Tools → Manage Libraries*.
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

**One thing to notice.** The whole panel setup is one call, and after it the panel has a
320 by 240 surface whose origin is the **top left corner**. That is all you need to know to
use it; the rest of this section is optional reading.

.. code:: cpp

   panelBegin();                                  // bus, size, rotation, colours
   tft.fillScreen(ST77XX_RED);                    // a colour, by name
   tft.setCursor(30, 140);                        // x, y - measured from the top left
   tft.print("RED");                              // text at that spot

**Draw once, and it stays.** There is no redraw loop: a call paints now, and the picture
stays until something paints over it. That is why the sketch can draw a screen and then do
nothing but blink a small square.

.. note::

   **Going deeper — only if you are curious.** ``panelBegin()`` also starts its own SPI
   bus (``SPIClass tftSPI(FSPI)``, MISO unconnected) and sets the handful of panel
   registers that decide orientation and colour order. Those values are not something you
   have to understand: they are fixed in the board support and they match the panel that
   ships with the kit. A driver initialised with its own defaults can look mirrored or
   swap red and blue, which is why the course does not leave the panel setup to the sketch.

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
 * *Cause:* the colour order does not match this panel — which happens with a screen from a
   different batch, not with the one the kit ships.
 * *Solution:* this is a panel-support setting, not a sketch setting. Report it with a photo;
   do not start editing the colour order in the sketch, because every later lesson inherits
   the same setting.

**The picture is upside down or mirrored.**
 * *Cause:* the orientation passed to ``panelBegin()`` does not match how the panel is mounted.
 * *Solution:* try ``panelBegin(0)``, ``panelBegin(2)`` and ``panelBegin(3)``; the four
   corner labels say which one is right.

**The picture is noisy or striped.**
 * *Cause:* the SPI clock is too fast for this wiring.
 * *Solution:* lower ``setSPISpeed`` in ``panel.h`` from ``10000000`` to ``4000000``.

5. Summary
----------

You can now put text and colour anywhere on the panel, and you know how to change them
without breaking anything:

* ``panelBegin()`` gives you a 320 by 240 surface with the origin at the top left.
* A drawing call paints once and stays; there is no redraw loop to worry about.
* ``setCursor`` and ``fillRect`` take the same coordinates, so a layout is just numbers.

Next the screen stops being a test card and becomes a palette: rectangles, circles, lines
and a colour ladder, each at a coordinate you chose.
