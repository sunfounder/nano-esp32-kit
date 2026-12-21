.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _camera_preview_tft:

02 Camera Preview on TFT
========================

*You will see yourself on the little screen, moving, a fraction of a second behind - a
viewfinder built out of the camera and the panel you already have.*

**What is new here.** A camera frame and a panel picture are not the same data: the camera gives
YUV422 pixels or a JPEG, and the panel wants 16-bit colour. ``ext.display.drawFrame`` converts the
format and scales the picture, so this lesson is about keeping that live picture running and seeing
how far behind it falls.

Nothing is saved: the frame goes to the panel and back to the camera again. The card gets its first
file when the next lesson adds a shutter.

In this lesson, you will build:

* a live picture on the panel, refreshed as fast as the camera allows
* a frame counter on the Serial Monitor, so you can see the real speed
* a preview that keeps running when a frame fails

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

**Software Requirements**

Install **SunFounder Nano ESP32 Extension** from **Tools > Manage Libraries**. It brings
**Adafruit GFX Library**, **Adafruit ST7735 and ST7789 Library** and **esp_new_jpeg** with it, so
there is nothing else to fetch. The board package and the pin-numbering setting are on
:doc:`/get_start/first_run`; :doc:`/get_start/libraries` lists every library the course uses.

**Wiring**

No wiring: the camera module sits on the expansion board, connected by its own flat cable; the
panel plugs directly into the expansion board.

2. Code
-------

#. Open the sketch: **File > Open**, then
   ``05_camera/02_camera_preview_tft/02_camera_preview_tft.ino`` in the code you downloaded.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**.
#. Point the camera at something: the panel shows the live view.

**Expected result**

.. code-block:: text

   Camera Preview on TFT
   camera format 1, frame size 8
   1 fps, frame 614400 bytes, 640x480
   7 fps, frame 614400 bytes, 640x480
   8 fps, frame 614400 bytes, 640x480

The first two lines come from ``setup()`` and appear about three seconds after RESET, because
``setup()`` waits for the USB serial connection to come back. After that one fps line follows every
second. The first one says ``1 fps`` because it arrives straight after the first frame, when only
one frame has been counted; from then on the number is how many frames were drawn in the last
second. It measures the whole preview - capture, conversion and panel write included - and it
changes with the board at hand, so the numbers above are illustrative.

The frame size and the byte count do not vary. This camera runs at VGA, 640 x 480, in YUV422,
which is two bytes per pixel: 640 x 480 x 2 = 614400. The picture fills the panel and keeps moving
while the sketch runs. Nothing is written to the card, and no file is created.

.. literalinclude:: ../_code/05_camera/02_camera_preview_tft/02_camera_preview_tft.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, print the title,
                           panel in landscape 320 x 240, ext.camera.begin(),
                           print the camera format and frame size
                           (on failure: "camera init failed: N" and "no camera" on
                           the panel, then stop)
   loop      ->  ext.camera.capture(); no frame: wait 50 ms and try again
             ->  ext.display.drawFrame(frame, 0, 0) - convert and scale to the panel
             ->  remember the length and size, ext.camera.release(frame)
             ->  count the frames; once a second print fps, bytes and size

**One frame is borrowed and given back.** The loop has three calls per frame: one borrows a frame
from the camera, one paints it, and one returns it:

.. code-block:: cpp

   camera_fb_t *frame = ext.camera.capture();
   if (!frame) {
     delay(50);
     return;
   }
   ext.display.drawFrame(frame, 0, 0);   // convert or decode, scaled to the panel
   unsigned len = (unsigned)frame->len;
   int fw = frame->width, fh = frame->height;
   ext.camera.release(frame);

``capture()`` borrows one of the driver's frame buffers, ``drawFrame()`` reads its pixels and
paints the panel, and ``release()`` gives the buffer back. ``begin()`` asked for one buffer, so a
frame that never goes back is the only buffer gone: the next ``capture()`` returns nothing, the
null branch waits 50 ms and tries again, and the picture stands still. That branch is also why one
missed frame is not an error to the sketch; it simply tries again.

**The conversion and the scaling are the library's.** ``drawFrame`` accepts either a raw YUV422
frame or a JPEG, turns it into the panel's 16-bit colour and scales it to the panel's own width
and height. The picture is centred, and the two zeros in the call are its position on the panel's
top left corner. After the position come a rotation and a mirror bit, which the Experiment section
uses. The frame itself never changes: it is the same 640 x 480 YUV422 frame whatever the panel
shows.

**The frame counter measures the whole path.** The length and the size are copied out of the frame
before it is released, because after ``release()`` the buffer is no longer the sketch's. The counter
itself is a count and a timestamp:

