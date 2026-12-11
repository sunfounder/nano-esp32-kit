.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

06 Build a Web Server
=====================

*You will put a small web page on the board, open it from a phone on the same
network, and switch an LED by tapping a link on that page.*

In this lesson, you will build:

* a page served by the board, reachable at the address printed on the Serial Monitor
* three routes — the page, the LED on, and the LED off — each answered by its own
  function
* the right status code for each case: 200 for the page, 303 after a tap, 404 for an
  address that does not exist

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

One LED on ``D2`` with a 220 ohm resistor to ``GND``. Nothing else: the interesting part
of this lesson happens over the network.

.. image:: /img/wiring/wiring_led.png
    :width: 100%
    :align: center
    :alt: Breadboard with one LED, its 220 ohm resistor and the two jumper wires to D2 and GND

2. Code
-------

Open the sketch of this lesson, ``04_iot/06_web_server/06_web_server.ino``, and
upload it.

**The board now listens.** In the previous lessons it was a client that opened outgoing
connections. Here it binds to port 80 and waits for someone else to start the
conversation:

.. code:: cpp

   WebServer server(80);          // the standard HTTP port

**Each path is a function.** A route is a pair: an address, and the function that
answers it. The browser asks for ``/``, and the board decides what that means:

.. code:: cpp

   server.on("/", handleRoot);          // the page itself
   server.on("/led/on", handleLedOn);   // a link that turns the LED on
   server.on("/led/off", handleLedOff);

**The answer is a status code, a type and a body.** ``200`` means "here it is";
``text/html`` tells the browser to render it rather than show the source:

.. code:: cpp

   server.send(200, "text/html", page);

**A redirect saves a page reload.** After switching the LED the handler does not send a
second page; it tells the browser to go back to ``/`` with a ``303`` and a ``Location``
header. That is why the button works without any JavaScript at all:

.. code:: cpp

   server.sendHeader("Location", "/", true);
   server.send(303, "text/plain", "");

**Serving is a maintenance job.** ``loop()`` has to call ``server.handleClient()`` on
every pass, because that is when an arriving request is actually processed. Forget it
and the browser waits forever while the sketch looks perfectly alive.

.. literalinclude:: ../_code/04_iot/06_web_server/06_web_server.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.** One thing at a time, then upload again.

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


.. list-table::
    :widths: 40 60
    :header-rows: 1

    *   - Try this
        - What to watch for
    *   - open the printed address in a browser
        - a page appears, served by a board smaller than your thumb
    *   - click the LED link
        - the page reloads and the LED changes — two requests, one click
    *   - open ``/led/on`` directly in the address bar
        - the same action without any HTML; a browser is just a request sender
    *   - open ``/nothing``
        - ``404 not found``, from your own handler

**Challenge.** Add a ``/status`` page that prints the uptime in seconds and the number
of requests served so far. Counting requests in a global variable is the first step
towards any real monitoring.

4. Troubleshooting
------------------

**The page never loads, although the IP address is printed.**
 * *Cause:* the phone or laptop is on a different network, or the router isolates
   wireless clients from each other.
 * *Solution:* put both devices on the same network and, if the router has a "client
   isolation" or "AP isolation" switch, turn it off.

**The page loads once, then stops answering.**
 * *Cause:* ``server.handleClient()`` is missing from ``loop()``, or something inside the
   loop blocks for a long time.
 * *Solution:* keep the loop short; a long ``delay()`` makes the server unreachable for
   its whole duration.

**The LED changes but the page never reloads.**
 * *Cause:* a plain ``200`` was sent instead of a redirect.
 * *Solution:* use ``303`` with a ``Location`` header, as the handlers do.

5. Summary
----------

* A server is a socket that listens: same board, opposite role.
* Routing is a table of path-and-function pairs, and status codes are the answer's
  header line.
* ``handleClient()`` in the loop is what turns a sketch into a server.

Next the same page gets a second job: controlling an LED from a phone, with the state
visible in the page itself.
