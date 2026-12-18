.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _pocket_digital_camera:

03 Pocket Digital Camera
========================

*You will point the board at something, press the BOOT button, and have the picture on the
screen for a moment - and also on the card, as a file you can open on a computer.*

**What is new here.** The panel has shown a live picture but kept nothing. This lesson adds a
shutter: BOOT takes a fresh frame, the library encodes it as JPEG, and the file lands on the card
while the preview keeps running.

In this lesson, you will build:

* a viewfinder, a shutter and a card working in one loop
* save a still photo as a numbered JPEG file on the card
* keep the preview running when the card is missing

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
    *   - the 2.4-inch TFT panel, already mounted on that board
        - \-
    *   - a microSD card, FAT32, in the card slot
        - \-

The shutter is the **BOOT** button already on the board; no switch is added.

**Software Requirements**

Install **SunFounder Nano ESP32 Extension** from **Tools > Manage Libraries**. It brings
**Adafruit GFX Library**, **Adafruit ST7735 and ST7789 Library** and **esp_new_jpeg** with it, so
there is nothing else to fetch. The board package and the pin-numbering setting are on
:doc:`/get_start/first_run`; :doc:`/get_start/libraries` lists every library the course uses.

**Wiring**

No wiring: the camera module, the panel and the card slot are part of the expansion board. The
shutter is the board's **BOOT** button. Insert the card **label up**; the board mounts it at
``/sdcard``.

2. Code
-------

#. Open the sketch: **File > Open**, then
   ``05_camera/03_pocket_digital_camera/03_pocket_digital_camera.ino`` in the code you downloaded.
#. Insert a FAT32 microSD card in the card slot.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**.
#. Point the camera, then press **BOOT** once to take a photo.

**Expected result**

.. code-block:: text

   Pocket Digital Camera
   card mounted, press BOOT to shoot
   /sdcard/photo_0001.jpg  84210 bytes
   saved #1
   /sdcard/photo_0002.jpg  85114 bytes
   saved #2

The first two lines come from ``setup()``. The panel shows the live view; after each press the same
message as the monitor, ``saved #1``, appears at the bottom centre of the panel for about a second.
The byte count belongs to the scene, so the numbers above are illustrative; the file names and the
order the lines appear in are not. The number starts at 1 again after every RESET, so a later run
overwrites ``photo_0001.jpg``.

.. literalinclude:: ../_code/05_camera/03_pocket_digital_camera/03_pocket_digital_camera.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, print the title,
                           card mount (the result is kept for the message),
                           ext.camera.begin() -> failed: "camera init failed: N",
                           "no camera", stop
                           panel in landscape 320 x 240, BOOT as an input with pull-up,
                           print "card mounted, press BOOT to shoot" or "no card - preview only"
   loop      ->  ext.camera.capture(); drawFrame(frame) full screen; release(frame)
             ->  read BOOT; a LOW edge while the card is mounted?
                     build /sdcard/photo_NNNN.jpg, captureJpeg(&len, 85),
                     open, fwrite, close, free
                     success: number += 1, print "saved #N", toast "saved #N"
                     failure: print "write failed", red toast "write failed"
             ->  remember this reading for the next pass (the edge test)

**The preview and the shutter share one loop.** Every pass takes a frame, draws it full screen and
gives it back; only then is the button read:

.. code-block:: cpp

   camera_fb_t *frame = ext.camera.capture();
   if (frame) {
     ext.display.drawFrame(frame);      // full-screen preview
     ext.camera.release(frame);
   }

The shutter therefore never holds a preview frame: with the frame already released, it asks the
camera for a new one. ``drawFrame(frame)`` uses the default position, which is the top left corner,
so the preview fills the panel.

**BOOT is a press, not a hold.** The button is wired to ground and read with the internal pull-up,
so it reads LOW while it is held:

.. code-block:: cpp

   static bool lastPressed = false;
   bool pressed = digitalRead(SHUTTER) == LOW;
   if (pressed && !lastPressed && ext.sd.mounted()) {
     char path[48];
     snprintf(path, sizeof(path), "/sdcard/photo_%04u.jpg", photoNumber);
     if (saveJpeg(path)) {
       photoNumber++;
       Serial.printf("saved #%u\n", photoNumber - 1);
       ext.display.toastf("saved #%u", photoNumber - 1);
     } else {
       Serial.println("write failed");
       ext.display.toast("write failed", ST77XX_RED);
     }
   }
   lastPressed = pressed;

``lastPressed`` is the previous reading, so the action needs the transition from not pressed to
pressed. A finger that stays on the button is one photo. ``static`` keeps the previous reading
alive between calls to ``loop()``. The card is part of the test as well: with no mounted card the
press is ignored and the preview simply continues.

**The name follows the count.** The ``%04u`` format pads the counter to four digits, so the card's
name order is also the order the photos were taken. ``photoNumber`` is a count of files this run
wrote, not a record kept on the card: it starts at 1 in every sketch run, which is why a RESET
rewrites the names from the start. On a failure the counter does not move, and the reader sees
``write failed`` instead of ``saved #N``.

