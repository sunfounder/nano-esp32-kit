.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _control_from_phone:

07 Web Control Dashboard
========================

*You will control an LED from your phone through a web page, and the page will always show the
LED's real state.*

**What is new here.** The previous page was built once and sent; if a second browser flipped the
LED, the first one went on showing the old state. This lesson keeps the state on the board and has
the page ask for it once a second, so every phone in the room shows the same thing.

In this lesson, you will build:

* add controls to a page as links and buttons
* keep the page honest: it shows the LED state instead of assuming it
* tell apart the two requests a single tap produces
* let a page follow a state that changed somewhere else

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

Nothing to install: the ``WebServer`` class comes with the board package.

**Wiring**

One LED on ``D2`` with a 220 ohm resistor to ``GND``, exactly as in the previous lesson. The new
part is the page, not the circuit.

.. image:: /img/wiring/wiring_led.png
    :width: 100%
    :align: center
    :alt: Breadboard with one LED, its 220 ohm resistor and the two jumper wires to D2 and GND

2. Code
-------

#. Open the sketch: **File > Open**, then
   ``04_iot/07_web_control_dashboard/07_web_control_dashboard.ino`` in the code you downloaded.
#. Edit ``WIFI_SSID`` and ``WIFI_PASSWORD`` at the top of the sketch.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**; the address it prints is where the page lives.

**Expected result**

.. code-block:: text

   Control an LED from Your Phone
   connecting to Wi-Fi........
   open http://192.168.1.23 on your phone
   web server started on port 80

The page shows the LED state in bold and two big buttons, ``ON`` and ``OFF``, with a link under
them that flips the state. A tap reloads the page and the LED follows; opening the same address on
a second phone shows the same state, and both phones change it for each other within a second.
``/status`` answers in JSON - ``{"led":"on","uptime_s":123}`` - which is what the page uses to stay
current. The address belongs to your network, so the one above is illustrative.

.. literalinclude:: ../_code/04_iot/07_web_control_dashboard/07_web_control_dashboard.ino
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

**A link is a button.** The page needs no script for the action: an ``<a>`` element that points at
``/on`` is a complete control, because tapping it is a GET request. The ``<button>`` inside is only
there to make it big enough for a thumb:

.. code-block:: cpp

   page += F("<p><a href=\"/on\"><button style=\"font-size:1.6em;padding:0.6em 1.2em\">ON</button></a>");
   page += F("&nbsp;&nbsp;<a href=\"/off\"><button style=\"font-size:1.6em;padding:0.6em 1.2em\">OFF</button></a></p>");
   page += F("<p><a href=\"/toggle\">flip the current state</a></p>");

**One variable describes the light.** A single ``bool`` is the truth and every handler reads it.
The previous lesson wrote to the pin and remembered nothing, so it had no way to describe the
lamp:

.. code-block:: cpp

   bool ledOn = false;
   void applyLed() {
     digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
   }

**Three actions, one state.** ``/on`` and ``/off`` force a state; ``/toggle`` flips whatever the
state is, which is what a single button on a phone usually wants. All three end in the same
redirect:

.. code-block:: cpp

   void handleOn()     { ledOn = true;  applyLed(); server.sendHeader("Location", "/", true); server.send(303, "text/plain", ""); }
   void handleOff()    { ledOn = false; applyLed(); server.sendHeader("Location", "/", true); server.send(303, "text/plain", ""); }
   void handleToggle() { ledOn = !ledOn; applyLed(); server.sendHeader("Location", "/", true); server.send(303, "text/plain", ""); }

**A redirect keeps the address bar clean.** If the handler answered with the page directly, the
browser would stay on ``/on``, and a refresh would repeat the action. Sending ``303`` with a
``Location`` header puts the browser back on ``/``, and one tap becomes two requests:

.. code-block:: cpp

   server.sendHeader("Location", "/", true);
   server.send(303, "text/plain", "");

**The state is served as data.** ``/status`` sends a small JSON document - the state and the
uptime - so a program can ask for the state without parsing HTML:

.. code-block:: cpp

   String json = "{\"led\":\"";
   json += ledOn ? "on" : "off";
   json += "\",\"uptime_s\":";
   json += String(millis() / 1000);
   json += "}";
   server.send(200, "application/json", json);

**The page then asks for it.** A few lines of JavaScript in the page fetch ``/status`` once a
second and write the answer into the bold field. That is what makes two browsers agree: neither of
them keeps the state - they both read it from the board:

.. code-block:: cpp

   page += F("<script>function poll(){fetch('/status').then(r=>r.json()).then(d=>{");
   page += F("document.getElementById('state').textContent=d.led;});}");
   page += F("poll();setInterval(poll,1000);</script></body></html>");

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
    *   - ``setInterval(poll,1000)`` → ``setInterval(poll,10000)``
        - the other phone takes up to ten seconds to notice a change
    *   - tap the link ``flip the current state``
        - one request, one flip, back on ``/``: the toggle needs no state sent by the browser
    *   - turn Wi-Fi off on the phone
        - the buttons stop working and the poll stops: the page needs the board, not just the
          browser

**Try it yourself.** No upload needed. Press the phone's back button after a tap: you land on the
previous page, and nothing is re-sent, because the action was a redirect. Then open ``/status``
directly in the address bar - the same JSON the page's script reads.

**Further exercise.** Add a third link that makes the LED blink three times and then returns to
the page. The handler can block for a second here - and the page stops answering for exactly that
second, which is the first thing to notice about a loop that waits.

4. Troubleshooting
------------------

**The page loads on the phone, but the LED never changes.**

* **Cause:** the LED is on another pin than the sketch expects, or the handlers were never
  registered.
* **Solution:** check ``D2`` and its resistor, and confirm the ``server.on(...)`` calls exist for
  ``/on``, ``/off`` and ``/toggle``.

**The state does not update until the page is reloaded.**

* **Cause:** the script is missing, or ``/status`` is not registered.
* **Solution:** open ``/status`` in the address bar: if it does not answer JSON, the route is
  missing; if it does, the script in the page was edited.

**Taps feel slow.**

* **Cause:** the phone reconnects for each request, and ``handleClient()`` is only served once per
  loop.
* **Solution:** keep the loop free of ``delay()``. A blocking handler makes every tap wait for it.

5. Summary
----------

The board is the source of truth, and the page is a view of it:

* a link is a control: no JavaScript is needed to send a GET request
* the board holds the state, and ``/status`` hands it out as data
* a redirect after an action is what keeps refresh and back-button behaviour sane

Next the control moves off the local network: a phone will reach the board over a public message
broker, from anywhere.
