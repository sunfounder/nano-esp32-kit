.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _hello_camera:

01 Hello Camera
===============

*You will switch the camera on, read what it reports about itself, and print one frame's size and
format - the smallest programme that proves the camera works.*

**What is new here.** A camera is not a sensor with a pin. It has its own bus, its own memory
and its own pixel formats. Before a sketch can use a picture it has to know two things: that
the camera starts, and which format and frame size it runs in. This lesson asks the camera
for exactly that, and for the numbers one frame carries.

**You do not see the picture in this lesson.** A frame taken here lives in the camera's buffer
in memory. The sketch reads its fields and gives the buffer back at once, so nothing is drawn
on the panel and nothing is written to the card. This lesson only checks that the camera
starts and what format and frame size it runs in - the picture itself appears on the screen
in the next lesson.

In this lesson, you will build:

* start the camera and print its format and frame size
* take one frame and read its size, format and byte count
* read the results in the Serial Monitor before you see anything on a screen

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

**Software Requirements**

Install **SunFounder Nano ESP32 Extension** from **Tools > Manage Libraries**. It brings
**Adafruit GFX Library**, **Adafruit ST7735 and ST7789 Library** and **esp_new_jpeg** with it, so
there is nothing else to fetch. The board package and the pin-numbering setting are on
:doc:`/get_start/first_run`; :doc:`/get_start/libraries` lists every library the course uses.

**Wiring**

No wiring: the camera module sits on the expansion board, connected by its own flat cable.

.. figure:: img/camera_mounted.jpg
    :width: 100%
    :align: center

    The camera on the expansion board. The lens sits on its small module (1); the ribbon (2)
    runs from it down into the CAMERA socket (3). Nothing else is wired for the camera
    lessons.

2. Code
-------

#. Open the sketch: **File > Open**, then ``05_camera/01_hello_camera/01_hello_camera.ino`` in the
   code you downloaded.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**.

**Expected result**

.. code-block:: text

   Hello Camera
   camera format 1, frame size 8
   a frame: 640 x 480, 614400 bytes, format 1
   a frame: 640 x 480, 614400 bytes, format 1

The first line appears about three seconds after RESET, because ``setup()`` waits for the USB
serial connection to come back. ``format 1`` is YUV422 and ``frame size 8`` is VGA (640 x 480):
the mode the library asks for and the camera accepts. ``614400`` is 640 x 480 x 2 bytes, a raw
pixel frame with no compression. One ``a frame:`` line follows every two seconds.

Nothing is drawn on the panel and no file appears on the card: the frame never leaves the
buffer. Its size and format, printed here, are the only trace of the picture until the next
lesson puts a frame on the screen.

.. literalinclude:: ../_code/05_camera/01_hello_camera/01_hello_camera.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, print the title,
                           ext.camera.begin(), print format and frame size
                           (on failure: print "camera init failed: N" and the reason line, stop)
   loop      ->  every 2 s: ext.camera.capture(), print width x height, bytes and format,
                           ext.camera.release() - one frame, then give it back

**The camera must be initialized as a device, not controlled by a single pin.**
``ext.camera.begin()`` starts the sensor: it returns true when the sensor came up and false when it
did not. A false means nothing later in the sketch can work, which is why the error goes to the
screen and the sketch stops:

.. code:: cpp

   if (!ext.camera.begin()) {
     Serial.printf("camera init failed: %d\n", ext.camera.lastError());
     Serial.println("stopping here - nothing to do without a camera");
     return;
   }

**A frame reports itself.** A frame is a borrowed buffer, not a file. It carries a width, a height,
a length in bytes and a format number, and the sketch reads those fields before giving it back:

.. code:: cpp

   camera_fb_t *frame = ext.camera.capture();
   if (frame) {
     Serial.printf("a frame: %u x %u, %u bytes, format %d\n",
                   frame->width, frame->height, (unsigned)frame->len, frame->format);
     ext.camera.release(frame);
   }

**The library reports what it settled on.** ``ext.camera.begin()`` accepts the format you ask for
and falls back to YUV422 at VGA when the sensor refuses it. ``ext.camera.format()``,
``ext.camera.frameSize()`` and ``ext.camera.fellBack()`` say what is really running:

.. code:: cpp

   Serial.printf("camera format %d, frame size %d\n",
                 (int)ext.camera.format(), (int)ext.camera.frameSize());

**A buffer goes back when it is done.** Every ``capture()`` borrows one buffer from the driver.
Until ``release()`` is called the driver has one fewer buffer, so a loop that forgets it stops
after a few frames. The guard below does nothing until ``setup()`` has started the camera:

.. code:: cpp

   if (!ext.camera.ready()) {
     delay(1000);
     return;
   }

3. Experiment
-------------

**Vary one thing at a time.** Upload after each change; the Serial Monitor is the output:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - hold the board in front of a bright window and press RESET
        - the reported frame size is the same; a camera reports pixels, not brightness
    *   - cover the lens and press RESET
        - the byte count is the same: the frame is raw pixels, not a compressed file
    *   - unplug the camera ribbon and press RESET
        - ``camera init failed: 261`` appears and the sketch stops
    *   - call ``ext.camera.begin(PIXFORMAT_JPEG, FRAMESIZE_QVGA)`` instead of ``ext.camera.begin()``
        - a camera with a JPEG engine accepts JPEG and the report changes; a camera without one
          is refused and the library falls back to YUV422 at VGA

**Try it yourself.** No upload needed. Do the arithmetic on the printed line: ``640 x 480`` pixels
at two bytes each is ``614400`` bytes. Nothing was compressed - a JPEG of the same view would be
a few tens of kilobytes.

**Further exercise.** Print ``ext.camera.fellBack()`` after ``begin()`` and try both settings:
``true`` means the format you asked for was refused and the library picked one for you.

4. Troubleshooting
------------------

**``camera init failed: 261`` appears.**

* **Cause:** no camera answered - the expansion board is switched off, or the ribbon is not seated.
* **Solution:** switch the board on and press RESET; the camera needs its power rail. ``261`` is
  ``ESP_ERR_NOT_FOUND``, the camera's own "no SCCB ACK".

**Nothing at all on the Serial Monitor.**

* **Cause:** the monitor is at the wrong speed, or another port of the board is selected.
* **Solution:** set 115200, and pick the board's port again in **Tools → Port**.

5. Summary
----------

You can now prove the camera works before writing a single line about pictures:

* a frame is borrowed with ``ext.camera.capture()`` and given back with ``ext.camera.release()``
* the camera reports its own format and frame size, and the library says whether it fell back
* a raw frame is a width, a height, a byte count and a format - and the four numbers agree
* nothing is shown or saved yet: the frame only lives in the camera's buffer

Next the camera's frames go to the panel: you see yourself on the small screen, moving.
