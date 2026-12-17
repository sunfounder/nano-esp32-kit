.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _web_server:

06 Build a Web Server
=====================

*You will put a small web page on the board, open it from a phone on the same network, tap a
button on it and watch the LED obey - and the page always shows the LED's real state.*

**What is new here.** So far the board has always been the one that asks: a time server, a weather
service, a message broker. Here it is the one that answers. It waits for a browser to connect,
and it answers only a few addresses - ``/`` for the page, ``/on`` to switch the LED on, and so on.
Each address is answered by one function written in the sketch, and the page asks for the state
once a second, so every phone in the room shows the same thing.

In this lesson, you will build:

* a page served by the board, reachable at the address printed on the Serial Monitor
* routes for the page, the LED, the state and an unknown address, each answered by its own
  function
* the right status code for each case: 200 for a page, 303 after a tap, 404 for an address that
  does not exist
* a page that keeps showing the LED's real state, whichever phone changed it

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
#. Edit ``WIFI_SSID`` and ``WIFI_PASS`` at the top of the sketch.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**; the address it prints is where the page lives.

**Expected result**

.. code-block:: text

   Build a Web Server
   connecting to Wi-Fi........
   open http://192.168.1.23 on your phone
   web server started on port 80

Open that address in a browser on a phone or computer on the same network. The page shows the LED
state in bold and two big buttons, ``ON`` and ``OFF``, with a link under them that flips the state.
A tap reloads the page and the LED follows; opening the same address on a second phone shows the
same state, and both phones change it for each other within a second. ``/status`` answers in JSON -
``{"led":"on","uptime_s":123}`` - which is what the page uses to stay current. ``/nothing`` answers
``not found`` with a 404. The address belongs to your network, so the one above is illustrative.

.. literalinclude:: ../_code/04_iot/06_web_server/06_web_server.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, D2 an output, LED off,
                           join the network (dots, 20 s timeout, the address or the failure line),
                           print the address; register /, /status, /on, /off, /toggle, notFound
   loop      ->  if the link is up: server.handleClient(), every pass
   browser   ->  GET /          the page and its script
                 every second   GET /status, write the ``led`` field into the page
                 tap ON         GET /on -> state on -> 303 back to /

**The board now listens.** In the previous lessons it was a client that opened outgoing
connections. Here it binds to port 80 and waits for someone else to start the conversation:

.. code-block:: cpp

   WebServer server(80);          // the standard HTTP port

**Each path is a function.** A route is a pair: an address, and the function that answers it. The
browser asks for ``/``, and the board decides what that means. A route that matches nothing falls
to ``notFound``:

.. code-block:: cpp

   server.on("/", handleRoot);
   server.on("/status", handleStatus);
   server.on("/on", handleOn);
   server.on("/off", handleOff);
   server.on("/toggle", handleToggle);
   server.onNotFound(handleNotFound);
   server.begin();

**The answer is a status code, a type and a body.** ``200`` means "here it is"; ``text/html`` tells
the browser to render the page, and ``application/json`` tells the page's script to read a record:

.. code-block:: cpp

   server.send(200, "text/html", page);             // handleRoot: the page itself
   server.send(200, "application/json", json);      // handleStatus: the state as data

**A link is a button.** The page needs no script for the action: an ``<a>`` element that points at
``/on`` is a complete control, because tapping it is a GET request. The ``<button>`` inside is only
there to make it big enough for a thumb:

.. code-block:: cpp

   page += F("<p><a href=\"/on\"><button style=\"font-size:1.6em;padding:0.6em 1.2em\">ON</button></a>");
   page += F("&nbsp;&nbsp;<a href=\"/off\"><button style=\"font-size:1.6em;padding:0.6em 1.2em\">OFF</button></a></p>");
   page += F("<p><a href=\"/toggle\">flip the current state</a></p>");

**Three actions, one state.** A single ``bool`` is the truth and every handler reads it. ``/on`` and
``/off`` force a state; ``/toggle`` flips whatever the state is, which is what a single button on a
phone usually wants. All three end in the same redirect:

.. code-block:: cpp

   bool ledOn = false;
   void applyLed() {
     digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
   }

