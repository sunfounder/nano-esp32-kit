.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _time_lapse_camera:

04 Time-Lapse Camera
====================

*You will leave the board alone for a minute and come back to a few photos, one every ten
seconds, each with its own number.*

**What is new here.** Every photo so far needed a finger. This lesson removes the finger: a timer
decides when to shoot, and the sketch keeps running whether or not anyone is watching.

**The panel is not used in this lesson.** The sketch never starts the display, so the Serial
Monitor is the output; the panel may keep the last picture it showed. The camera and the card do
all the work.

In this lesson, you will build:

* a photo every ten seconds, driven by ``millis`` rather than by ``delay``
* one line in the Serial Monitor per photo: its name and size
* a stop after a hundred photos, so the card cannot silently fill up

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
    *   - the camera module, already fitted to that board
        - \-
    *   - a microSD card, FAT32, in the card slot
        - \-

**Software Requirements**

Install **SunFounder Nano ESP32 Extension** from **Tools > Manage Libraries**. It brings
**Adafruit GFX Library**, **Adafruit ST7735 and ST7789 Library** and **esp_new_jpeg** with it, so
there is nothing else to fetch. The board package and the pin-numbering setting are on
:doc:`/get_start/first_run`; :doc:`/get_start/libraries` lists every library the course uses.

**Wiring**

No wiring: the camera module and the card slot are part of the expansion board. Insert the card
**label up**; the board mounts it at ``/sdcard``.

2. Code
-------

#. Open the sketch: **File > Open**, then
   ``05_camera/04_time_lapse_camera/04_time_lapse_camera.ino`` in the code you downloaded.
#. Insert a FAT32 microSD card in the card slot.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**.
#. Leave the board running for a minute.

**Expected result**

.. code-block:: text

   Time-Lapse Camera
   one photo every 10 s, up to 100 photos
   /sdcard/lapse_0001.jpg  84210 bytes
   (1 of 100)
   /sdcard/lapse_0002.jpg  85366 bytes
   (2 of 100)

The first line comes from ``setup()`` about three seconds after RESET. The schedule line is printed
once the card and the camera have been tried. The first photo is taken immediately, and the next
one about ten seconds later. The monitor prints a path line with the byte count, then ``(N of 100)``
for each successful photo. The byte count belongs to the scene, so the numbers above are
illustrative; the file names and the counter are not. The run stops by itself after ``(100 of 100)``,
and nothing more is printed until RESET.

The sketch does not touch the panel or the button; the only output is the monitor and the files on
the card.

.. literalinclude:: ../_code/05_camera/04_time_lapse_camera/04_time_lapse_camera.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, print the title,
                           card mount (a line if it fails), camera start (two lines if it
                           fails), print the interval and the limit
   loop      ->  no card, or 100 photos already taken? wait 1 s and return
             ->  a photo has been taken and the interval has not passed? return
             ->  lastShot = millis(); build /sdcard/lapse_NNNN.jpg from the count + 1,
                 captureJpeg(&len, 85), write, free
                 success: count += 1, print "(N of 100)"
             ->  wait 20 ms, then go round again

**The interval is a comparison, not a wait.** ``delay`` would hold the whole loop for ten seconds
and nothing else could run; ``millis`` lets the loop come back at once and the clock decide:

.. code-block:: cpp

   if (shots > 0 && millis() - lastShot < INTERVAL) {
     return;
   }
   lastShot = millis();

The subtraction form stays right when ``millis()`` wraps after about 49 days; a test written as
``millis() > lastShot + INTERVAL`` would fail at the wrap. ``lastShot`` is set to the current time
before the photo is taken, so the ten seconds are measured from the start of the attempt rather
than from the end of the file write.

**The first photo does not wait.** ``shots`` starts at 0, so the ``shots > 0`` part of the interval
test is false on the first pass and the first frame is saved as soon as ``setup()`` returns. Every
pass after that has a timestamp in ``lastShot`` and waits for the interval. The test at the top of
the loop gives the sketch a quiet idle state as well:

.. code-block:: cpp

   if (!ext.sd.mounted() || shots >= MAX_SHOTS) {
     delay(1000);
     return;
   }

That is why the monitor prints ``(1 of 100)`` straight after the schedule line, and why a full run
is 99 intervals rather than 100. With no card mounted, or after the hundredth photo, the loop waits
a second and does nothing else.

**Each file is numbered from the count.** ``shots`` counts the photos that were actually written:

.. code-block:: cpp

   char path[48];
   snprintf(path, sizeof(path), "/sdcard/lapse_%04u.jpg", (unsigned)shots + 1);
   if (saveJpeg(path)) {
     shots++;
     Serial.printf("(%u of %u)\n", shots, MAX_SHOTS);
   }

The next name is ``shots + 1`` because the counter is advanced only after a successful write; a
failed attempt leaves the number alone and tries the same name again. The ``%04u`` format pads the
number to four digits, so the card's name order is also the order the photos were taken. A RESET
starts the counter at 0 again, so the next run overwrites ``lapse_0001.jpg`` and carries on
through the names it used before.

**A photo is still a fresh JPEG.** Nothing about the still changed with the timer: ``saveJpeg``
takes its own frame, has the library encode it at quality 85, writes the bytes and frees them:

