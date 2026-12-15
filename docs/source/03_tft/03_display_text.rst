.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _display_text:

03 Display Text
===============

*You will put words on the panel in five sizes, place a label against the right edge by
measuring it first, and print a caption on a red bar with the red still showing between the
letters.*

**What is new here.** Shapes fill space; text carries meaning. This lesson is only about
words on the panel - the icons come later, in their own lesson.

In this lesson, you will build:

* the same word at size 1 to 5, one line each
* measure a label, then place it against the right edge
* a caption on a red bar that keeps the red between the letters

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

#. Open the sketch: **File > Open**, then ``03_tft/03_display_text/03_display_text.ino`` in the
   code you downloaded.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**.

**Expected result**

.. code-block:: text

   Display Text
   'Measured' at size 2 is 96 x 16 pixels
   done

.. figure:: img/display_text.png
    :width: 100%
    :align: center

    Reconstructed from the sketch's own coordinates and the panel's 5 by 7 font.

``96`` is the width ``getTextBounds`` reported, and the sketch placed the label at ``320 - 96 - 8``,
so it ends eight pixels from the right edge. The green label was drawn with a black background,
which erased the black under it; the caption on the red bar used one colour only, so the red still
shows between the letters.

.. literalinclude:: ../_code/03_tft/03_display_text/03_display_text.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, panel in landscape,
                           cleared to black
                ->  title bar, drawn with a background colour
                ->  five lines, size 1 to 5, each one lower than the last
                ->  measure "Measured", then place it against the right edge
                ->  red bar, then a caption on it with no background
   loop      ->  nothing: the picture is finished

**One font, five sizes.** A text size is a multiplier of the one built-in font, not a font you
load. At size 1 a character sits in a cell six pixels wide and eight tall, so both the letters and
the step to the next line grow with the multiplier:

.. code-block:: cpp

   for (uint8_t size = 1; size <= 5; size++) {
     ext.display.setTextSize(size);
     ext.display.setCursor(8, y);
     ext.display.print("Size ");        // the word ...
     ext.display.print(size);           // ... then the number, on the same line
     y += 8 + size * 8 + 4;             // 8 px gap, the cell, 4 px between lines
   }

**Two colours or one.** With a background colour the text erases what is under it; with one
colour it lets the shapes show through:

.. code-block:: cpp

   ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLUE);   // a label on a bar
   ext.display.setTextColor(ST77XX_WHITE);                // an overlay on a picture

.. note::

   **Going deeper — only if you are curious.** ``getTextBounds`` returns the box a string will
   occupy, and ``x1``/``y1`` say where that box sits relative to the cursor. The built-in font is
   fixed-width, so the box is predictable here; with a real typeface, where an ``i`` is narrower
   than a ``w``, measuring is the only reliable way to centre or right-align.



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
    *   - the red bar's ``ST77XX_RED`` → ``ext.display.color565(0, 0, 96)``
        - the caption sits on dark blue, still with no box behind it
    *   - ``ext.display.setTextColor(ST77XX_WHITE)`` → ``(ST77XX_WHITE, ST77XX_BLACK)``
        - a black box appears behind the caption: that is the erase
    *   - ``y += 8 + size * 8 + 4`` → ``y += size * 8``
        - the lines close up and the taller ones start to touch

**Try it yourself.** No upload needed. ``getTextBounds`` reported ``96 x 16`` for "Measured" at
size 2, and eight characters times twelve pixels is exactly 96. Work out the same number for
"Hello" at size 3, then add a line with ``Serial.print`` and check it. The built-in font is the one
case where counting works.

**Challenge.** Centre a word on the second line, and a number on the last. It is the same
``getTextBounds`` arithmetic the sketch already does for the right edge.

4. Troubleshooting
------------------

**The right-aligned text runs off the screen**

* **Cause:** ``getTextBounds`` was called before ``setTextSize``, so the box measured was the one
  the previous size would have given.
* **Solution:** Set the size first, then measure, then place - the order the sketch uses.

**Text over a shape leaves a black box**

* **Cause:** A background colour was passed to ``setTextColor``.
* **Solution:** Call it with a single colour, as the caption on the red bar does.

**Two lines of text overlap**

* **Cause:** The cursor moved down by less than the cell height, so the next line starts inside
  the previous one.
* **Solution:** Step by ``8 * size`` plus a gap, which is what ``y += 8 + size * 8 + 4`` does.

5. Summary
----------

You can now place words on the panel and align them properly:

* text size multiplies one font; there is nothing to load
* measure with ``getTextBounds`` and place from the result, instead of guessing a width
* one colour means transparent, two mean a box

Next that single font is replaced with a real typeface, and you will see the difference on one
screen.
