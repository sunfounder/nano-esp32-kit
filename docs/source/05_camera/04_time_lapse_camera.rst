.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
04 Time-Lapse Camera
====================

*You will leave the board alone for a minute and come back to a stack of photos, one every few
seconds, each with its own number.*

**What is new here.** Every photo so far needed a finger. This lesson removes the finger: a
timer decides when to shoot, and the sketch keeps running whether or not anyone is watching.

In this lesson, you will build:

* a photo every few seconds, driven by ``millis`` rather than by ``delay``
* one line in the Serial Monitor per photo: its name and size
* a stop after a hundred photos, so the card cannot silently fill up

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* a micro SD card, FAT32, with room for a few hundred photos

**Three steps to see it**

#. Install **SunFounder Nano ESP32 Extension** from the Library Manager - it brings in
   **Adafruit GFX Library**, **Adafruit ST7735 and ST7789 Library** and **esp_new_jpeg**.
#. Board: **Arduino Nano ESP32**, and **Tools → Pin Numbering → By Arduino pin**.
#. Insert the card, switch the expansion board **off**, upload, switch it **on**, then press
   **RESET**.

You should see one line per photo in the Serial Monitor: the file name with its size, then
``(1 of 100)`` and so on.

2. Code
-------

Open the sketch of this lesson,
``05_camera/04_time_lapse_camera/04_time_lapse_camera.ino``, and upload it.

**One thing to notice.** The interval is a comparison, not a wait. ``delay`` would hold the
whole loop for ten seconds, so nothing else could run; ``millis`` lets the loop come back every
time and the clock decide:

.. code:: cpp

   if (shots > 0 && millis() - lastShot < INTERVAL) {
     return;
   }
   lastShot = millis();

**The number in the name follows the count.** Each file is named after the shot it is, so the
files sort in order on the card:

.. code:: cpp

   snprintf(path, sizeof(path), "/sdcard/lapse_%04u.jpg", (unsigned)shots + 1);

.. note::

   **Going deeper — only if you are curious.** ``millis`` wraps after about 49 days, which is
   why the comparison is written as a subtraction - it stays correct across the wrap, while
   ``if (millis() > lastShot + INTERVAL)`` does not. A time-lapse is the first sketch in this
   chapter where that matters.

.. literalinclude:: ../_code/05_camera/04_time_lapse_camera/04_time_lapse_camera.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - change ``INTERVAL`` from ``10000`` to ``1000``
        - one photo a second
    *   - press RESET in the middle of a run
        - the count starts again at 1, so ``lapse_0001.jpg`` is overwritten
    *   - leave it running for two minutes at one second
        - about 120 files: the card, not the code, is the limit
    *   - cover the lens halfway through
        - the later files get smaller, and the size printed for each one drops

**Then try a challenge.** Make the interval shrink every ten photos, from five seconds down to
one. The state is one extra variable and the same subtraction.

4. Troubleshooting
------------------

**no card - nothing will be recorded.**
 * *Cause:* the card is missing, not FAT32, or the board is switched off.
 * *Solution:* format as FAT32 and reinsert; the mount retries at two clocks before giving up.

**The Serial Monitor stops after a hundred photos.**
 * *Cause:* ``MAX_SHOTS`` ends the run on purpose.
 * *Solution:* raise the constant, or change the prefix and start a new run.

**The same file is overwritten after a reset.**
 * *Cause:* the count starts at 1 again each boot.
 * *Solution:* change the prefix in the file name, or delete the old files first.

5. Summary
----------

You can now leave the camera running on its own:

* an interval is a comparison with ``millis``, never a ``delay``
* the wrap-safe form is ``millis() - lastShot``, not ``millis() > lastShot + interval``
* a reset starts the numbering again, so the prefix is what keeps runs apart

Next the card's photos become something you can browse: an album, one page at a time.
