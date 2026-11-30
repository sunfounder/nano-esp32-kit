.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
07 Time-Lapse Camera
====================

*You will leave the board alone for a minute and come back to a stack of photos, one every few
seconds, each with its own number.*

**What is new here.** Every photo so far needed a finger. This lesson removes the finger: a
timer decides when to shoot, and the sketch keeps running whether or not anyone is watching.

In this lesson, you will build:

* a photo every few seconds, driven by ``millis`` rather than by ``delay``
* a header that counts down to the next shot
* a run that can be interrupted without losing what it already saved

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the 2.5 inch TFT panel that plugs into it
* a micro SD card, FAT32, with room for a few hundred photos

**Three steps to see it**

#. Install **Adafruit GFX Library** and **Adafruit ST7735 and ST7789 Library**.
#. Board: **Arduino Nano ESP32**, and **Tools → Pin Numbering → By Arduino pin**.
#. Insert the card, switch the expansion board **off**, upload, switch it **on**, then press
   **RESET**.

You should see a countdown in the header and a new file number every few seconds.

2. Code
-------

Open the sketch of this lesson,
``nanoesp32code/05_camera/05_time_lapse_camera/05_time_lapse_camera.ino``, and upload it.

**One thing to notice.** The interval is a comparison, not a wait. ``delay`` would stop the
preview; ``millis`` lets the screen keep running while the clock decides:

.. code:: cpp

   if (millis() - lastShot < INTERVAL_MS) { /* keep previewing */ return; }
   lastShot = millis();

**The number in the name must not repeat.** It comes from the count already on the card, so a
reset continues the sequence instead of overwriting:

.. code:: cpp

   snprintf(name, sizeof(name), "/TL_%04d.JPG", shot + 1);

.. note::

   **Going deeper — only if you are curious.** ``millis`` wraps after about 49 days, which is
   why the comparison is written as a subtraction - it stays correct across the wrap, while
   ``if (millis() > lastShot + INTERVAL)`` does not. A time-lapse is the first sketch in this
   chapter where that matters.

.. literalinclude:: ../_code/05_camera/05_time_lapse_camera/05_time_lapse_camera.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - change ``INTERVAL_MS`` from ``5000`` to ``1000``
        - one photo a second, and the countdown counts faster
    *   - press RESET in the middle of a run
        - numbering continues from the card, so no file is overwritten
    *   - leave it running for two minutes at one second
        - about 120 files: the card, not the code, is the limit
    *   - cover the lens halfway through
        - the later files get smaller, and the size in the header drops

**Then try a challenge.** Make the interval shrink every ten photos, from five seconds down to
one. The state is one extra variable and the same subtraction.

4. Troubleshooting
------------------

**The first photo never arrives.**
 * *Cause:* ``lastShot`` starts at zero, so the sketch waits a full interval before the first
   shot.
 * *Solution:* that is deliberate; set ``lastShot = millis() - INTERVAL_MS`` to shoot at once.

**The preview freezes during a save.**
 * *Cause:* the save blocks while the card writes.
 * *Solution:* unavoidable on one core; use a longer interval if it matters.

**The files stop at ``TL_9999``.**
 * *Cause:* the name format has four digits.
 * *Solution:* widen it in ``snprintf``, or start a new prefix.

5. Summary
----------

You can now leave the camera running on its own:

* an interval is a comparison with ``millis``, never a ``delay``
* the wrap-safe form is ``millis() - lastShot``, not ``millis() > lastShot + interval``
* continuing the numbering from the card means a reset never destroys a photo

Next the board stops keeping the photos and starts sending them over Wi-Fi.
