.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
04 TFT Clock
============

*You will put the real time on the little screen: a big clock that ticks once a second, with
the seconds underneath and the date below them.*

**What is new here.** Earlier in this chapter you read the time from an internet time server
on the Serial Monitor. This lesson shows the same time on the panel, and it is about the one
problem a screen has that the Serial Monitor does not: **redrawing**.

In this lesson, you will build:

* connect to Wi-Fi and set the clock from a time server
* draw hours, minutes, seconds and the date in three sizes
* redraw only when the second changes, so the clock does not flicker

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the 2.4-inch TFT panel that plugs into it
* a **2.4 GHz** Wi-Fi network

**Three steps to see it**

#. Install **Adafruit GFX Library** and **Adafruit ST7735 and ST7789 Library**.
#. Edit ``WIFI_SSID`` and ``WIFI_PASS`` at the top of the sketch.
#. Board: **Arduino Nano ESP32**, then switch the expansion board **off**, upload, switch it
   **on**, and press **RESET**.

You should see ``time server ok`` on the Serial Monitor, then a large clock ticking once a
second.

.. note::

   ``A0`` and ``A1`` belong to the panel, so a clock sketch that also reads a sensor has to put
   that sensor on ``A2`` or ``A3``. ``A4`` to ``A7`` are the chip's second analog unit, which
   cannot be read while Wi-Fi is on - and this sketch turns Wi-Fi on. This lesson has no sensor: it
   needs only the network.

2. Code
-------

Open the sketch of this lesson, ``04_iot/04_tft_clock/04_tft_clock.ino``, and
upload it.

**One thing to notice.** The clock is not redrawn on a timer. It is redrawn **on change**:
comparing the second with the last one drawn turns a flickering screen into one clean update
per second:

.. code:: cpp

   if (now.tm_sec == lastSecond) { delay(50); return; }
   lastSecond = now.tm_sec;

**Two digits, always.** A clock that shows ``9:05:7`` looks broken. ``%02d`` is what makes a
field two characters wide:

.. code:: cpp

   snprintf(buffer, sizeof(buffer), "%02d:%02d", now.tm_hour, now.tm_min);

.. note::

   **Going deeper — only if you are curious.** ``configTime`` starts a background task that asks
   a time server once and then keeps the offset; ``getLocalTime`` afterwards needs no network at
   all. Its first argument is the timezone in **seconds**, which is why eight hours is written
   ``8 * 3600``. And the date fields are offsets from 1900 and from January, so they are read
   with ``+1900`` and ``+1`` - a C convention from 1970 that is still there.

.. literalinclude:: ../_code/04_iot/04_tft_clock/04_tft_clock.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - ``configTime(8 * 3600, ...)`` → ``0``
        - the clock jumps to UTC: your timezone is that one number
    *   - the hours' ``setTextSize(6)`` → ``7``
        - the digits grow until they no longer fit across 320 pixels
    *   - remove the ``lastSecond`` check
        - the whole screen flickers: that is a full redraw many times a second
    *   - ``ST77XX_CYAN`` (the hours) → ``ST77XX_WHITE``
        - one colour changes, nothing else moves

**Then try a challenge.** Write the time in words as well - "twenty past nine" - from the same
numbers. Drawing is solved; this one is about turning 0 to 59 into the right words.

4. Troubleshooting
------------------

**no Wi-Fi on the panel.**
 * *Cause:* the placeholder name and password are still in the sketch, or the network is 5 GHz.
 * *Solution:* edit the two constants, and use a 2.4 GHz network.

**Wi-Fi connects but the clock says no time yet.**
 * *Cause:* the time server has not answered yet; it can take a few seconds.
 * *Solution:* wait - the sketch retries every second. If it never arrives, the network may
   block the time protocol.

**The time is hours off.**
 * *Cause:* the timezone offset is wrong for where you are.
 * *Solution:* the first argument to ``configTime`` is the offset in seconds.

**The screen shows two clocks on top of each other.**
 * *Cause:* the values are drawn without clearing the area first.
 * *Solution:* the sketch fills the field's background before the digits; keep that call.

5. Summary
----------

You can now put real time on a screen without flicker:

* ``configTime`` plus ``getLocalTime`` gives a real clock on a board with no battery
* redraw when the value changes; that condition is the design
* format the string first, draw it second

Next the chapter turns to the camera, where the thing being shown is not a number but a
picture - and a picture changes thirty times a second.
