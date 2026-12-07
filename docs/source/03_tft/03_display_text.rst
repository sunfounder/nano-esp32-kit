.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
03 Display Text
===============

*You will put text on the screen in five sizes, right-align a label by measuring it, and let
a word sit on top of a coloured bar without a box behind it.*

**What is new here.** Shapes fill space; text carries meaning. This lesson is only about
words on the panel - the icons come later, in their own lesson.

In this lesson, you will build:

* the five text sizes the library offers, one per line
* a right-aligned label, placed by measurement instead of guessing
* text with no background, so a shape shows through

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

You should get a blue title bar, five lines of growing text, a green ``Measured`` at the right
edge, and white words on a red bar.

2. Code
-------

Open the sketch of this lesson, ``03_tft/03_display_text/03_display_text.ino``,
and upload it.

**Program flow**

.. code-block:: text

   setup()  ->  serial, bring up the panel, clear it, ask for the width
            ->  title bar with a background colour
            ->  five lines, size 1 to 5, each line lower than the last
            ->  measure "Measured", place it against the right edge
            ->  red bar, then the same words on it with no background
   loop()   ->  nothing: the picture is finished

**One thing to notice.** Text size is a multiplier of one built-in font, not a font you load.
At size 1 each character sits in a cell six pixels wide and eight tall, so a line is
``8 * size`` pixels tall and the next line starts that far below:

.. code-block:: cpp

   ext.display.setTextSize(3);
   ext.display.setCursor(8, y);            // where the next character starts
   ext.display.print("Size ");
   ext.display.print(3);                   // two calls, one line of text

**Two colours or one.** With a background colour the text erases what is under it; with one
colour it lets the shapes show through:

.. code:: cpp

   ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLUE);   // a label on a bar
   ext.display.setTextColor(ST77XX_WHITE);                // an overlay on a picture

.. note::

   **Going deeper — only if you are curious.** ``getTextBounds`` returns the box a string will
   occupy, which is the only reliable way to centre or right-align text. Guessing by character
   count fails as soon as a string mixes narrow and wide glyphs. The built-in font is 5 by 7
   pixels - read the next lesson to replace it with a real typeface.

.. literalinclude:: ../_code/03_tft/03_display_text/03_display_text.ino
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
    *   - ``for (uint8_t size = 1; size <= 5; ...)`` → ``<= 3``
        - three lines, with more blank space below
    *   - ``ext.display.print("Size ")`` → your own word
        - every line shows your word at that size
    *   - the red bar ``ST77XX_RED`` → ``ST77XX_NAVY``
        - the overlay text now sits on dark blue
    *   - ``ext.display.setTextColor(ST77XX_WHITE)`` → ``(ST77XX_WHITE, ST77XX_BLACK)``
        - a black box appears behind the overlay: that is the erase

**Then try a challenge.** Centre a word on the second line, and a number on the last. It is the
same ``getTextBounds`` arithmetic the sketch already does for the right edge.

4. Troubleshooting
------------------

**The right-aligned text runs off the screen.**
 * *Cause:* ``getTextBounds`` was called before ``setTextSize``.
 * *Solution:* set the size first, then measure, then place.

**Text over a shape leaves a black box.**
 * *Cause:* a background colour was passed to ``setTextColor``.
 * *Solution:* call it with a single colour.

**Two lines of text overlap.**
 * *Cause:* the cursor went to a y that is less than ``8 * size`` below the previous line, so the
   new line starts inside the old one.
 * *Solution:* step y by ``8 * size + a few pixels``, which is what ``y += 8 + size * 8 + 4`` does
   in the sketch.

5. Summary
----------

You can now place words on the panel and align them properly:

* text size multiplies one font; there is nothing to load
* measure with ``getTextBounds``, then align - do not guess character widths
* one colour means transparent, two mean a box

Next that single font is replaced with a real typeface, and you will see the difference on one
screen.
