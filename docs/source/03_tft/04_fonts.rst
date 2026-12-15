.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _fonts:

04 Fonts
========

*You will show the same sentence in the built-in font and in four real typefaces, and see how
much a typeface alone changes the look of a label.*

**What is new here.** Until now every character came from one 5 by 7 pixel font, and
``setTextSize`` only made it bigger. This lesson swaps in **font objects** - real typefaces with
proper shapes - and shows how to pick one.

In this lesson, you will build:

* one sentence drawn five times: the built-in font, then four fonts shipped with Adafruit GFX
* a layout that measures each font and places the next line below it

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

Install **SunFounder Nano ESP32 Extension** from **Tools > Manage Libraries**. Its dependencies
include **Adafruit GFX Library**, and that is where the typefaces live: they are headers inside the
library's ``Fonts`` folder, not something to download separately.

The rest of the one-time setup — the board package, the board selection and pin numbering — is on
:doc:`/get_start/first_run`.

2. Code
-------

#. Open the sketch: **File > Open**, then ``03_tft/04_fonts/04_fonts.ino`` in the code you
   downloaded.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**.

**Expected result**

.. code-block:: text

   Fonts
   Pack my box    box 132x16, y1=0, top=44
   Pack my box    box 101x17, y1=-12, top=68
   Pack my box    box 130x23, y1=-17, top=93
   Pack my box    box 119x14, y1=-10, top=124
   Pack my box    box 93x17, y1=-12, top=146
   five lines drawn, the last one 163 px lower

.. figure:: img/fonts.png
    :width: 100%
    :align: center

    The five lines, top to bottom: the built-in font at size 2, then FreeSans 9, FreeSans 12,
    FreeMono 9 and FreeSerif 9.

Each monitor line is the measurement that line was placed by. ``y1`` is 0 for the built-in font and
negative for the four typefaces: a GFX font hangs above its baseline, the built-in font below its
cursor. ``top`` is where the line's box starts, and the last box ends at 163, which is where the
green note gets its room. The note itself is longer than the panel is wide, so it stops at the right
edge.

.. literalinclude:: ../_code/03_tft/04_fonts/04_fonts.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, panel in landscape
                ->  title bar, in the built-in font
                ->  five lines from a table: each one measured, then placed by its own y1
                ->  green note, back in the built-in font
   loop      ->  nothing: the picture is finished

**A font is an object.** You include it from a header and hand it to the library; after that,
``print`` uses it:

.. code-block:: cpp

   #include <Fonts/FreeSans9pt7b.h>
   ext.display.setFont(&FreeSans9pt7b);       // a real typeface
   ext.display.setCursor(8, 90);
   ext.display.print("FreeSans9");
   ext.display.setFont();                     // no argument: back to the built-in font

**One table, five lines.** The layout is data, so the drawing loop carries no per-line code:

.. code-block:: cpp

   const Line LINES[] = {
     { "Pack my box",  nullptr,          2 },   // nullptr = the built-in font
     { "Pack my box",  &FreeSans9pt7b,   1 },
     { "Pack my box",  &FreeSans12pt7b,  1 },
     { "Pack my box",  &FreeMono9pt7b,   1 },
     { "Pack my box",  &FreeSerif9pt7b,  1 },
   };

**Two baselines, one measurement.** A built-in font draws *below* the cursor, a GFX font draws
*above* its baseline. ``getTextBounds`` reports ``y1`` in whichever font is set - 0 for the
built-in font, negative for a typeface - so one line of arithmetic places both:

.. code-block:: cpp

   int top = y + 8;
   ext.display.setCursor(8, top - y1);     // y1 is 0 or negative
   ext.display.print(LINES[i].text);
   y = top + h;

.. note::

   **Going deeper — only if you are curious.** A ``GFXfont`` carries its glyph bitmaps, its
   ascent and its descent, so the size is part of the font - the names end in ``9pt``, ``12pt``.
   ``setTextSize`` multiplies whatever font is set, which is why the sketch keeps the multiplier
   at 1 for these lines. The library ships FreeSans, FreeSerif and FreeMono in several weights and
   sizes, plus a few small pixel fonts; each one is a header in the ``Fonts`` folder.



3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and look.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - one ``&Free...pt7b`` → another font header
        - that line only changes typeface; the sentence stays the same
    *   - a sixth entry in ``LINES[]``, e.g. ``FreeMonoBold9pt7b`` with its ``#include``
        - a sixth line appears in bold monospace, lower down
    *   - ``ext.display.setFont()`` before the green note → ``&FreeSerif9pt7b``
        - the note changes typeface too
    *   - ``int top = y + 8`` → ``y + 0``
        - the lines close up: the 8 is the gap that kept them apart
    *   - the ``2`` in the first line of ``LINES[]`` → ``3``
        - the built-in line grows, and the four typefaces below it start one line lower

**Try it yourself.** No upload needed. Read the five ``box`` values in the monitor and work out
which line is the widest: the built-in font at size 2 needs 132 pixels for eleven characters, and
``FreeSans9`` needs only 101 for the same eleven. A typeface is not only a shape, it is also a
width - which is why the right edge of the screen has to be found by measurement.

**Challenge.** Lay out a small "weather card": a heading in FreeSans 12, a big number in
FreeSans 18, and a unit in FreeMono 9. Three fonts, one screen, and the sizes have to agree.

4. Troubleshooting
------------------

**The text is invisible after setFont**

* **Cause:** The baseline moved: a GFX font draws **up** from the cursor, not down.
* **Solution:** Place the line by measurement, ``top - y1`` as the sketch does, instead of the y
  that worked for the built-in font.

**The lines run into each other**

* **Cause:** The next line was placed from the previous cursor instead of below the previous box.
* **Solution:** Add the measured height and the gap: ``y = top + h`` first, then ``top = y + 8``.

**The green note at the bottom stops mid-word**

* **Cause:** The string is 66 characters, and the built-in font spends six pixels per character at
  size 1. That is 396 pixels on a panel that is 320 wide, and nothing wraps.
* **Solution:** Shorten the string, or split it in two: a second ``setCursor`` and a second
  ``print`` put the rest on the next line. The panel is fine; only that one line is too long.

**The sketch does not compile: Fonts/...h: No such file**

* **Cause:** A font name that does not ship with the library.
* **Solution:** Open the ``Fonts`` folder inside the Adafruit GFX library and copy a real name.

5. Summary
----------

You can now choose a typeface instead of only a size:

* a font is an object from a header, handed to ``setFont``
* a typeface carries its own size; ``setTextSize`` multiplies on top of it, so it stays at 1 here
* measure each line, then place it from ``y1`` and ``h`` instead of a guessed y

Next icons: pictures that are not shapes and not text, but arrays of bits.
