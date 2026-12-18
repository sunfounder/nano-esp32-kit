.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

05 Display AI Responses on the TFT
==================================

In previous lessons you read the model's answers in the Serial Monitor. In this lesson the answer appears
on a **screen connected to the board** - the first step towards a device that works without a laptop next
to it.

Type a question in the Serial Monitor and the board sends it to the model together with the current light
reading. While the request is in flight, a status bar on the display says so; when the answer arrives it
appears underneath, wrapped to the screen.

A screen changes who the device is for. Until now the answer arrived in a scrolling log, on a laptop,
which is a fine place to develop and a useless place to leave a device. With the answer on the board
itself, the object can stand on a desk or a shelf on its own, the person in front of it can read the reply
without walking to a computer - and they can see that something is happening while the model thinks,
which a silent log never shows.

That is the first step towards a portable assistant: one object with a question going in and an answer
coming out. The rest of this lesson is about the price of that step. A small screen holds only so much
text, so the answer has to be shaped for it - and shaping it is work the sketch has to do.

**What you will learn**

#. Display a language model's response on a TFT screen.
#. Format long text with wrapping and truncation.
#. Handle unsupported characters so the text stays readable.
#. Use a status bar to show whether the request is waiting, answered or failed.
#. Combine a sensor reading, an AI request and a display in one application.

By the end of this lesson you will have an AI device that answers on its own screen - the shape of a
portable assistant, an information panel, or a monitoring terminal.

1. Setup
--------

**Required components**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension Board
* the 2.4-inch TFT display, 320 x 240 pixels, plugged into the expansion board
* a 2.4 GHz Wi-Fi network, and the API key from lesson 01
* a light sensor (phototransistor) and a 5.1 kΩ resistor

**Wiring the sensor**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Phototransistor, **short** leg (the collector)
        - ``3V3``
    *   - Phototransistor, **long** leg (the emitter)
        - ``A2`` and one end of the 5.1 kΩ resistor
    *   - 5.1 kΩ resistor, other end
        - ``GND``

.. note::

   The sensor sits on ``A2``, the pin every light project has used since the display chapter.
   ``A0`` and ``A1`` are the panel's data/command and clock lines, and they stay the panel's
   whether or not a sketch initialises it.

**Configuring the sketch**

Open ``07_llm/05_display_ai_responses_on_the_tft/05_display_ai_responses_on_the_tft.ino``
and check the settings:

* ``WIFI_SSID``, ``WIFI_PASS`` - your network
* ``AI_KEY``, ``AI_MODEL``, ``AI_PATH`` - the three lines from lesson 01
* ``LIGHT_PIN`` - ``A2``, the pin every light project uses
* ``LINE_CHARS``, ``LINE_HEIGHT``, ``LINES`` - the text layout, explained in section 2

**Running the project**

#. Disconnect the power, then connect the display and the sensor.
#. Switch the extension board **off**, connect the USB cable, and upload the sketch.
#. Switch the extension board **on**, then press **RESET**.
#. Open the **Serial Monitor** at **115200** and set the line ending to **Newline**.
#. Wait until the display shows ``ready`` in green.
#. Type a question and press Enter.

**Expected result**

The display is the point of the lesson, so watch it rather than the log. These are the four states the
sketch can show:

.. figure:: img/tft_states.png
   :width: 95%
   :align: center

   The status bar and the text area of this sketch, drawn at the panel's own size. The fourth state
   exists because a failed request otherwise looks exactly like a board that has stopped working.

* a green bar showing ``ready`` - connected, waiting for a question;
* a blue bar showing ``thinking...`` while the request is in flight;
* a green bar showing ``answer``, with the text below it, wrapped to the screen;
* a red bar showing ``failed`` if the request did not complete.

Text longer than the screen is truncated, and the last line ends with ``...`` so it is clear that the
answer continues. The Serial Monitor shows the same exchange as text:

.. code-block:: text

   panel 320 x 240, rotation 1
   --- sent to the model -------------------------------
   you:  what is a GPIO pin?  [light 742]
   --- model -> board ----------------------------------
   ai:   A GPIO pin is a pin that can be configured as an input or an output...
         148 tokens

2. Code
-------

**Program flow**

.. code-block:: text

   power on  ->  ext.display.begin(1)  ->  bar "connecting"  ->  join Wi-Fi
             ->  bar "ready"
   loop      ->  read a line from the Serial Monitor
             ->  bar "thinking..."
             ->  read the light, build the prompt, ask
             ->  bar "answer" and draw the text, or bar "failed"

**The layout is arithmetic, not a hardware limit**

Three constants describe the text area of this sketch, and they follow from the font: the built-in font is
5 pixels wide plus 1 pixel of spacing, and 8 pixels high plus 4 of leading. The top 30 pixels are kept for
the status bar.

.. code:: cpp

   const uint8_t LINE_CHARS  = 53;     // (320 - margins) / 6
   const uint8_t LINE_HEIGHT = 12;     // 8 px glyph + 4 px leading
   const uint8_t LINES       = 17;     // (240 - 34) / 12, rounded down

Change the font size and these numbers change with it. They are a layout decision, not a property of the
display.

