.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _hello_tft:

01 Hello TFT
============

*You will fill the little screen with red, green and blue, draw on it, and print a line
of text exactly where you want it.*

**What is new here.** Until now the board answered with a light, a sound or a movement, or with a
line in the Serial Monitor that only you could see while the board was plugged in. This chapter gives
the board a face.

In this lesson, you will build:

* light the panel that is already plugged into the expansion board
* fill it with a colour, then draw lines and text at coordinates you chose
* change one value at a time and see the picture change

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

Nothing is wired by hand: the panel is already plugged into the expansion board.

**Software Requirements**

Install **SunFounder Nano ESP32 Extension** from **Tools > Manage Libraries**. It brings the
graphics library the panel needs with it, so there is nothing else to fetch.

The rest of the one-time setup — the board package, the board selection and pin numbering — is on
:doc:`/get_start/first_run`. :doc:`/get_start/libraries` lists every library the course uses.

**Pins the panel occupies**

The module uses these four pins of the Nano, so they are not free for anything else:

.. figure:: /img/panel_mounting.jpg
    :width: 100%
    :align: center

    The panel on the expansion board. Its ribbon — highlighted — is the edge that gives the
    orientation: it sits above the GND end of the socket row, on the same side as the USB-C
    socket.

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

#. Open the sketch: **File > Open**, then ``03_tft/01_hello_tft/01_hello_tft.ino`` in the code you
   downloaded.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**.

**Expected result**

.. code-block:: text

   Hello TFT
   panel: 320 x 240
   showing RED
   showing GREEN
   showing BLUE
   TL must be top left, RED/GREEN/BLUE must look right

.. figure:: img/hello_tft_screens.png
    :width: 100%
    :align: center

    The four screens in the order the sketch paints them: red, green and blue at 1.2 seconds
    each, then the test card that stays. Reconstructed from the sketch's own coordinates and
    the panel's 5 by 7 font.

The first line appears about three seconds after RESET, because ``setup()`` waits for the USB
serial connection to come back. The three colour screens follow, one every 1.2 seconds, and then
the test card stays. The red square blinks at the bottom centre until you press RESET or upload
again.

``320 x 240`` is what the panel in your kit reports in landscape. If the monitor prints the two
numbers the other way round, the panel is in portrait and the layouts of this chapter will not fit.

.. literalinclude:: ../_code/03_tft/01_hello_tft/01_hello_tft.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, panel in landscape;
                           print the panel size; then three full screens - red,
                           green, blue, 1.2 s each; then one black screen with the
                           four corners named, an X, the title and the size
   loop      ->  every 0.5 s: paint one 20 x 20 square red, or black again
             ->  nothing else is repainted, so the rest of the picture stays

**One call sets the panel up.** The whole panel comes up in one call: its argument is the
orientation, and the library holds the bus, the speed and the colour order of the panel the kit
ships. After the call the panel is a surface whose origin is the **top left corner**, and it reports
its own size, so nothing has to be typed twice:

.. code-block:: cpp

   #include <SunFounder_NanoESP32_Extension.h>

   SNE_Ext ext;                       // the expansion board: display, camera, card slot

   ext.display.begin(1);              // landscape, 320 x 240
   Serial.printf("panel: %u x %u\n", ext.display.width(), ext.display.height());

**Three screens, one body.** The three colour screens are one loop over two arrays, so one body of
calls paints all of them:

.. code-block:: cpp

   const uint16_t colours[] = { ST77XX_RED, ST77XX_GREEN, ST77XX_BLUE };
   const char *names[] = { "RED", "GREEN", "BLUE" };
   for (uint8_t i = 0; i < 3; i++) {
     ext.display.fillScreen(colours[i]);
     ext.display.setTextSize(4);
     ext.display.setCursor(30, ext.display.height() / 2 - 20);
     ext.display.print(names[i]);
     delay(1200);
   }

**What the colour names are.** ``ST77XX_RED`` looks like a variable, but it is a name the graphics
library gives to one **number**: the sixteen bits this panel uses for red. So
``fillScreen(ST77XX_RED)`` and ``fillScreen(0xF800)`` are the same call, and the name is there only
so the line can be read. ``ST77XX_BLACK``, ``ST77XX_GREEN`` and the rest work the same way. A colour
that has no name is built with ``ext.display.color565(r, g, b)``, which the next lesson uses — and
that lesson also lists the number behind each name.

