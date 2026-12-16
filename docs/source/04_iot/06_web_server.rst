.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _web_server:

06 Build a Web Server
=====================

*You will put a small web page on the board, open it from a phone on the same network, and switch
an LED by tapping a link on that page.*

**What is new here.** So far the board has always been the one that asks: a time server, a weather
service, a message broker. Here it is the one that answers. It waits for a browser to connect,
and it can answer only a few addresses - ``/`` for the page, ``/led/on`` to switch the LED
on, and so on. Each of those addresses is answered by one function written in the sketch.
Anything else gets ``not found``.

In this lesson, you will build:

* a page served by the board, reachable at the address printed on the Serial Monitor
* routes for the page, the LED, a plain status line and an unknown address, each answered by its
  own function
* the right status code for each case: 200 for a page, 303 after a tap, 404 for an address that
  does not exist

1. Setup
--------

**What You Need**

.. list-table::
    :widths: 30 20
    :header-rows: 1

    *   - COMPONENT
        - PURCHASE LINK

    *   - Arduino Nano ESP32
        - \-
    *   - Nano ESP32 Expansion Board
        - \-
    *   - :ref:`cpn_breadboard`
        - \-
    *   - :ref:`cpn_wires`
        - \-
    *   - :ref:`cpn_led`
        - \-
    *   - :ref:`cpn_resistor`
        - \-

**Software Requirements**

The ``WebServer`` class is part of the board package, so there is nothing to install.

**Wiring**

One LED on ``D2`` with a 220 ohm resistor to ``GND``. Nothing else: the interesting part of this
lesson happens over the network.

.. image:: /img/wiring/wiring_led.png
    :width: 100%
    :align: center
    :alt: Breadboard with one LED, its 220 ohm resistor and the two jumper wires to D2 and GND

2. Code
-------

#. Open the sketch: **File > Open**, then ``04_iot/06_web_server/06_web_server.ino`` in the code
   you downloaded.
#. Edit ``WIFI_SSID`` and ``WIFI_PASSWORD`` at the top of the sketch.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**; the address it prints is where the page lives.

**Expected result**

.. code-block:: text

   Build a Web Server
   connecting to Wi-Fi........
   connected. Open http://192.168.1.23 in a browser on the same network
   web server started on port 80

Open that address in a browser on a phone or computer on the same network. The page says the board
has been running for some seconds, whether the LED is on or off, and carries three links:
``switch it on``, ``switch it off`` and ``plain status``. Tapping a switch link reloads the page
and the LED follows. ``/status`` answers in plain text instead of HTML; ``/nothing`` answers
``not found`` with a 404. The address belongs to your network, so the one above is illustrative.

.. literalinclude:: ../_code/04_iot/06_web_server/06_web_server.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, D2 an output, LED off,
                           join the network (dots, 20 s timeout, the address or the failure line),
                           register the routes, server.begin()
                           print "web server started on port 80"
   loop      ->  if the link is up: server.handleClient(), every pass

**The board now listens.** In the previous lessons it was a client that opened outgoing
connections. Here it binds to port 80 and waits for someone else to start the conversation:

.. code-block:: cpp

   WebServer server(80);          // the standard HTTP port

**Each path is a function.** A route is a pair: an address, and the function that answers it. The
browser asks for ``/``, and the board decides what that means. A route that matches nothing falls
to ``notFound``:

.. code-block:: cpp

   server.on("/", handleRoot);
   server.on("/led/on", handleLedOn);
   server.on("/led/off", handleLedOff);
   server.on("/status", handleStatus);
   server.onNotFound(handleNotFound);
   server.begin();

**The answer is a status code, a type and a body.** ``200`` means "here it is"; ``text/html`` tells
the browser to render it rather than show the source:

.. code-block:: cpp

   server.send(200, "text/html", page);

**A redirect saves a page reload.** After switching the LED the handler does not send a second
page; it tells the browser to go back to ``/`` with a ``303`` and a ``Location`` header. That is
why the links work without any JavaScript at all:

.. code-block:: cpp

   server.sendHeader("Location", "/", true);
   server.send(303, "text/plain", "");

**The page is assembled, not stored.** There is no file system involved: the HTML exists only in
the sketch's strings, and the numbers and the LED state are put in as the page is built:

.. code-block:: cpp

   page += F("<p>The board has been running for ");
   page += String(millis() / 1000);
   page += F(" seconds.</p><p>The LED is <b>");
   page += ledOn ? "on" : "off";
   page += F("</b>.</p>");

**Serving is a maintenance job.** ``loop()`` has to call ``server.handleClient()`` on every pass,
because that is when an arriving request is actually processed. Forget it and the browser waits
forever while the sketch looks perfectly alive:

.. code-block:: cpp

   void loop() {
     if (WiFi.status() == WL_CONNECTED) {
       server.handleClient();
     }
   }

3. Experiment
-------------

**Vary one thing at a time.** Upload after each change and reload the page:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - open the address in two browsers at once
        - both get the page: the board serves whoever asks, in turn
    *   - put a different word in the page text
        - it appears in the browser after a reload - the page lives in your code
    *   - ``LED_PIN`` ``D2`` → ``D3``
        - the page still loads, but the LED you watch does not change
    *   - unplug the board while the page is open
        - the browser reports the connection dropped: the server was the board

**Try it yourself.** No upload needed. Open ``/led/on`` directly in the address bar: the same
action without any HTML - a browser is just a request sender. Then open ``/nothing`` and watch the
answer in the page: ``not found``, with a 404, from your own handler.

**Further exercise.** Make one link that toggles the LED instead of two links that set it: a route
``/led/toggle`` whose handler flips ``ledOn``. It takes one line in the handler and shows why the
state and the two buttons are independent.

4. Troubleshooting
------------------

**The page never loads, although the IP address is printed.**

* **Cause:** the phone or laptop is on a different network, or the router isolates wireless clients
  from each other.
* **Solution:** put both devices on the same network and, if the router has a "client isolation" or
  "AP isolation" switch, turn it off.

**The page loads once, then stops answering.**

* **Cause:** ``server.handleClient()`` is missing from ``loop()``, or something inside the loop
  blocks for a long time.
* **Solution:** keep the loop short; a long ``delay()`` makes the server unreachable for its whole
  duration.

**The LED changes but the page never reloads.**

* **Cause:** a plain ``200`` was sent instead of a redirect.
* **Solution:** use ``303`` with a ``Location`` header, as the handlers do.

5. Summary
----------

The board answers requests now instead of making them:

* a server is a socket that listens: same board, opposite role
* routing is a table of path-and-function pairs, and status codes are the answer's header line
* ``handleClient()`` in the loop is what turns a sketch into a server

Next the same page gets a browser interface of its own: the state is shown and set from buttons
instead of typed addresses.
