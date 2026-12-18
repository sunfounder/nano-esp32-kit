.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
03 Pocket Digital Camera
========================

*You will point the board at something, press the BOOT button, and have the picture on the
screen for a moment - and also on the card, as a file you can open on a computer.*

**What is new here.** The previous lesson showed a live picture but kept nothing. This one adds
a shutter: BOOT takes a fresh frame, the library encodes it as JPEG, and the file lands on the
card while the preview keeps running.

In this lesson, you will build:

* a viewfinder, a shutter and a card working in one loop
* save a still photo as a numbered JPEG file
* keep the preview running when the card is missing

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the 2.4 inch TFT panel and a micro SD card, FAT32
* nothing else: the shutter is the BOOT button

**Three steps to see it**

#. Install **SunFounder Nano ESP32 Extension** from the Library Manager - it brings in
   **Adafruit GFX Library**, **Adafruit ST7735 and ST7789 Library** and **esp_new_jpeg**.
#. Board: **Arduino Nano ESP32**, and **Tools → Pin Numbering → By Arduino pin**.
#. Insert the card, then switch the expansion board **off**, upload, switch it **on**, and
   press **RESET**.

You should see ``press BOOT to shoot`` at the top and a live picture below it.

2. Code
-------

Open the sketch of this lesson,
``05_camera/03_pocket_digital_camera/03_pocket_digital_camera.ino``, and upload
it.

**One thing to notice.** The preview and the shutter share one loop: show a frame, release it,
check the button. When BOOT is pressed the sketch asks the camera for one more frame, already
encoded as JPEG, and writes it to the card:

.. code:: cpp

   camera_fb_t *frame = ext.camera.capture();
   if (frame) {
     ext.display.drawFrame(frame);
     ext.camera.release(frame);
   }
   if (pressed && !lastPressed && ext.sd.mounted()) {
     char path[48];
     snprintf(path, sizeof(path), "/sdcard/photo_%04u.jpg", photoNumber);
     if (saveJpeg(path)) photoNumber++;
   }

.. note::

   **Going deeper — only if you are curious.** ``ext.camera.captureJpeg(&len, 85)`` takes its own
   frame and encodes it as JPEG with ``esp_new_jpeg``, which is why it works with either camera
   module. ``ext.display.toastf`` shows the one-line confirmation. The card is mounted before the
   camera starts, because the other order makes the mount fail on this board.

.. literalinclude:: ../_code/05_camera/03_pocket_digital_camera/03_pocket_digital_camera.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - press BOOT once
        - ``saved #1`` appears at the bottom for a moment, and the Serial Monitor prints it too
    *   - hold BOOT down
        - still one photo: the press is an edge, not a level
    *   - take the card out and reset
        - the preview still runs, and the Serial Monitor says ``no card - preview only``
    *   - ``ext.display.drawFrame(frame)`` → ``ext.display.drawFrame(frame, 0, 40)``
        - the picture moves 40 px down the panel; saving is unaffected

**Then try a challenge.** Add a two second self timer: press, watch a countdown on the panel,
then save. One more state and the same ``millis`` arithmetic as the reaction game.

4. Troubleshooting
------------------

**write failed appears instead of saved.**
 * *Cause:* the card is not mounted, or it is full.
 * *Solution:* the Serial Monitor says ``card mounted`` at start-up or it does not; check
   ``ext.sd.mounted()``.

**The photo shows a different moment from the preview.**
 * *Cause:* the still is a fresh frame: ``captureJpeg`` takes its own when you press, so it is a
   fraction of a second after the frame on the screen.
 * *Solution:* hold the camera still at the press, or shorten the gap by doing the save less
   often.

**Nothing happens when BOOT is pressed.**
 * *Cause:* ``SHUTTER`` is ``SNE_BUTTON_BOOT`` in the sketch but the button is somewhere else.
 * *Solution:* on this board BOOT is Arduino pin 15; print ``digitalRead(15)`` to confirm.

5. Summary
----------

You can now build a camera that keeps what it sees:

* a viewfinder, a shutter and a card fit in one loop
* mount the card before the camera, and treat a press as an edge
* the preview is one frame after another; the shutter takes a fresh frame and writes it as JPEG

Next the card takes over: photos every few seconds, on their own, with a numbered file name.