**A redirect keeps the address bar clean.** If the handler answered with the page directly, the
browser would stay on ``/on``, and a refresh would repeat the action. Sending ``303`` with a
``Location`` header puts the browser back on ``/``, and one tap becomes two requests:

.. code-block:: cpp

   void handleOn()     { ledOn = true;  applyLed(); server.sendHeader("Location", "/", true); server.send(303, "text/plain", ""); }
   void handleOff()    { ledOn = false; applyLed(); server.sendHeader("Location", "/", true); server.send(303, "text/plain", ""); }
   void handleToggle() { ledOn = !ledOn; applyLed(); server.sendHeader("Location", "/", true); server.send(303, "text/plain", ""); }

**The page is assembled, not stored.** There is no file system involved: the HTML exists only in
the sketch's strings, and it is built into a ``String`` as the request is answered:

.. code-block:: cpp

   page += F("<title>LED</title></head><body style=\"font-family:sans-serif;text-align:center\">");
   page += F("<h1>Nano ESP32 LED</h1><p style=\"font-size:1.4em\">the LED is <b id=\"state\">...</b></p>");

**The state is served as data.** ``/status`` sends a small JSON document - the state and the uptime
- so a program can ask for the state without parsing HTML:

.. code-block:: cpp

   String json = "{\"led\":\"";
   json += ledOn ? "on" : "off";
   json += "\",\"uptime_s\":";
   json += String(millis() / 1000);
   json += "}";
   server.send(200, "application/json", json);

**The page then asks for it.** A few lines of JavaScript in the page fetch ``/status`` once a
second and write the answer into the bold field. That is what makes two phones agree: neither of
them keeps the state - they both read it from the board:

.. code-block:: cpp

   page += F("<script>function poll(){fetch('/status').then(r=>r.json()).then(d=>{");
   page += F("document.getElementById('state').textContent=d.led;});}");
   page += F("poll();setInterval(poll,1000);</script></body></html>");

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
    *   - open the page on two phones
        - both show the same state: there is one LED, not one per browser
    *   - tap the link ``flip the current state``
        - one request, one flip, back on ``/``: the toggle needs no state sent by the browser
    *   - ``setInterval(poll,1000)`` → ``setInterval(poll,10000)``
        - the other phone takes up to ten seconds to notice a change
    *   - open ``/nothing`` in the address bar
        - ``not found``, with a 404, from your own handler
    *   - unplug the board while the page is open
        - the browser reports the connection dropped: the server was the board
    *   - turn Wi-Fi off on the phone
        - the buttons stop working and the poll stops: the page needs the board, not just the
          browser

**Try it yourself.** No upload needed. Open ``/on`` directly in the address bar: the same action
without any HTML - a browser is just a request sender. Then open ``/status`` directly: the same JSON
the page's script reads. Press the phone's back button after a tap: you land on the previous page
and nothing is re-sent, because the action was a redirect.

**Further exercise.** Add a link that makes the LED blink three times and then returns to the page.
The handler can block for a second here - and the page stops answering for exactly that second,
which is the first thing to notice about a loop that waits.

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

**The state does not update until the page is reloaded.**

* **Cause:** the script is missing, or ``/status`` is not registered.
* **Solution:** open ``/status`` in the address bar: if it does not answer JSON, the route is
  missing; if it does, the script in the page was edited.

**``no Wi-Fi - check the name, the password and the 2.4 GHz band`` appears.**

* **Cause:** the two Wi-Fi macros are still placeholders, the password has a typo, or the network is
  5 GHz only.
* **Solution:** edit ``WIFI_SSID`` and ``WIFI_PASS``, and use a 2.4 GHz network.

**Taps feel slow.**

* **Cause:** the phone reconnects for each request, and ``handleClient()`` is only served once per
  loop.
* **Solution:** keep the loop free of ``delay()``. A blocking handler makes every tap wait for it.

5. Summary
----------

The board answers requests now instead of making them:

* a server is a socket that listens: same board, opposite role
* routing is a table of path-and-function pairs, and status codes are the answer's header line
* a link is a control: tapping it is a GET request, and a redirect keeps the address bar clean
* the board holds the state, and ``/status`` hands it out as JSON for the page to poll
* ``handleClient()`` in the loop is what turns a sketch into a server

Next the control leaves the router: the board is reached with Bluetooth, with no IP address and no
password.
