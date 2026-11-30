.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
03 Pocket Digital Camera
========================

*You will point the board at something, press the BOOT button, and have the picture on the
screen for a moment - and also on the card, as a file you can open on a computer.*

**What is new here.** The previous lesson showed a live picture but kept nothing. This one
does both jobs from a single frame: the picture on the screen and the picture in the file are
the same photograph, so what you see is what you saved.

In this lesson, you will build:

* a viewfinder, a shutter and a card working in one loop
* save the very frame that is on the screen, not a second one taken later
* keep the preview running when the card is missing

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the 2.5 inch TFT panel and a micro SD card, FAT32
* nothing else: the shutter is the BOOT button

**Three steps to see it**

#. Install **Adafruit GFX Library** and **Adafruit ST7735 and ST7789 Library**.
#. Board: **Arduino Nano ESP32**, and **Tools → Pin Numbering → By Arduino pin**.
#. Insert the card, then switch the expansion board **off**, upload, switch it **on**, and
   press **RESET**.

You should see ``press BOOT to shoot`` at the top and a live picture below it.

2. Code
-------

Open the sketch of this lesson,
``nanoesp32code/05_camera/03_pocket_digital_camera/03_pocket_digital_camera.ino``, and upload
it.

**One thing to notice.** One frame, two destinations. The frame is shown first, then the
shutter is checked, and if it was pressed the **same** ``frame`` is written to the card.
Taking a second photo for the file would show one picture and save another:

.. code:: cpp

   cameraShow(frame, draw);
   if (pressed && !lastPressed && cardReady) {
     cameraSaveJpeg(frame, path);      // the frame that is on the screen
   }
   esp_camera_fb_return(frame);

.. note::

   **Going deeper — only if you are curious.** ``cameraSaveJpeg`` writes the frame as a real
   JPEG file, converting and encoding first when the sensor does not produce JPEG itself -
   that is what the one extra library is for. The card is mounted before the camera starts,
   because the other order makes the mount fail on this board.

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
        - ``saved #1`` appears at the top, and the next press says #2
    *   - hold BOOT down
        - still one photo: the press is an edge, not a level
    *   - take the card out and reset
        - the preview still runs, and the top bar says ``no card - preview only``
    *   - change ``60 + (180 - h) / 2`` in ``drawRGBBitmap``
        - the picture moves on the panel; saving is unaffected

**Then try a challenge.** Add a two second self timer: press, watch a countdown on the panel,
then save. One more state and the same ``millis`` arithmetic as the reaction game.

4. Troubleshooting
------------------

**``could not create`` appears instead of ``saved``.**
 * *Cause:* the card is not mounted, or it is full.
 * *Solution:* the top bar says which; check ``card mounted`` in the Serial Monitor.

**The preview is smooth but the photo is of the wrong moment.**
 * *Cause:* a second frame was captured after the press.
 * *Solution:* keep using the frame that is already decoded, as this sketch does.

**Nothing happens when BOOT is pressed.**
 * *Cause:* ``SHUTTER`` is 15 in the sketch but the button is somewhere else.
 * *Solution:* on this board BOOT is Arduino pin 15; print ``digitalRead(15)`` to confirm.

5. Summary
----------

You can now build a camera that keeps what it sees:

* a viewfinder, a shutter and a card fit in one loop if the frame is reused
* mount the card before the camera, and treat a press as an edge
* the photo you saw and the photo you saved can be the same pixels

Next the card takes over: photos every few seconds, on their own, with a numbered file name.