.. code-block:: cpp

   bool saveJpeg(const char *path) {
     size_t len = 0;
     uint8_t *jpg = ext.camera.captureJpeg(&len, 85);
     if (!jpg) return false;

     bool ok = false;
     FILE *file = ext.sd.open(path, "wb");
     if (file) {
       ok = (fwrite(jpg, 1, len, file) == len);
       ext.sd.close(file);
     }
     free(jpg);
     if (ok) Serial.printf("%s  %u bytes\n", path, (unsigned)len);
     return ok;
   }

The return value is what the loop tests before it prints the ``(N of 100)`` line. ``free(jpg)`` is
part of every path that got bytes from ``captureJpeg``, successful write or not.

**The card comes before the camera.** The two starts are ordered, and neither failure stops the
sketch:

.. code-block:: cpp

   if (!ext.sd.begin()) {
     Serial.println("no card - nothing will be recorded");
   }
   if (!ext.camera.begin()) {
     Serial.printf("camera init failed: %d\n", ext.camera.lastError());
     Serial.println("no camera - nothing to record");
   }
   Serial.printf("one photo every %lu s, up to %u photos\n", INTERVAL / 1000, MAX_SHOTS);

On this board the card has to be mounted before the camera starts; the other order makes the mount
fail. With no card, the loop's first test makes it idle and the monitor says why. With a card but no
camera, the loop keeps trying to capture; every attempt returns nothing, so no file appears and no
photo line is printed. The schedule line is printed in both cases, so read the two lines above it
before trusting a silent run.

3. Experiment
-------------

**Vary one thing at a time.** Upload after each change and watch the Serial Monitor:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``INTERVAL`` ``10000`` → ``1000``
        - one photo every second, with the first still immediate; a full run ends in about 100 s
          instead of about 17 minutes
    *   - ``MAX_SHOTS`` ``100`` → ``3``
        - the run stops after ``(3 of 3)`` and the monitor goes quiet
    *   - press RESET in the middle of a run
        - the count starts at 1 again and ``lapse_0001.jpg`` is overwritten
    *   - take the card out and press RESET
        - ``no card - nothing will be recorded`` and the schedule line appear; no photo lines
    *   - cover the lens halfway through
        - the later files are smaller, and the byte count printed for each one drops: JPEG
          compresses a dark scene smaller
    *   - ``captureJpeg(&len, 85)`` → ``captureJpeg(&len, 10)``
        - every file is smaller; the number of photos and the timing do not change

**Try it yourself.** No upload needed. Work out when a full run ends: 100 photos, the first
immediate, then 99 intervals of ten seconds, which is 990 s, or about 16.5 minutes. Do the same
arithmetic for one-second intervals: 99 s. The schedule line states both constants, so the answer
is already on the monitor.

**Further exercise.** Make the interval shorten every ten photos, from ten seconds down to two.
The state is one more variable, the subtraction stays the same, and the ``(N of 100)`` counter
already tells you which block of ten you are in. A second exercise is a one-letter run tag in the
file name, so a later run does not overwrite the files of an earlier one.

4. Troubleshooting
------------------

**``no card - nothing will be recorded`` appears.**

* **Cause:** no card in the slot, the card is not FAT32, or the expansion board is switched off -
  the card is unpowered then.
* **Solution:** insert a FAT32 card label up, switch the board on, and press RESET. The schedule
  line still prints; no photo will be saved until the card mounts at start-up.

**``camera init failed: 261`` appears.**

* **Cause:** no camera answered - the expansion board is switched off, or the camera ribbon is not
  seated. The line below, ``no camera - nothing to record``, is the same failure in words.
* **Solution:** switch the board on and press RESET. If the line stays, switch off, reseat the
  ribbon with the gold contacts facing down, then switch on and press RESET. ``261`` is
  ``ESP_ERR_NOT_FOUND``, the camera's own "no SCCB ACK".

**The monitor prints the starting lines and then nothing.**

* **Cause:** the card did not mount, so the loop idles; the camera did not start, so every capture
  fails silently; or the run already wrote ``MAX_SHOTS`` photos and stopped on purpose.
* **Solution:** read the lines after the title; ``no card - nothing will be recorded`` is the first
  case and ``camera init failed`` is the second. For the third, raise ``MAX_SHOTS`` or change the
  file prefix and start a new run.

**The same file name is overwritten after a RESET.**

* **Cause:** the counter starts at 0 on every boot, so the names begin at ``lapse_0001.jpg``
  again.
* **Solution:** change the prefix in the file name for a new run, or delete the old files before
  starting.

**The byte count changes from photo to photo.**

* **Cause:** JPEG compresses the picture, and a dark or simple scene compresses smaller.
* **Solution:** nothing to fix; the size is a property of the scene. The preview's raw frame of
  614400 bytes was fixed, a JPEG is not.

5. Summary
----------

You can now leave the camera running on its own:

* an interval is a comparison with ``millis``, never a ``delay``
* the first photo is immediate, and the interval starts its clock at the attempt, not the write
* the name follows the count, and the count advances only after a successful write
* ``MAX_SHOTS`` is the stop, and a RESET starts the numbering again

Next the card's photos become something you can browse: an album, one page at a time.