**The shutter takes its own frame, encoded as JPEG.** The still is not the preview frame: it is a
second capture, converted by the library and handed back as a fresh block of bytes:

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

``85`` is the JPEG quality: a higher number means a larger file and fewer visible blocks. The
frame inside the camera is released by ``captureJpeg`` before it returns, so this function owns the
bytes and has to ``free`` them. The ``jpg`` pointer is not the camera's frame buffer: it is a
separate block of encoded picture bytes, which is what gets written to the card.

**The card mounts before the camera.** The order is deliberate, and the two failures are not
treated alike:

.. code-block:: cpp

   bool haveCard = ext.sd.begin();
   if (!ext.camera.begin()) {
     Serial.printf("camera init failed: %d\n", ext.camera.lastError());
     Serial.println("no camera");
     while (true) delay(1000);
   }
   ext.display.begin(1);                 // landscape 320 x 240

On this board the card mount has to happen before the camera starts; the other order makes the
mount fail. A missing card only costs the file: ``haveCard`` picks the message and the preview
still runs, and the loop asks ``ext.sd.mounted()`` before every save. A missing camera stops the
sketch, because there is nothing to show. ``camera init failed: N`` and ``no camera`` are printed
before the panel is started, so a camera that fails leaves the panel dark.

3. Experiment
-------------

**Vary one thing at a time.** Upload after each change, then press BOOT and watch the panel and the
Serial Monitor:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - press BOOT once
        - ``saved #1`` on the panel for about a second, and in the monitor a
          ``/sdcard/photo_0001.jpg  84210 bytes`` line followed by ``saved #1``
    *   - hold BOOT down
        - still one photo: the press is an edge, not a level
    *   - take the card out and press RESET
        - the monitor prints ``no card - preview only``; the preview still runs, and pressing BOOT
          does nothing
    *   - press RESET after a few photos, then press BOOT again
        - ``saved #1`` again: the new ``photo_0001.jpg`` overwrites the old one
    *   - ``captureJpeg(&len, 85)`` → ``captureJpeg(&len, 10)``
        - the saved file becomes smaller and visibly blocky; the preview does not change, because
          the preview frame is never encoded
    *   - ``drawFrame(frame)`` → ``drawFrame(frame, 0, 40)``
        - the preview moves 40 px down with a black strip at the top; saving is unaffected

**Try it yourself.** No upload needed. Read the files on a computer: the four-digit padding keeps
``photo_0009.jpg`` before ``photo_0010.jpg`` in name order. Open one and compare it with the panel
at the instant you pressed: the still was taken after the preview frame you were looking at, so a
hand that moved during the press is in a different place in the file.

**Further exercise.** Add a two second self timer: press BOOT, show a countdown on the panel, then
save. It is one more state and the same ``millis()`` arithmetic as the reaction game, and the
``saveJpeg`` function does not change.

4. Troubleshooting
------------------

**``no card - preview only`` appears at start-up.**

* **Cause:** no card in the slot, the card is not FAT32, or the expansion board is switched off -
  the card is unpowered then.
* **Solution:** insert a FAT32 card label up, switch the board on, and press RESET. A press of BOOT
  is ignored while the card is not mounted, and the sketch tries the mount only at start-up.

**``write failed`` appears when BOOT is pressed.**

* **Cause:** the card is full, or it was removed after start-up, so the write fails or returns
  short.
* **Solution:** check the card's free space and its seating, then press RESET. The monitor prints
  the byte count only when the whole file was written.

**``camera init failed: 261`` appears and the sketch stops.**

* **Cause:** no camera answered - the expansion board is switched off, or the camera ribbon is not
  seated. It is checked before the panel is started, so the panel stays dark.
* **Solution:** switch the board on and press RESET. If the line stays, switch off, reseat the
  ribbon with the gold contacts facing down, then switch on and press RESET. ``261`` is
  ``ESP_ERR_NOT_FOUND``, the camera's own "no SCCB ACK".

**Nothing happens when BOOT is pressed.**

* **Cause:** the card is not mounted (the monitor says ``no card - preview only``), so the press is
  ignored.
* **Solution:** fix the card first and press RESET. With a mounted card, the same press writes
  ``photo_0001.jpg``.

**The photo shows a different moment from the preview.**

* **Cause:** the still is a fresh frame: ``captureJpeg`` takes its own when you press, after the
  frame that was on the screen.
* **Solution:** hold the camera still at the press. The gap is part of the design, not a fault.

**The byte count changes from photo to photo.**

* **Cause:** JPEG compresses the picture, and a dark or simple scene compresses smaller. The raw
  frame of the preview is the fixed 614400 bytes; a JPEG is not.
* **Solution:** nothing to fix. Read the number as a property of the picture, not as a test result.

5. Summary
----------

You can now build a camera that keeps what it sees:

* a viewfinder, a shutter and a card fit in one loop; the shutter is checked after the frame is
  released
* mount the card before the camera, and treat a press as an edge
* the shutter takes its own fresh frame, encodes it as JPEG, and writes it as a numbered file
* a RESET starts the numbering at 1 again, so the same names are overwritten

Next the finger goes away: photos every ten seconds on their own, with a numbered file name.