.. code-block:: cpp

   static unsigned long frames = 0, last = 0;
   frames++;
   if (millis() - last > 1000) {
     Serial.printf("%lu fps, frame %u bytes, %dx%d\n", frames, len, fw, fh);
     frames = 0;
     last = millis();
   }

``static`` is what makes the count and the timestamp survive from one call of ``loop()`` to the
next. Once a second the sketch prints the count and starts it again from zero. The three numbers
after the count come from the frame itself, not from a constant in the sketch, which is why the
byte count agrees with the 640 x 480 arithmetic above.

**The panel is set up once.** One call at the start of ``setup()`` gives the panel its orientation
and clears it to black:

.. code-block:: cpp

   ext.display.begin(1);                 // landscape, 320 x 240

The library holds the orientation and the colour order of the panel the kit ships, so the sketch
draws after this call and never calls ``setRotation()``. The preview uses the panel's own width and
height, which is why the picture fills it without the sketch naming 320 or 240 anywhere.

3. Experiment
-------------

**Vary one thing at a time.** Upload after each change; the panel and the Serial Monitor are the
output:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - wave a hand in front of the lens
        - the picture follows with a visible delay, then stops when you stop; the fps line keeps
          printing
    *   - cover the lens
        - the picture goes dark; the byte count and the frame size stay the same, because a raw
          frame is not compressed
    *   - ``drawFrame(frame, 0, 0)`` → ``drawFrame(frame, 0, 40)``
        - the picture moves 40 px down and its bottom is cut off; a 40 px black strip stays at the
          top of the panel
    *   - ``drawFrame(frame, 0, 0)`` → ``drawFrame(frame, 0, 0, 90, 0)``
        - the picture turns 90 degrees counter-clockwise and is centred with black bars at the
          sides; capture and the fps line are unchanged
    *   - delete ``ext.camera.release(frame);``
        - the picture freezes after one frame and no more fps lines appear: the only buffer is
          still held, so every later ``capture()`` returns nothing
    *   - change ``ext.camera.begin()`` to ``ext.camera.begin(PIXFORMAT_JPEG, FRAMESIZE_QVGA)``
        - a camera that encodes JPEG accepts the smaller format: the line starts showing 320x240
          and a byte count of a few tens of kilobytes; a camera that does not falls back to the
          same YUV422 VGA frame as before, so the numbers do not move

**Try it yourself.** No upload needed. Put the board in front of something that moves, then in
front of something still: the picture keeps updating in both cases, and only the moving scene
shows the delay. Then check the arithmetic: 640 x 480 pixels at two bytes each is 614400, the byte
count the sketch prints. A raw frame is the same size whatever it shows.

**Further exercise.** Mirror the picture with ``drawFrame(frame, 0, 0, 0, SNE_FLIP_H)`` and wave
your right hand: it appears on the left side of the panel. Then replace the ``0`` before the flip
with ``90`` and check that the picture turns counter-clockwise and the mirror still applies.

4. Troubleshooting
------------------

**``camera init failed: 261`` appears and the panel says ``no camera``.**

* **Cause:** no camera answered - the expansion board is switched off, or the camera's ribbon is
  not seated.
* **Solution:** switch the board on and press RESET. If the line stays, switch off, reseat the
  camera ribbon with the gold contacts facing down, then switch on and press RESET. ``261`` is
  ``ESP_ERR_NOT_FOUND``, the camera's own "no SCCB ACK".

**The picture is diagonal stripes, or the colours are wrong.**

* **Cause:** the panel's colour order or bus setting does not suit the panel in your hands.
* **Solution:** report it with a photo - that is a panel setting and not something the sketch
  should change.

**The picture freezes after a few frames.**

* **Cause:** ``ext.camera.release(frame);`` was removed or is not reached. With one buffer, the
  next ``capture()`` finds none.
* **Solution:** keep the call on every path after ``drawFrame``; the null branch of the sketch is
  the only one that has no frame to release.

**Nothing appears on the Serial Monitor.**

* **Cause:** the monitor is at the wrong speed, or another port of the board is selected.
* **Solution:** set 115200 baud, and pick the board's port again in **Tools > Port**.

5. Summary
----------

You can now show a live picture on the panel:

* ``capture``, ``drawFrame``, ``release`` - three calls per frame, in that order
* a frame is borrowed from the driver and must go back; the sketch asks for one buffer
* ``drawFrame`` converts and scales for the panel, and its position, rotation and mirror are yours
* the fps line measures the whole path, so it is the speed you actually see

Next the preview gets a shutter: BOOT takes a frame, the library encodes it as JPEG, and the file
lands on the card.
