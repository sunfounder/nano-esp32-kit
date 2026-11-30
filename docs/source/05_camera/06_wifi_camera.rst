.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
08 Wi-Fi Camera
===============

*You will open a page in your browser and see what the camera sees, live, without any cable
and without an app.*

**What is new here.** The camera has been local until now: a screen, a card, this board. This
lesson puts it on the network, so the picture appears on your laptop's browser instead of the
panel.

In this lesson, you will build:

* connect to Wi-Fi and print the address the board got
* serve one page that always shows the newest frame
* keep the camera running whether or not anyone is watching

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* a **2.4 GHz** Wi-Fi network, and your laptop on the same network

**Three steps to see it**

#. Edit ``WIFI_SSID`` and ``WIFI_PASS`` at the top of the sketch.
#. Board: **Arduino Nano ESP32**, and **Tools → Pin Numbering → By Arduino pin**.
#. Switch the expansion board **off**, upload, switch it **on**, then press **RESET**.

Read the address from the Serial Monitor - something like ``192.168.1.42`` - and open
``http://192.168.1.42`` in a browser.

2. Code
-------

Open the sketch of this lesson, ``nanoesp32code/05_camera/06_wifi_camera/06_wifi_camera.ino``,
and upload it.

**One thing to notice.** A page is served, then the picture is requested separately. The page is
small; the image is the frame, copied into the reply:

.. code:: cpp

   if (request.indexOf("/photo.jpg") >= 0) {
     cameraGrab(&frame);                   // take a frame when it is asked for
     server.send_P(200, "image/jpeg", (const char *)frame->buf, frame->len);
     esp_camera_fb_return(frame);
   }

.. note::

   **Going deeper — only if you are curious.** The page refreshes its image once a second, so
   the browser does the polling and the board only answers. The frame is sent with
   ``send_P`` because a frame is megabytes of raw data and copying it would need a buffer you
   do not have.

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
        - both devices see the same picture; the board serves whoever asks
    *   - watch the Serial Monitor while the page is open
        - a request line for each refresh: that is your polling rate
    *   - put a wrong password in the sketch
        - the Serial Monitor says so and the page never loads
    *   - move a hand in front of the lens
        - the browser shows it a second later: the refresh interval is the latency

**Then try a challenge.** Add a second page that saves a photo to the card when you load it.
One extra route, and the browser becomes your shutter.

4. Troubleshooting
------------------

**The Serial Monitor shows no address.**
 * *Cause:* wrong credentials, or a 5 GHz network.
 * *Solution:* the Nano ESP32 only sees 2.4 GHz; check the password character by character.

**The page loads but the picture never appears.**
 * *Cause:* the image route is not being reached, so the frame is never taken.
 * *Solution:* watch the Serial Monitor - each refresh must print a request line.

**The page is very slow.**
 * *Cause:* a new frame per refresh is a lot of data over a small radio.
 * *Solution:* lower the frame size, or refresh more slowly.

5. Summary
----------

You can now put the camera on your own network:

* connect, print the address, and open it in any browser
* serve the page and the picture separately, and let the browser poll
* the board answers requests; it does not need to know who is watching

Next the camera stops waiting to be asked: a sensor decides when something happened, and the
board photographs it.