**Draw once, and it stays.** The panel keeps the pixels you send it. A call paints *now*, and
nothing in the sketch has to remember the picture or send it again — the screen shows your last
paint until you paint over it. That is why the whole test picture is painted once, in ``setup()``.

.. note::

   **Going deeper — only if you are curious.** Coordinates start at the **top left** corner, and y
   grows **downwards**: ``(0, ext.display.height() - 1)`` is the bottom left, and
   ``(ext.display.width() - 1, 0)`` the top right. A maths graph is the other way round: there a
   bigger y means higher up. The sketch asks the panel for ``width()`` and ``height()`` instead of
   typing 320 and 240, which is what keeps the four labels in the four corners when the orientation
   changes.

**The loop repaints one square.** A moving picture is not a different mode, it is the same calls
made again over the parts that changed. Here that part is one 20 by 20 square, flipped between red
and black every half second. ``static`` keeps the two values alive between the calls to ``loop()``:

.. code-block:: cpp

   static bool on = false;             // static: the value survives the next call
   static unsigned long last = 0;

   if (millis() - last > 500) {
     last = millis();
     on = !on;
     ext.display.fillRect(ext.display.width() / 2 - 10, ext.display.height() - 60, 20, 20,
                          on ? ST77XX_RED : ST77XX_BLACK);
   }

Repainting the whole screen every half second would work too, and the square would flicker, because
everything else would leave and come back twice a second.



3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and look. Nothing here can break the
board.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - the first entry of ``colours[]``, ``ST77XX_RED`` → ``ST77XX_ORANGE``
        - the red screen turns orange, and GREEN and BLUE do not move; the blinking square stays
          red, because it has its own ``ST77XX_RED``
    *   - ``setTextSize(4)`` → ``6``
        - the three colour words grow; a 320 px screen still holds eight letters at that size
    *   - the ``30`` in the title's ``setCursor(30, ...)`` → ``100``
        - the title slides right, across the yellow X
    *   - ``millis() - last > 500`` → ``> 100``
        - the small square blinks five times faster
    *   - ``(0, 0)`` in the first ``drawLine`` → ``(0, 240)``
        - the diagonal flattens onto the bottom edge and runs through ``BL`` and ``BR``

**Try it yourself.** No upload needed. In landscape the panel is 320 by 240, so the top-left pixel
is ``(0, 0)`` and the bottom-right one is ``(319, 239)``. The blinking square starts at
``(150, 180)``. Every one of those numbers is a ``width()`` or ``height()`` call plus a constant you
can point at in the sketch.

**Challenge.** Fill a rectangle that grows a little every loop, so it looks like a progress bar. It
is the same ``fillRect`` and ``millis`` you just changed, arranged differently: add a few pixels to
the width each time, and start again from zero when the bar reaches the right edge.

4. Troubleshooting
------------------

**The screen stays white, and the Serial Monitor prints normally**

* **Cause:** The expansion board's power switch is off, so the panel never received its setup, or
  RESET was pressed before the board was switched on.
* **Solution:** Switch the expansion board on, then press RESET. If that changes nothing,
  power-cycle the board: a panel keeps its last picture until a sketch sets it up again.

**The picture is there, but red and blue are swapped, or the picture is noisy**

* **Cause:** The colour order or the bus speed of the panel setup does not suit the panel in your
  hands — a board-support setting, not something the sketch chose.
* **Solution:** Report it with a photo. Do not edit the colour order or the speed in the sketch: the
  panel setup is shared, so every later lesson inherits whatever you change.

**The picture is upside down or mirrored**

* **Cause:** The orientation does not match how the panel is mounted — usually because the panel was
  replaced, not because the sketch changed.
* **Solution:** Change the number in ``ext.display.begin(1)`` to ``2`` or ``3``. All three are
  landscape, so the four corner labels still fit, and they say which one is right.

5. Summary
----------

You can now put text and colour anywhere on the panel, and you know how to change them without
breaking anything:

* ``ext.display.begin()`` gives you the whole panel as a surface whose origin is the top left corner
* a drawing call paints once and the picture stays; nothing in ``loop()`` has to send it again
* ``setCursor``, ``fillRect`` and ``drawLine`` all take the same coordinates, so a layout is just
  numbers
* ``width()`` and ``height()`` come back from the panel, so a layout follows the orientation instead
  of a typed 320 or 240

Next the screen stops being a test card and becomes a palette: rectangles, circles, lines and a
colour ladder, each at a coordinate you chose.
