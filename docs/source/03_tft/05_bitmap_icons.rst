.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _bitmap_icons:

05 Bitmap Icons
===============

*You will draw a picture from a list of bytes, see why one bit is one pixel, and put a
full-colour icon on the panel.*

**What is new here.** An icon is neither a shape nor text. It is an **array of numbers**, one
bit per pixel, and drawing it means copying those bits to the screen in one colour.

In this lesson, you will build:

* an 8 by 8 pattern, small enough to read the bits by eye
* the same idea at 16 by 16, where a row needs two bytes
* a 16 by 16 icon with real colours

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
graphics library the panel needs with it, and this lesson uses nothing else.

The rest of the one-time setup — the board package, the board selection and pin numbering — is on
:doc:`/get_start/first_run`.

2. Code
-------

#. Open the sketch: **File > Open**, then ``03_tft/05_bitmap_icons/05_bitmap_icons.ino`` in the
   code you downloaded.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**.

**Expected result**

.. code-block:: text

   Bitmap Icons
   The 8 x 8 heart is eight bytes, one per row:
     row 0: 0x66 .##..##.
     row 1: 0xFF ########
     row 2: 0xFF ########
     row 3: 0xFF ########
     row 4: 0x7E .######.
     row 5: 0x3C ..####..
     row 6: 0x18 ...##...
     row 7: 0x00 ........
   A # is a lit pixel on the panel; the 16 x 16 heart needs two bytes per row.

.. figure:: img/bitmap_icons.png
    :width: 100%
    :align: center

    The three icons and their labels, reconstructed from the sketch's own arrays and
    coordinates. The sun is drawn and erased every 700 ms.

The monitor prints the eight bytes of the small heart, so the numbers and the pixels can be held
side by side: ``0xFF`` is eight lit pixels in a row, ``0x18`` is three in the middle, ``0x00`` is a
blank row. Only the small heart is printed, because it is the one made of bits; the colour icon has
no bits to print. On the panel the sun is drawn and then blacked out every 700 ms, so it blinks.

.. literalinclude:: ../_code/03_tft/05_bitmap_icons/05_bitmap_icons.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, panel in landscape,
                           cleared to black
                ->  three icons down the left edge: 8 x 8 bits, 16 x 16 bits, 16 x 16 colour
                ->  a label beside each one
                ->  the small heart printed out, one byte per row
   loop      ->  every 700 ms: draw the colour icon, or paint black over it

**A bit is a pixel.** The picture below is the first icon in the sketch, written out. Every
**1** becomes a lit pixel, and every row of eight bits is one byte - which is why the array
has one number per row:

.. image:: /03_tft/img/bitmap_bits.png
   :width: 90%
   :alt: An 8 by 8 grid of bits with the byte value of each row

The same eight numbers, drawn on the panel:

.. image:: /03_tft/img/bitmap_pixels.png
   :width: 90%
   :alt: The same grid drawn as filled pixels, forming a heart

**One row, one byte.** Eight numbers make a picture eight pixels tall, because each number is one
row of eight pixels. The first four rows of the heart are enough to see the shape:

.. code-block:: text

   0x66   .##..##.
   0xFF   ########
   0xFF   ########
   0xFF   ########

``ext.display.drawBitmap(16, 42, HEART8, 8, 8, ST77XX_RED)`` paints every lit bit red at that
corner.

**Sixteen pixels, two bytes.** The 16 by 16 heart is the same idea one size up, and it is where the
byte boundary appears: a row of sixteen pixels no longer fits in one byte, so ``HEART16`` writes
every row as a pair.

.. figure:: /03_tft/img/bitmap_heart16.png
   :width: 90%
   :alt: The 16 by 16 heart as a grid of bits, with two bytes printed for every row

   The heavy line is the boundary between the two bytes of a row. Drawn on the panel, these same
   256 bits are the magenta icon.

**A colour for every pixel.** The two hearts spend one bit on each pixel, so a pixel is either
painted in the colour you pass or left alone. The sun is not that kind of picture: each of its 256
pixels carries a full ``RGB565`` value, two bytes each, drawn with ``drawRGBBitmap``.

.. figure:: /03_tft/img/bitmap_sun.png
   :width: 90%
   :alt: The 16 by 16 sun, with a 6 by 6 corner magnified to one hex value per pixel

   The sun, and a 6 by 6 corner of it magnified: every cell is one pixel and one ``RGB565``
   number, which is why this picture costs two bytes for every pixel it has.

The same 16 by 16 grid costs the heart 32 bytes and the sun 512. ``0xFFE0`` is yellow, ``0xFD20``
is orange and ``0x0000`` is black, so every cell of ``SUN16`` is one of those numbers. That array
carries no ``PROGMEM`` either, because ``drawRGBBitmap`` reads RAM only.

.. note::

   **Going deeper — only if you are curious.** The bits live in **flash** because of
   ``PROGMEM``: the 16 by 16 heart is 32 bytes there instead of in RAM. ``drawBitmap`` takes no
   scale argument, so a small pattern only looks bigger if you draw it source-larger - which is
   why this sketch shows 8 by 8 and 16 by 16 as two separate arrays.



3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and look.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - flip one bit in ``HEART8`` (a ``1`` to a ``0``)
        - one pixel of the heart disappears: you are editing the picture by hand
    *   - ``SUN16``'s ``0xFFE0`` → ``0x07FF``
        - the sun's body turns cyan: that is one RGB565 colour
    *   - the small heart's position ``(16, 42)`` → ``(150, 42)``
        - the heart moves right, and nothing else moves
    *   - ``HEART8`` → ``HEART16`` with ``16, 16`` in the same call
        - the small icon is replaced by the larger one, drawn from the other array
    *   - the first ``fillScreen(ST77XX_BLACK)`` → a colour
        - the whole background changes, which makes a single-colour icon hard to see

**Try it yourself.** No upload needed. Row 7 of ``HEART8`` is ``0x00``: eight unlit pixels, so the
heart has a blank row at the bottom. Read row 6, ``0x18``, and work out which three pixels light
up, then check it against the picture above.

**Challenge.** Turn your own small picture into one of these arrays and draw it. Any tool that
converts an image into a C array prints it in exactly this format - the numbers you paste are the
same kind of numbers as ``HEART16``. Paste the array where ``HEART16`` or ``SUN16`` is, fix the
width and height in the ``drawBitmap`` call, and upload again. That is the whole workflow - the
numbers are just a picture written down.

4. Troubleshooting
------------------

**The icon is a black rectangle**

* **Cause:** It was drawn in the same colour as the background.
* **Solution:** Pass a different colour to ``drawBitmap``, or clear the area first.

**The icon is garbage**

* **Cause:** The array is the wrong size for the width and height you passed.
* **Solution:** Bytes per row must be ``(width + 7) / 8`` - 8 pixels is one byte, 32 pixels is
  four.

**The colour icon is a block of noise**

* **Cause:** ``drawRGBBitmap`` was given a ``PROGMEM`` array; it reads RAM only.
* **Solution:** Drop ``PROGMEM`` for colour icons, as this sketch does for ``SUN16``.

5. Summary
----------

You can now draw a picture on the panel from data:

* one bit is one pixel, and a byte holds eight of them
* one row of pixels is one byte - or two, once a row is wider than eight
* monochrome icons live in flash; colour icons are RGB565 in RAM
* an image-to-array tool turns your own picture into the same arrays

Next the panel gets a job: a gauge that turns a sensor reading into a needle, a bar and a number,
redrawn as the reading changes.
