.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _wifi_camera:

06 Wi-Fi Camera
===============

*You will open a page in your browser and see what the camera sees, live, without any cable
and without an app.*

**What is new here.** The camera has been local until now: a screen, a card, this board. This
lesson puts its pictures on the network, so the browser on your laptop or phone shows the live view
instead of the panel. A live stream is not a video file: it is one JPEG after another, separated by
a boundary line, sent over a connection the board keeps open.

**The panel and the card are not used.** The sketch never starts either one: the picture leaves
over the network, and the Serial Monitor is the only other output. The panel may keep the last
picture it showed.

In this lesson, you will build:

* connect to Wi-Fi and print the address the board got
* serve one page whose picture is a live stream of JPEG frames
* keep each JPEG buffer freed and the connection open while a viewer watches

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
there is nothing else to fetch. The Wi-Fi library and the ``WebServer`` class are part of the board
package. The board package and the pin-numbering setting are on :doc:`/get_start/first_run`;
:doc:`/get_start/libraries` lists every library the course uses.

**Wiring**

No wiring: the camera module sits on the expansion board, and the Wi-Fi radio is inside the Nano
ESP32. What you need instead is the name and password of a **2.4 GHz** network, and a phone or
computer on that same network. The ESP32 cannot see or join a 5 GHz-only network.

2. Code
-------

#. Open the sketch: **File > Open**, then
   ``05_camera/06_wifi_camera/06_wifi_camera.ino`` in the code you downloaded.
#. Edit the two settings at the top - the table below says what goes in each.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**.
#. Read the address printed after ``connected, open`` and type it into a browser on a phone or
   computer on the same network.

**Two values to edit before you upload**

.. list-table::
    :widths: 26 22 52
    :header-rows: 1

    *   - Constant
        - Ships as
        - What to put there
    *   - ``WIFI_SSID``
        - ``your-network``
        - the name of your **2.4 GHz** network
    *   - ``WIFI_PASS``
        - ``your-password``
        - that network's password

Put the placeholders back in any version you share or commit: a real password in a repository is a
password you have given away.

**Expected result**

.. code-block:: text

   Wi-Fi Camera
   connecting to Wi-Fi..........
   connected, open http://192.168.1.42 in a browser
   server started
   viewer left

The first line appears about three seconds after RESET. The dots are one per 300 ms while the board
joins the network; the address and the number of dots belong to your network, so the ones above are
illustrative. Open the address, without a port number, in a browser on a device that is on the same
network: the page shows ``Live from the Nano ESP32`` and the picture updates continuously. The last
line, ``viewer left``, appears in the monitor when the tab is closed. The board keeps serving: a new
tab starts a new stream.

The sketch does not draw on the panel and writes no file to the card. It asks the camera for QVGA,
320 x 240, and the frames are sent as JPEG, so the browser receives far less than the raw 153600
bytes of one frame at that size.

.. literalinclude:: ../_code/05_camera/06_wifi_camera/06_wifi_camera.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, print the title,
                           camera begin: YUV422, QVGA, two frame buffers
                           (on failure: "camera init failed: N" and
                           "no camera - nothing to stream")
                           station mode, WiFi.begin(), wait up to 20 s, a dot per 300 ms
                           -> joined: print the address, register / and /stream, start the server
                           -> not joined: print the failure line and return
   loop      ->  server.handleClient() every pass, delay 2 ms
             ->  while a stream is open, one loop pass stays inside handleStream

**A live stream is one reply that never ends.** The browser asks for ``/stream`` once and keeps
reading. ``handleStream()`` writes the response line once, then writes a JPEG part after JPEG part
until the client disconnects. It writes to the client object itself because ``server.send()``
would end the reply after its single call:

.. code-block:: cpp

   WiFiClient client = server.client();
   client.print("HTTP/1.1 200 OK\r\n");
   client.print("Content-Type: multipart/x-mixed-replace; boundary=frame\r\n");
   client.print("Cache-Control: no-cache\r\n\r\n");

The content type is the whole trick: ``multipart/x-mixed-replace`` tells the browser that this one
reply will deliver a series of parts, and that each part replaces the previous image.
``boundary=frame`` names the separator string, and ``no-cache`` says the frames are not a document
to keep. The page's ``<img>`` element points at ``/stream``, so loading the page opens this second
request.

