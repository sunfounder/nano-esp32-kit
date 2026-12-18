.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
06 Wi-Fi Camera
===============

*You will open a page in your browser and see what the camera sees, live, without any cable
and without an app.*

**What is new here.** The camera has been local until now: a screen, a card, this board. This
lesson puts it on the network, so the picture appears on your laptop's browser instead of the
panel.

In this lesson, you will build:

* connect to Wi-Fi and print the address the board got
* serve one page whose picture is a live stream of JPEG frames
* keep the stream running while the browser keeps the connection open

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* a **2.4 GHz** Wi-Fi network, and your laptop on the same network

**Four steps to see it**

#. Install **SunFounder Nano ESP32 Extension** from the Library Manager - it brings in
   **Adafruit GFX Library**, **Adafruit ST7735 and ST7789 Library** and **esp_new_jpeg**.
#. Edit ``WIFI_SSID`` and ``WIFI_PASS`` at the top of the sketch.
#. Board: **Arduino Nano ESP32**, and **Tools → Pin Numbering → By Arduino pin**.
#. Switch the expansion board **off**, upload, switch it **on**, then press **RESET**.

Read the address from the Serial Monitor - something like ``192.168.1.42`` - and open
``http://192.168.1.42`` in a browser.

2. Code
-------

Open the sketch of this lesson, ``05_camera/06_wifi_camera/06_wifi_camera.ino``,
and upload it.

**One thing to notice.** A live stream is not one request for one picture. The browser keeps the
request open and the board writes one JPEG after another, each behind a boundary line:

.. code:: cpp

   while (client.connected()) {
     size_t len = 0;
     uint8_t *jpg = ext.camera.captureJpeg(&len, 60);
     if (!jpg) { delay(20); continue; }
     client.printf("--frame\r\nContent-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n",
                   (unsigned)len);
     client.write(jpg, len);
     free(jpg);
   }

.. note::

   **Going deeper — only if you are curious.** ``ext.camera.captureJpeg`` takes a frame and
   encodes it as JPEG for either camera module - the raw YUV422 frame of the GC2145 is not a
   JPEG on its own. Every buffer it returns is malloc'd and must be freed, or memory runs out;
   the stream keeps the connection open, so ``server.send`` (which ends the reply) is not
   enough.

.. literalinclude:: ../_code/05_camera/06_wifi_camera/06_wifi_camera.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - open the page on your phone as well
        - both devices see their own live stream; each open connection takes frames of its own
    *   - watch the Serial Monitor while the page is open
        - nothing is printed per frame; ``viewer left`` appears only when a tab closes
    *   - put a wrong password in the sketch
        - ``no Wi-Fi - check the name, the password, the 2.4 GHz band`` appears and the page never
          loads
    *   - move a hand in front of the lens
        - the browser shows it at once; the delay is one frame, not a second

**Then try a challenge.** Add a second page that saves a photo to the card when you load it.
One extra route, and the browser becomes your shutter.

4. Troubleshooting
------------------

**no Wi-Fi - check the name, the password, the 2.4 GHz band.**
 * *Cause:* wrong credentials, or a 5 GHz network.
 * *Solution:* the Nano ESP32 only sees 2.4 GHz; check the password character by character.

**The page loads but the picture never appears.**
 * *Cause:* the camera did not start - the Serial Monitor says ``camera init failed`` - or the
   stream route is not reached.
 * *Solution:* open ``http://<address>/stream`` directly and check the Serial Monitor for
   ``camera init failed``.

**The stream is slow or stutters.**
 * *Cause:* every frame is re-encoded and sent as fast as the camera delivers it.
 * *Solution:* lower the JPEG quality number in ``captureJpeg``, or ask the camera for a smaller
   frame size in ``ext.camera.begin``.

5. Summary
----------

You can now put the camera on your own network:

* connect, print the address, and open it in any browser
* a live stream is one JPEG after another behind a boundary line, on a connection kept open
* every ``captureJpeg`` buffer is freed after it is written; the board does not need to know
  who is watching

Next the camera stops waiting to be asked: a sensor decides when something happened, and the
board photographs it.
