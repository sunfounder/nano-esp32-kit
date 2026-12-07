.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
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

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the 2.4 inch TFT panel that plugs into it

**Three steps to see it**

#. Install **SunFounder Nano ESP32 Extension** from *Tools → Manage Libraries*. It brings
   the graphics library the panel needs with it.
#. Board: **Arduino Nano ESP32**, and **Tools → Pin Numbering → By Arduino pin**.
#. Switch the expansion board **off**, upload, switch it **on**, then press **RESET**.

You should get a small red heart, a larger magenta heart below it, and a yellow sun that
blinks.

2. Code
-------

Open the sketch of this lesson, ``03_tft/05_bitmap_icons/05_bitmap_icons.ino``,
and upload it.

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

**One thing to notice.** Eight numbers make a picture eight pixels tall, because each number is
one row of eight pixels. The first four rows of the heart are enough to see the shape:

.. code:: text

   0x66   .##..##.
   0xFF   ########
   0xFF   ########
   0xFF   ########

``ext.display.drawBitmap(16, 42, HEART8, 8, 8, ST77XX_RED)`` paints every lit bit red at that
corner. The 16 by 16 heart below it is the same idea one size up: a row of sixteen pixels no
longer fits in one byte, so it takes two.

.. note::

   **Going deeper — only if you are curious.** The bits live in **flash** because of
   ``PROGMEM``: the 16 by 16 heart is 32 bytes there instead of in RAM. ``drawBitmap`` takes no
   scale argument, so a small pattern only looks bigger if you draw it source-larger - which is
   why this sketch shows 8 by 8 and 16 by 16 as two separate arrays. And a **colour** icon is
   not bits at all: it is two bytes per pixel, ``RGB565``, drawn with ``drawRGBBitmap``, and
   that one must be in **RAM** because the library does not read flash for it.

.. literalinclude:: ../_code/03_tft/05_bitmap_icons/05_bitmap_icons.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and look.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - flip one bit in ``HEART8`` (a ``1`` to a ``0``)
        - one pixel of the heart disappears: you are editing the picture by hand
    *   - ``SUN16``'s ``0xFFE0`` → ``0x07FF``
        - the sun's body turns cyan: that is one RGB565 colour
    *   - the small heart's position ``(16, 42)`` → ``(150, 42)``
        - the heart moves right, and nothing else moves
    *   - ``HEART8`` → ``HEART16`` with ``16, 16`` in the same call
        - the small icon is replaced by the larger one, drawn from the other array
    *   - ``ext.display.fillScreen(ST77XX_BLACK)`` at the top of ``setup()`` → a colour
        - the whole background changes, which makes a single-colour icon hard to see

**Then try a challenge.** Turn your own small picture into one of these arrays and draw it.
Any tool that converts an image into a C array prints it in exactly this format - the numbers
you paste are the same kind of numbers as ``HEART16``. Paste the array where ``HEART16`` or
``SUN16`` is, fix the width and height in the ``drawBitmap`` call, and upload again. That is the
whole workflow - the numbers are just a picture written down.
4. Troubleshooting
------------------

**The icon is a black rectangle.**
 * *Cause:* it was drawn in the same colour as the background.
 * *Solution:* pass a different colour to ``drawBitmap``, or clear the area first.

**The icon is garbage.**
 * *Cause:* the array is the wrong size for the width and height you passed.
 * *Solution:* bytes per row must be ``(width + 7) / 8`` - 8 pixels is 1 byte, 32 pixels is 4.

**The colour icon is a block of noise.**
 * *Cause:* ``drawRGBBitmap`` was given a ``PROGMEM`` array; it reads RAM only.
 * *Solution:* drop ``PROGMEM`` for colour icons, as this sketch does for ``SUN16``.

5. Summary
----------

You can now draw a picture on the panel from data:

* one bit is one pixel, and a byte holds eight of them
* one row of pixels is one byte - or two, once a row is wider than eight
* monochrome icons live in flash; colour icons are RGB565 in RAM
* an image-to-array tool turns your own picture into the same arrays

Next the screen gets a job: a clock that redraws itself once a second without flickering.
