.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _tft_clock:

04 TFT Clock
============

*You will put the real time on the little screen: a big clock that ticks once a second, with the
seconds underneath and the date below them.*

**What is new here.** Earlier in this chapter you read the time from an internet time server on
the Serial Monitor. This lesson shows the same time on the panel. The drawing is the screen
chapter's - the panel is cleared once at startup, and after that only the field that changed is
painted - so the new part is the seam between the two: numbers that arrive from the network have
to become three short lines that fit the screen.

In this lesson, you will build:

* connect to Wi-Fi and set the clock from a time server
* draw hours, minutes, seconds and the date in three sizes
* repaint only the field that changed, so the clock does not flicker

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

**Software Requirements**

Install **SunFounder Nano ESP32 Extension** from **Tools > Manage Libraries**; it drives the panel
and brings the display libraries with it. Nothing else is needed.

**Pins the panel occupies**

The panel is part of the expansion board, so nothing is wired to it. It keeps these four pins,
which are therefore not available to anything else in this chapter:

.. list-table::
    :widths: 26 26 48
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

.. note::

   ``A0`` and ``A1`` belong to the panel, so a clock sketch that also reads a sensor has to put
   that sensor on ``A2`` or ``A3``. ``A4`` to ``A7`` are the chip's second analog unit, which
   cannot be read while Wi-Fi is on - and this sketch turns Wi-Fi on. This lesson has no sensor: it
   needs only the network.

2. Code
-------

#. Open the sketch: **File > Open**, then ``04_iot/04_tft_clock/04_tft_clock.ino`` in the code you
   downloaded.
#. Edit ``WIFI_SSID`` and ``WIFI_PASS`` at the top of the sketch.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**.

**Expected result**

.. code-block:: text

   Digital Clock
   showing the clock
   2024-05-02
   2024-05-02
   2024-05-02

The panel shows a large cyan ``14:03``, the seconds in yellow below it, the date in white under
that, and ``Nano ESP32`` at the bottom. While the board joins the network the panel reads
``connecting to Wi-Fi``; if the join fails the panel turns red and the monitor prints
``Wi-Fi failed - check the two constants at the top``. Before the time server answers, the panel
says ``no time yet``. The date on the monitor is the same line the panel shows, printed once per
second; the numbers above are illustrative.

.. figure:: img/tft_clock.png
    :width: 100%
    :align: center

    The four panels the sketch shows, drawn from its own coordinates and the panel's 5x7 font:
    joining the network, the time server's answer, the clock, and the red line that appears
    while the answer is still outstanding.

.. literalinclude:: ../_code/04_iot/04_tft_clock/04_tft_clock.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, print the title, panel in landscape,
                           panel prints "connecting to Wi-Fi"; join the network (20 s timeout)
                           -> failed: red "no Wi-Fi" on the panel, one serial line, stop here
                           -> joined: configTime(...), panel shows "time server ok" for 0.8 s,
                                      then clears it and the serial prints "showing the clock"
   loop      ->  getLocalTime(&now, 1000): no answer yet -> red "no time yet", wait 1 s
             ->  the second has not changed? wait 50 ms and return
             ->  repaint: HH:MM, :SS, the date and the board name

**Only the field that changed is painted.** The screen chapter's rule, and the one the snake
lesson put into practice: clear the panel once, then paint what moved. The background colour of a
field covers its old value, so the seconds - always three characters - need no erase. Three
last-seen values decide which field is due: the seconds every second, the time once a minute,
the date once a day:

.. code-block:: cpp

   static int lastSecond = -1;
   static int lastMinute = -1;
   static int lastDay = -1;
   if (now.tm_sec == lastSecond) {
     delay(50);
     return;
   }
   lastSecond = now.tm_sec;

**Two digits, always.** A clock that shows ``9:5`` looks broken. ``%02d`` is what makes a field two
characters wide, and the whole line is built in a buffer before the panel is touched:

.. code-block:: cpp

   char line[16];
   snprintf(line, sizeof(line), "%02d:%02d", now.tm_hour, now.tm_min);
   ext.display.setTextSize(6);
   ext.display.setCursor(18, 56);
   ext.display.print(line);

**Three sizes, one screen.** The same buffer is reused for the hours, the seconds and the date:
each time the text size, the colour and the cursor change, and the panel draws one field more
prominently than the rest:

.. code-block:: cpp

   snprintf(line, sizeof(line), ":%02d", now.tm_sec);
   ext.display.setTextSize(3);
   ext.display.setTextColor(ST77XX_YELLOW, ST77XX_BLACK);
   ext.display.setCursor(18, 120);
   ext.display.print(line);

.. note::

   **Going deeper - only if you are curious.** ``configTime`` starts a background task that asks a
   time server once and keeps the offset; ``getLocalTime`` afterwards needs no network at all. Its
   first argument is the time zone in **seconds**, which is why eight hours is written
   ``8 * 3600``. And the date fields are offsets from 1900 and from January, so they are read with
   ``+1900`` and ``+1`` - a C convention from 1970 that is still there.

3. Experiment
-------------

**Vary one thing at a time.** Upload after each change and watch the panel:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``configTime(8 * 3600, ...)`` → ``0``
        - the clock jumps to UTC: your time zone is that one number
    *   - the hours' ``setTextSize(6)`` → ``7``
        - the digits grow until they no longer fit across 320 pixels
    *   - put ``ext.display.fillScreen(ST77XX_BLACK);`` back at the top of the frame
        - the panel flashes once a second: the flash the screen chapter warned about
    *   - ``ST77XX_CYAN`` (the hours) → ``ST77XX_WHITE``
        - one colour changes, nothing else moves

**Try it yourself.** No upload needed. Press **RESET** and watch the three panels in order:
``connecting to Wi-Fi``, then ``time server ok``, then the clock. That middle screen is not
decoration - it is the sketch telling you which of the two things failed, if the clock never
appears.

**Further exercise.** Write the time in words as well - "twenty past nine" - from the same numbers.
Drawing is solved; this one is about turning 0 to 59 into the right words.

4. Troubleshooting
------------------

**``no Wi-Fi`` on the panel.**

* **Cause:** the placeholder name and password are still in the sketch, or the network is 5 GHz.
* **Solution:** edit the two constants, and use a 2.4 GHz network.

**``no time yet`` stays on the panel.**

* **Cause:** the time server has not answered yet; it can take a few seconds.
* **Solution:** wait - the sketch asks once per second. If it never arrives, the network may block
  the time protocol.

**The time is hours off.**

* **Cause:** the time zone offset is wrong for where you are.
* **Solution:** the first argument to ``configTime`` is the offset in seconds.

**The screen shows two clocks on top of each other.**

* **Cause:** the values are drawn without clearing the screen first.
* **Solution:** the sketch clears the panel before the new frame; keep that call.

5. Summary
----------

You can now put real time on a screen without flicker:

* ``configTime`` plus ``getLocalTime`` gives a real clock on a board with no battery
* repaint only the field that changed, and clear the screen once
* format the string first, draw it second

The next lesson turns from something the board receives to something it asks for: a web service,
answering in JSON.
