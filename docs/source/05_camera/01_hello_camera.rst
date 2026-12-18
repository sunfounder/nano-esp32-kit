.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
01 Hello Camera
===============

*You will switch the camera on, read what it reports about itself, and print one frame's size and
format - the smallest programme that proves the camera works.*

**What is new here.** A camera is not a sensor with a pin. It has its own bus, its own memory
and its own pixel formats, and it answers questions. This lesson asks those questions and
prints the answers, so everything later has a known starting point.

In this lesson, you will build:

* start the camera and print what it says about itself
* take one frame and read its size, format and byte count
* read the results in the Serial Monitor before you see anything on a screen

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the USB cable

**Three steps to see it**

#. Install **SunFounder Nano ESP32 Extension** from the Library Manager - it brings in
   **Adafruit GFX Library**, **Adafruit ST7735 and ST7789 Library** and **esp_new_jpeg**.
#. Board: **Arduino Nano ESP32**, and **Tools → Pin Numbering → By Arduino pin**.
#. Switch the expansion board **off**, upload, switch it **on**, then press **RESET**.

Then open the Serial Monitor at **115200**. You should see the camera's format and one
``a frame:`` line: its width, height, byte count and format number.

2. Code
-------

Open the sketch of this lesson, ``05_camera/01_hello_camera/01_hello_camera.ino``,
and upload it.

**One thing to notice.** The hardware support lives in one library, **SunFounder Nano ESP32
Extension**. The sketch only calls three things, and this is the entire interface a lesson uses:

.. code:: cpp

   if (!ext.camera.begin()) {
     Serial.printf("camera init failed: %d\n", ext.camera.lastError());
   }
   camera_fb_t *frame = ext.camera.capture();
   ext.camera.release(frame);

.. note::

   **Going deeper — only if you are curious.** ``ext.camera.begin()`` accepts the format you ask
   for and falls back to YUV422 at VGA when the sensor refuses it - ``ext.camera.format()``,
   ``ext.camera.frameSize()`` and ``ext.camera.fellBack()`` say what it settled on. A frame you
   take with ``capture()`` must be given back with ``release()``, or the next one fails - every
   lesson after this does that for you.

.. literalinclude:: ../_code/05_camera/01_hello_camera/01_hello_camera.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - hold the board in front of a bright window and press RESET
        - the reported frame size is the same; a camera reports pixels, not brightness
    *   - cover the lens and press RESET
        - the byte count is the same: the frame is raw pixels, not a compressed file
    *   - unplug the camera ribbon and press RESET
        - ``camera init failed: 261`` appears and the sketch stops
    *   - call ``ext.camera.begin(PIXFORMAT_JPEG, FRAMESIZE_QVGA)`` instead of ``ext.camera.begin()``
        - a camera with a JPEG engine answers in JPEG and the report changes; a camera without one
          is refused and the library falls back to YUV422 at VGA

**Then try a challenge.** Print ``ext.camera.fellBack()`` after ``begin()`` and try both settings:
``true`` means the format you asked for was refused and the library picked one for you.

4. Troubleshooting
------------------

**camera init failed.**
 * *Cause:* the expansion board is switched off, or the camera ribbon is not seated.
 * *Solution:* switch the board on and press RESET; the camera needs its power rail.

**Nothing at all on the Serial Monitor.**
 * *Cause:* the monitor is at the wrong speed, or another port of the board is selected.
 * *Solution:* set 115200, and pick the board's port again in **Tools → Port**.

5. Summary
----------

You can now prove the camera works before writing a single line about pictures:

* ``ext.camera.begin``, ``ext.camera.capture``, ``ext.camera.release`` - that is the whole camera
  interface
* the camera reports its own format, so one sketch fits whatever is plugged in
* a frame must be given back, and every later lesson does it for you

Next the camera's frames go to the panel: you see yourself on the small screen, moving.