**Each frame is a part with its own header.** In the loop that keeps the connection open, the
sketch writes the separator, the part's headers and its length, then the JPEG bytes, then the blank
line that ends the part:

.. code-block:: cpp

   client.printf("--frame\r\nContent-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n",
                 (unsigned)len);
   client.write(jpg, len);
   client.print("\r\n");

``--frame`` is ``--`` plus the boundary name from the response header. ``Content-Length`` tells the
browser where this JPEG stops; the part itself is an ordinary JPEG that any decoder could read. The
browser shows one part until the next one arrives, which is why the picture moves without a video
file and without a codec.

**The camera asks for a small frame and two buffers.** The stream starts the camera with explicit
settings rather than the defaults the preview used:

.. code-block:: cpp

   if (!ext.camera.begin(PIXFORMAT_YUV422, FRAMESIZE_QVGA, 2)) {
     Serial.printf("camera init failed: %d\n", ext.camera.lastError());
     Serial.println("no camera - nothing to stream");
   }

``FRAMESIZE_QVGA`` is 320 x 240, the same size as the panel. The last argument is the number of
frame buffers: two let the camera fill one while the previous frame is being encoded and sent. The
preview lesson asked for one because it only had to draw on the panel. The library still falls back
to VGA if the camera refuses this setting, so the request is what the sketch asks for, not a
promise about what the sensor runs.

**Each JPEG is allocated, sent and freed.** ``captureJpeg`` returns a fresh block of bytes on the
heap, not a borrowed camera frame:

.. code-block:: cpp

   size_t len = 0;
   uint8_t *jpg = ext.camera.captureJpeg(&len, 60);
   if (!jpg) {
     delay(20);
     continue;
   }

The frame is written in the part format above and then freed by the line with the comment in the
sketch, ``free(jpg);``. ``60`` is the JPEG quality, lower than the 85 a saved still uses,
because the frames are sent over Wi-Fi continuously. ``len`` is the length of the encoded picture,
not of the raw frame. The ``free(jpg)`` on every path is what keeps the stream running: a block that
is never freed fills the heap, and after a few frames ``captureJpeg`` has no memory to return. If no
frame can be taken, the loop waits 20 ms and tries again, so the connection stays open.

**Two paths, and one viewer at a time.** The server knows two addresses; everything else the sketch
does on the network starts from them:

.. code-block:: cpp

   server.on("/", handleRoot);
   server.on("/stream", handleStream);
   server.begin();

``/`` sends the page and ends its reply. ``/stream`` is the long reply above. ``server.handleClient()``
in ``loop()`` answers one request at a time: the page request returns at once, and the stream request
stays inside ``handleStream()`` until its viewer disconnects. While that loop is held, the server
cannot answer anyone else, so the board serves one viewer at a time. Closing the tab ends the loop,
the monitor prints ``viewer left``, and the next request is answered.

**A network that does not join serves nothing.** The board waits up to 20 seconds for an address
and prints a dot every 300 ms. After that the failure line is the end of it:

.. code-block:: cpp

   WiFi.begin(WIFI_SSID, WIFI_PASS);
   Serial.print("connecting to Wi-Fi");
   unsigned long start = millis();
   while (WiFi.status() != WL_CONNECTED && millis() - start < 20000) {
     delay(300);
     Serial.print('.');
   }
   if (WiFi.status() != WL_CONNECTED) {
     Serial.println("no Wi-Fi - check the name, the password, the 2.4 GHz band");
     return;
   }

A wrong name, a wrong password or a 5 GHz-only network all end in those twenty seconds and the same
line. Nothing is registered with the server in that case, so the loop has no page to answer and the
browser waits for a connection that never comes.

3. Experiment
-------------

