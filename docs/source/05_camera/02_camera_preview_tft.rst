.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
03 Camera Preview on TFT
========================

*You will see yourself on the little screen, moving, a fraction of a second behind - a
viewfinder built out of the camera and the panel you already have.*

**What is new here.** Two devices that speak different languages have to meet: the camera
gives you a **picture file**, the panel wants **pixels**. ``camera_setup.h`` does the
translation, so this lesson is about showing a live frame and living with its latency.

In this lesson, you will build:

* a live picture on the panel, refreshed as fast as the camera allows
* a frame counter on the Serial Monitor, so you can see the real speed
* a preview that keeps running even when a frame fails

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the 2.5 inch TFT panel that plugs into it

**Three steps to see it**

#. Install **Adafruit GFX Library** and **Adafruit ST7735 and ST7789 Library**.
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
The frame must be returned, or the camera runs out of buffers and the picture freezes:

.. code:: cpp

   camera_fb_t *frame = nullptr;
   if (!cameraGrab(&frame)) return;
   cameraShow(frame, draw);          // decodes and paints, at your coordinates
   esp_camera_fb_return(frame);      // never forget this one

.. note::

   **Going deeper — only if you are curious.** ``cameraShow`` takes a small function that
   decides *where* the picture goes, so the camera code never has to know about the panel.
   A frame is about 38 kB in memory, which is why nothing is kept between frames.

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
    *   - the two numbers in ``drawRGBBitmap`` that place the picture
        - it moves on the panel; the camera does not care
    *   - remove ``esp_camera_fb_return(frame);``
        - the picture freezes after a few frames: the buffers are all in use
    *   - cover the lens
        - the picture goes dark, and the frame size printed drops

**Then try a challenge.** Draw the frame at half size in a corner, and put the frame count
on the rest of the screen. It is the same ``drawRGBBitmap`` with different numbers.

4. Troubleshooting
------------------

**The panel stays black.**
 * *Cause:* the expansion board is switched off, or the camera failed before the panel was
   initialised.
 * *Solution:* switch the board on and watch the Serial Monitor: ``camera mode`` must appear
   before the screen clears.

**The picture is diagonal stripes or noise.**
 * *Cause:* the panel's colour order does not match, or the frame is being drawn while the camera
   is still writing it.
 * *Solution:* if the noise is steady stripes, report it with a photo — that is a panel setting and
   not something the sketch should change. If the noise moves, a frame is being released too early;
   draw it before ``esp_camera_fb_return``.

**The preview runs at one or two frames per second.**
 * *Cause:* a frame is not being returned, so the driver waits for a free buffer.
 * *Solution:* make sure ``esp_camera_fb_return`` is reached on every path.

5. Summary
----------

You can now show a live picture on the panel:

* ``cameraGrab``, ``cameraShow``, ``esp_camera_fb_return`` - three calls per frame
* the drawing position is yours; the camera knows nothing about the panel
* a frame that is not returned costs you the whole preview

Next the preview becomes a camera: a button takes the picture, and the picture becomes a file
on the card.
