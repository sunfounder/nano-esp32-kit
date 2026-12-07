.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
04 Fonts
========

*You will show the same sentence in the built-in font and in four real typefaces, and see
how much a typeface alone changes the look of a label.*

**What is new here.** Until now every character came from one 5 by 7 pixel font, and
``setTextSize`` only made it bigger. This lesson swaps in **font objects** - real typefaces
with proper shapes - and shows how to pick one.

In this lesson, you will build:

* one sentence drawn five times: the built-in font, then four fonts shipped with Adafruit GFX
* a layout that measures each font and places the next line below it
* a note about using your own TTF file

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

You should see the same sentence five times, each in a visibly different typeface.

2. Code
-------

Open the sketch of this lesson, ``03_tft/04_fonts/04_fonts.ino``, and upload it.

**One thing to notice.** A font is an **object** you include from a header and hand to the
library. After that, ``print`` uses it:

.. code:: cpp

   #include <Fonts/FreeSans9pt7b.h>
   ext.display.setFont(&FreeSans9pt7b);       // a real typeface
   ext.display.setCursor(8, 90);
   ext.display.print("FreeSans9");
   ext.display.setFont();                     // no argument: back to the built-in font

**You are not limited to these.** The library ships 52 font files - FreeSans, FreeSerif and
FreeMono, each in regular, bold, oblique and bold-oblique, at 9, 12, 18 and 24 pt, plus four
tiny pixel fonts. For any other typeface - or for Chinese, which none of them contains - you
convert the font file to the same ``.h`` format yourself with Adafruit's ``fontconvert``
tool, and then ``setFont`` works exactly the same way.

.. note::

   **Going deeper — only if you are curious.** A ``GFXfont`` carries its own glyph bitmaps,
   ascent and descent, so ``setTextSize`` is ignored while one is set - the size *is* the
   font, which is why the names end in ``9pt``, ``12pt``. Adafruit GFX ships FreeSans,
   FreeMono and FreeSerif at several sizes; they are all in the ``Fonts`` folder of the
   library. For **your own typeface** (Ubuntu, or a Chinese face) you convert the TTF with
   Adafruit's ``fontconvert`` tool, which writes exactly such a header. That is a
   developer-side step, and the note below the sketch in this lesson says the same thing.

.. literalinclude:: ../_code/03_tft/04_fonts/04_fonts.ino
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
    *   - change one ``&Free...pt7b`` to another font header
        - that line only changes typeface; the sentence stays the same
    *   - add ``#include <Fonts/FreeMonoBold9pt7b.h>`` and one more ``showLine``
        - a sixth line appears in bold monospace
    *   - ``ext.display.setFont()`` before the green note → ``ext.display.setFont(&FreeSerif9pt7b)``
        - the note changes typeface too
    *   - ``y += h + 6`` → ``y += h - 4``
        - the lines overlap: ``h`` is the measured height, and the gap is what keeps them apart

**Then try a challenge.** Lay out a small "weather card": a heading in FreeSans12, a big number
in FreeSans18, and a unit in FreeMono9. Three fonts, one screen, and the sizes have to agree.

4. Troubleshooting
------------------

**The text is invisible after setFont.**
 * *Cause:* the baseline moved - a GFX font draws **up** from the cursor, not down.
 * *Solution:* pass a ``y`` that is a font-height lower than you would for the built-in font.

**setTextSize(4) no longer does anything.**
 * *Cause:* a GFX font ignores ``setTextSize``; pick a bigger ``pt`` size instead.
 * *Solution:* include ``Fonts/FreeSans18pt7b.h`` and use that.

**The sketch does not compile: Fonts/...h: No such file.**
 * *Cause:* a font name that does not ship with the library.
 * *Solution:* open the ``Fonts`` folder inside the Adafruit GFX library and copy a real name.

5. Summary
----------

You can now choose a typeface instead of only a size:

* a font is an object from a header, handed to ``setFont``
* a GFX font carries its own size; ``setTextSize`` is ignored while it is set
* your own TTF can be turned into such a header with Adafruit's ``fontconvert``

Next icons: pictures that are not shapes and not text, but arrays of bits.