**Vary one thing at a time.** Upload after each change; the Serial Monitor and the browser are the
output:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - open the page on your phone as well
        - the second device waits until the first tab is closed: the stream handler keeps the loop,
          so the board serves one viewer at a time
    *   - close the tab while watching the monitor
        - ``viewer left`` appears, and the address can be opened again
    *   - one letter of ``WIFI_PASS``
        - twenty seconds of dots, then ``no Wi-Fi - check the name, the password, the 2.4 GHz band``;
          the page never loads
    *   - move a hand in front of the lens
        - the browser shows it after about one frame: the delay is the capture and the encode of a
          frame, not a round trip to a server somewhere else
    *   - ``captureJpeg(&len, 60)`` → ``captureJpeg(&len, 10)``
        - each frame is smaller and blockier, and the stream keeps up more easily
    *   - ``FRAMESIZE_QVGA`` → ``FRAMESIZE_QQVGA`` in ``ext.camera.begin``
        - a smaller 160 x 120 picture; the page stretches it to the same width, so it is softer,
          and frames can arrive faster

**Try it yourself.** No upload needed. Check the arithmetic: a QVGA frame is 320 x 240 pixels at two
bytes each, 153600 bytes, while the parts the browser receives are JPEGs of a few kilobytes or tens
of kilobytes. Then read the page's source in the browser: it is a few lines of HTML with one
``<img src="/stream">``, no video tag and no script. The picture is coming from the second request,
not from the page.

**Further exercise.** Add a ``/photo`` route that saves one still to the card and answers a line
saying it did. It needs ``ext.sd.begin()`` in ``setup()``, the same ``captureJpeg(&len, 85)`` and
``free`` as the camera lessons, and one extra ``server.on`` line. The browser then becomes your
shutter as well as your viewer.

4. Troubleshooting
------------------

**``no Wi-Fi - check the name, the password, the 2.4 GHz band`` appears.**

* **Cause:** the two macros still hold the placeholders, the password has a typo, or the network is
  5 GHz only. The dots run for twenty seconds before this line.
* **Solution:** edit ``WIFI_SSID`` and ``WIFI_PASS``, and use a 2.4 GHz network. The scanner lesson
  in the IoT chapter is the quickest way to see whether the board hears the network at all.

**``camera init failed: 261`` appears.**

* **Cause:** no camera answered - the expansion board is switched off, or the camera ribbon is not
  seated. The next line, ``no camera - nothing to stream``, is the same failure in words. The sketch
  still joins the network and starts the server, so the page loads.
* **Solution:** switch the board on and press RESET. If the line stays, switch off, reseat the
  ribbon with the gold contacts facing down, then switch on and press RESET. ``261`` is
  ``ESP_ERR_NOT_FOUND``, the camera's own "no SCCB ACK".

**The page loads but the picture never appears.**

* **Cause:** the camera did not start: the monitor shows ``camera init failed`` before
  ``connecting to Wi-Fi``. The stream is then an open reply with no frames in it.
* **Solution:** fix the camera failure above and press RESET. Reloading the page is not enough if
  the camera has never delivered a frame.

**A second phone cannot load the page while the first one is watching.**

* **Cause:** ``handleStream()`` keeps ``server.handleClient()`` busy for as long as the stream is
  open, so the server cannot answer the second request until the first viewer leaves.
* **Solution:** close the first tab, wait for ``viewer left`` in the monitor, then open the page on
  the second device. The board serves one viewer at a time; this is a limit of the sketch, not of
  the board.

**The stream is slow or stutters.**

* **Cause:** each frame is captured, converted and JPEG-encoded on the board before it is sent; a
  larger frame or a higher quality means more work per frame, and a weak Wi-Fi signal adds to it.
* **Solution:** keep the frame at QVGA, lower the quality number in ``captureJpeg``, or ask for
  ``FRAMESIZE_QQVGA`` in ``ext.camera.begin``. If the cause is the signal, move the board closer to
  the router.

**The address does not open.**

* **Cause:** the phone or laptop is on another network, the router isolates wireless clients, or the
  address was typed with a port that the sketch does not use - the server is on the default port
  80.
* **Solution:** put both devices on the same network, turn off client isolation if the router has
  that switch, and type the exact address printed after ``connected, open``.

5. Summary
----------

You can now put the camera on your own network:

* the network name and password live in two ``#define`` lines, and the placeholders stay in any
  shared copy
* a live stream is one response kept open: a JPEG part per frame, behind a boundary line and its
  own headers - not a video file
* the sketch writes the socket itself and frees every JPEG buffer before the next frame
* ``handleClient()`` answers one request at a time, and the stream handler holds it until the
  viewer leaves, so one viewer watches at a time

Next the camera stops waiting to be asked: a PIR sensor decides when a photo is worth taking.