**Wrapping and truncation**

Characters are drawn one at a time at a computed position, so the sketch decides where a line ends and when
to stop:

.. code:: cpp

   for (; used < text.length() && line < LINES; used++) {
     char c = text[used];
     if (c == '\r') continue;
     if (c == '\n' || column >= LINE_CHARS) { line++; column = 0; ... }
     ext.display.print(c);
     column++;
   }

   if (used < text.length()) {                 // more text than the screen could hold
     ext.display.setCursor(4, 34 + (LINES - 1) * LINE_HEIGHT);
     ext.display.print("...");
   }

``used`` is what makes the marker possible: when the loop leaves early, it points at the character that
did not fit, so the sketch knows the text was cut rather than finished.

**Character filtering**

``toAscii()`` runs over the text before it is drawn. Typographic quotes become straight ones, a degree sign
becomes ``deg``, a dash becomes ``-``, and a character the font does not have becomes ``?``. Multi-byte
characters are skipped by their continuation bytes, so one Chinese word becomes one ``?`` rather than a row
of them.

This matters because the font is a small bitmap: it has no glyph for a curly quote, and drawing one does
not fail - it draws whatever occupies that slot, which usually looks like a random block.

**The status bar**

One function, four states, a colour each. It exists because a request takes a second or two, and a screen
that does not change is indistinguishable from a board that has crashed:

.. code:: cpp

   showStatus("thinking...", ST77XX_BLUE);
   showStatus("answer",     ST77XX_GREEN);
   showStatus("failed",     ST77XX_RED);

.. note::

   **One call sets the panel up, in the order the hardware needs.** Orientation and colour order
   belong together, and a driver that is asked for one after the other can end up with the second
   call overwriting the first. ``ext.display.begin(1)`` runs the whole calibrated sequence in the
   library, which is why the sketch calls one function — and why it must not call
   ``setRotation()`` itself afterwards.

.. literalinclude:: ../_code/07_llm/05_display_ai_responses_on_the_tft/05_display_ai_responses_on_the_tft.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Vary one thing at a time.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - ask a short question
        - the answer fits, and no ``...`` appears
    *   - ask for a long explanation
        - the text fills the screen and ends with ``...``: it was truncated, not scrolled
    *   - ask a question with an accent or a Chinese character
        - one ``?`` per character the font cannot draw
    *   - set ``LINE_CHARS`` to ``60``
        - the text runs off the right edge: the arithmetic no longer matches the screen
    *   - unplug the sensor and ask again
        - the reading in the prompt is nonsense, and it reaches the screen through the answer

**Try it yourself: two ways to shorten an answer**

There are two places to solve a long answer, and this lesson sits between them:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - add *Answer in no more than three short sentences, in plain ASCII* to the instructions in the prompt
        - the answer arrives short, and the screen rarely truncates
    *   - leave the instructions out and ask for detail
        - the answer arrives long, and the board has to wrap and cut it

Neither is enough on its own: a prompt cannot guarantee a length, and wrapping cannot create space. A device
that shows AI text needs both - a request that asks for the right shape, and code that survives when it
does not get it.

**Further exercise.** Make the status bar show the token count next to the state, for example ``answer 148``.
It is one more ``ext.display.print()`` in ``showStatus()``, and it makes the cost of a long answer visible on the
device itself.

4. Troubleshooting
------------------

**fill in AI_KEY at the top of this sketch**
 * *Cause:* the key line is still the placeholder, so the sketch stopped at start-up.
 * *Solution:* paste the key from lesson 01 and upload again.

**The display stays dark, and no panel 320 x 240 line appears**
 * *Cause:* the display is not connected, or ``ext.display.begin()`` was never reached.
 * *Solution:* reseat the ribbon cable, then check that the sketch still calls
   ``ext.display.begin(1)``.

**The text runs off the right edge**
 * *Cause:* ``LINE_CHARS`` is larger than the font allows for this width.
 * *Solution:* it is the usable width divided by ``CHAR_WIDTH``. Change one and recompute the other.

**... appears in the middle of a word**
 * *Cause:* the truncation marker is drawn at the end of the last line, whatever is already there.
 * *Solution:* that is the simple behaviour; clear the tail of the line before drawing it if you want the
   marker to sit in clean space.

**Colours come out inverted, or red and blue swap**
 * *Cause:* the sketch called ``setRotation()`` after ``ext.display.begin()``, so the panel's colour order
   and orientation were overwritten; or the panel is from a batch with a different colour order.
 * *Solution:* remove the extra ``setRotation()`` call and leave the panel setup to
   ``ext.display.begin(1)``. If the colours are still wrong with only that call, report it with a photo
   instead of editing the sketch.

5. Summary
----------

* The answer moves to the screen; the question still arrives over USB until the last chapter.
* Wrapping and truncation are layout decisions made in code, not limits of the display.
* A bitmap font has no glyph for a curly quote, so the text is filtered before it is drawn.
* A status bar is not decoration: a second of silence looks like a crash.
* The display holds ``A0`` and ``A1``, so the sensor stays on ``A2`` - the pin every light lesson uses.

Lesson 06 gives the board eyes, so it can answer questions about a picture as well as a reading.
