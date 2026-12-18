.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
02 Camera Preview on TFT
========================

*You will see yourself on the little screen, moving, a fraction of a second behind - a
viewfinder built out of the camera and the panel you already have.*

**What is new here.** Two devices that speak different languages have to meet: the camera
gives you raw **pixels** (or a JPEG), the panel wants **pixels**. ``ext.display.drawFrame``
does the translation, so this lesson is about showing a live frame and living with its latency.

In this lesson, you will build:

* a live picture on the panel, refreshed as fast as the camera allows
* a frame counter on the Serial Monitor, so you can see the real speed
* a preview that keeps running even when a frame fails

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the 2.4 inch TFT panel that plugs into it

**Three steps to see it**

#. Install **SunFounder Nano ESP32 Extension** from the Library Manager - it brings in
   **Adafruit GFX Library**, **Adafruit ST7735 and ST7789 Library** and **esp_new_jpeg**.
#. Board: **Arduino Nano ESP32**, and **Tools → Pin Numbering → By Arduino pin**.
#. Switch the expansion board **off**, upload, switch it **on**, then press **RESET**.

You should see a small live picture in the middle of the panel and a frame count in the
Serial Monitor.

.. note::

   The expansion board's power switch matters twice here: with it **off** the upload works
   and the panel stays dark, and with it **on** the camera and the panel both draw power.
   That is why the order above ends with the switch, then RESET.

2. Code
-------

Open the sketch of this lesson,
``05_camera/02_camera_preview_tft/02_camera_preview_tft.ino``, and upload it.

**One thing to notice.** The whole loop is three calls: take a frame, show it, give it back.
The frame must be released, or the camera runs out of buffers and the picture freezes:

.. code:: cpp

   camera_fb_t *frame = ext.camera.capture();
   if (!frame) return;
   ext.display.drawFrame(frame, 0, 0);   // convert or decode, scaled to the panel
   ext.camera.release(frame);           // never forget this one

.. note::

   **Going deeper — only if you are curious.** ``ext.display.drawFrame`` knows both the
   YUV422 pixels of the camera and JPEG frames, scales the picture to the panel and centres
   it; its last two arguments rotate and mirror the picture. A VGA YUV422 frame is
   640 x 480 x 2 bytes, which is why the driver owns the buffers and nothing is kept between
   frames.

.. literalinclude:: ../_code/05_camera/02_camera_preview_tft/02_camera_preview_tft.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - wave your hand in front of the lens
        - the picture follows with a visible delay, then stops when you stop
    *   - the two numbers in ``drawFrame(frame, 0, 0)`` that place the picture
        - it moves on the panel; the camera does not care
    *   - remove ``ext.camera.release(frame);``
        - the picture freezes after a few frames: the buffers are all in use
    *   - cover the lens
        - the picture goes dark; the byte count printed stays the same, because a raw frame
          is not compressed

**Then try a challenge.** Draw the same frame twice, and mirror one copy: ``drawFrame`` takes a
rotation and a flip bit (``SNE_FLIP_H`` / ``SNE_FLIP_V``) after the two position numbers.

4. Troubleshooting
------------------

**The panel stays black.**
 * *Cause:* the expansion board is switched off, or the camera failed before the panel was
   initialised.
 * *Solution:* switch the board on and watch the Serial Monitor: ``camera format`` must appear
   before the screen clears.

**The picture is diagonal stripes or noise.**
 * *Cause:* the panel's colour order does not match, or the frame is being drawn while the camera
   is still writing it.
 * *Solution:* if the noise is steady stripes, report it with a photo — that is a panel setting and
   not something the sketch should change. If the noise moves, a frame is being released too early;
   draw it before ``ext.camera.release``.

**The preview runs at one or two frames per second.**
 * *Cause:* a frame is not being returned, so the driver waits for a free buffer.
 * *Solution:* make sure ``ext.camera.release`` is reached on every path.

5. Summary
----------

You can now show a live picture on the panel:

* ``ext.camera.capture``, ``ext.display.drawFrame``, ``ext.camera.release`` - three calls per frame
* the drawing position is yours; the camera knows nothing about the panel
* a frame that is not released costs you the whole preview

Next the preview becomes a camera: a button takes the picture, and the picture becomes a file
on the card.
