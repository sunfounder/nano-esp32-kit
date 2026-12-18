.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
01 Hello Camera
===============

*You will switch the camera on, read what it reports about itself, and save one picture to the
card - the smallest programme that proves the camera and the card both work.*

**What is new here.** A camera is not a sensor with a pin. It has its own bus, its own memory
and its own pixel formats, and it answers questions. This lesson asks those questions and
prints the answers, so everything later has a known starting point.

In this lesson, you will build:

* start the camera and print what it says about itself
* mount the card, write one photo, and give it a numbered name
* read both results in the Serial Monitor before you see anything on a screen

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* a micro SD card, FAT32, inserted in the board
* the USB cable

**Three steps to see it**

#. Install **SunFounder Nano ESP32 Extension** from the Library Manager - it brings in
   **Adafruit GFX Library**, **Adafruit ST7735 and ST7789 Library** and **esp_new_jpeg**.
#. Board: **Arduino Nano ESP32**, and **Tools → Pin Numbering → By Arduino pin**.
#. Switch the expansion board **off**, upload, switch it **on**, then press **RESET**.

Then open the Serial Monitor at **115200**. You should see the camera's format, one ``a frame:``
line, and the file name with its size.

2. Code
-------

Open the sketch of this lesson, ``05_camera/01_hello_camera/01_hello_camera.ino``,
and upload it.

**One thing to notice.** The hardware support lives in one library, **SunFounder Nano ESP32
Extension**. The sketch only calls four things, and this is the entire interface a lesson uses:

.. code:: cpp

   if (!ext.sd.begin()) {
     Serial.println("no card - the photo will not be saved");
   }
   if (!ext.camera.begin()) {
     Serial.printf("camera init failed: %d\n", ext.camera.lastError());
   }
   camera_fb_t *frame = ext.camera.capture();
   ext.camera.release(frame);

The still is encoded and written by a small helper of its own. The name is built before the save,
so the number can grow without the name getting longer:

.. code:: cpp

   char path[40];
   snprintf(path, sizeof(path), "/sdcard/IMG_%04u.JPG", photoNumber);
   if (saveJpeg(path)) photoNumber++;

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
    *   - take the card out and press RESET
        - ``no card - the photo will not be saved`` appears, and the camera still starts: the two
          are independent
    *   - cover the lens and press RESET
        - the file is smaller, because a dark picture compresses better
    *   - change ``/IMG_0001.JPG`` to ``/hello.jpg``
        - the file on the card has your name; the card does not care about extensions

**Then try a challenge.** Print the file size in kilobytes as well as in bytes, and print how
long the save took with ``millis``. Two numbers that tell you whether the card is healthy.

4. Troubleshooting
------------------

**camera init failed.**
 * *Cause:* the expansion board is switched off, or the camera ribbon is not seated.
 * *Solution:* switch the board on and press RESET; the camera needs its power rail.

**no card - the photo will not be saved.**
 * *Cause:* the card is missing, not FAT32, or the board is switched off.
 * *Solution:* format as FAT32 and reinsert; the mount retries before giving up.

**Nothing at all on the Serial Monitor.**
 * *Cause:* the monitor is at the wrong speed, or another port of the board is selected.
 * *Solution:* set 115200, and pick the board's port again in **Tools → Port**.

5. Summary
----------

You can now prove the camera works before writing a single line about pictures:

* ``ext.sd.begin``, ``ext.camera.begin``, ``ext.camera.capture``, ``ext.camera.release`` - that is
  the whole camera interface
* the camera reports its own format, so one sketch fits whatever is plugged in
* a frame must be given back, and every later lesson does it for you

Next you take a photo on purpose, with a filename you choose, and look at the file that
appears on the card.
