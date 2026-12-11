.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

07 Web Control Dashboard
========================

*You will control an LED from your phone through a web page, and the page will always
show the LED's real state.*

**What is new here.** Open the previous lesson in two browsers, then tap "turn on" in
one of them: the LED lights up, but the other window still shows the page it loaded,
so your two screens disagree with the lamp on the desk. This version fixes that — the
board keeps the state and writes the page from it every time, so every browser tells
the same story, and a friend on a second phone can switch the same LED without the
two of you seeing different things.

In this lesson, you will build:

* add a control to a page without writing any JavaScript
* keep the page honest: it shows the LED state instead of assuming it
* tell apart the two requests a single tap produces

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

One LED on ``D2`` with a 220 ohm resistor to ``GND``, exactly as in the previous
lesson. The new part is the page, not the circuit.

.. image:: /img/wiring/wiring_led.png
    :width: 100%
    :align: center
    :alt: Breadboard with one LED, its 220 ohm resistor and the two jumper wires to D2 and GND

2. Code
-------

Open the sketch of this lesson, ``04_iot/07_web_control_dashboard/07_web_control_dashboard.ino``,
and upload it.


**A link is a button.** The page does not need a script: an ``<a>`` element that points
at ``/on`` is a complete control, because tapping it is a GET request:

.. code:: html

   <a href="/on">turn on</a>
   <a href="/off">turn off</a>
   <a href="/toggle">toggle</a>

**One variable describes the light.** A single ``bool`` is the truth, and every handler
reads it. This is the piece the previous lesson did not keep: it wrote to the pin and
remembered nothing, so it had no way to describe the lamp. Here the page is generated
from the variable on every request, so what the phone shows matches what the board is
actually doing:

.. code:: cpp

   bool ledOn = false;

**Each tap is two requests.** First the browser asks for ``/on``; the board changes
the variable and answers with a redirect; then the browser asks for ``/`` and gets a
page that already knows the new state. That is why the page and the LED never disagree
— and why the Serial Monitor shows two lines per tap.

**One more route answers with data, not a page.** ``/status`` sends a small JSON
document — ``{"led":"on"}`` — so a program can ask for the state without parsing HTML.
That is the same idea the dashboard lesson will build on, and it costs three lines:

.. code:: cpp

   String json = "{\"led\":\"";
   json += ledOn ? "on" : "off";
   json += "\"}";
   server.send(200, "application/json", json);

**Three actions, one state.** ``/on`` and ``/off`` force a state; ``/toggle`` flips
whatever the state is, which is what a single button on a phone usually wants. All
three end in the same redirect, so the page always comes back describing the result.
**A redirect keeps the address bar clean.** If the handler answered with the page
directly, the browser would stay on ``/on``, and a refresh would repeat the action.
Sending ``303`` with a ``Location`` header puts the browser back on ``/``:

.. code:: cpp

   server.sendHeader("Location", "/", true);
   server.send(303, "text/plain", "");

**Generate, do not hard-code.** The page is assembled in a ``String`` with the current
state inserted, which is the simplest template engine there is — and the exact thing a
framework would do for you later.

.. literalinclude:: ../_code/04_iot/07_web_control_dashboard/07_web_control_dashboard.ino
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
    *   - open the page on your phone
        - the same page, and the buttons work from any device on the network
    *   - press the button and watch the on-board LED
        - the state changes and the page updates to match
    *   - open the page on two phones
        - both show the same state: there is one LED, not one per browser
    *   - turn Wi-Fi off on the phone
        - the buttons stop working: the page needs the board, not just the browser


.. list-table::
    :widths: 40 60
    :header-rows: 1

    *   - Try this
        - What to watch for
    *   - tap the button on your phone
        - the LED changes and the page reloads showing the new state
    *   - open the same address in two browsers
        - both pages agree after a refresh: the state lives on the board, not in the
          browser
    *   - press the phone's back button after a tap
        - you land on the previous page; nothing is re-sent, because the action was a
          redirect
    *   - turn the board off and on
        - the LED returns to the state the sketch initialises, which is why the
          variable starts as ``false``

**Challenge.** Add a third link that makes the LED blink three times and then returns to
the page. The handler can block for a second here — and the page will be unresponsive
during that second, which is exactly the lesson of the next chapter's non-blocking work.

4. Troubleshooting
------------------

**The page loads on the phone, but the LED never changes.**
 * *Cause:* the LED is on another pin than the sketch expects, or the handlers were
   never registered.
 * *Solution:* check ``D2`` and its resistor, and confirm the ``server.on(...)`` calls
   exist for both ``/on`` and ``/off``.

**The LED changes, but the page still shows the old state.**
 * *Cause:* the page is a static string, so it cannot know the variable changed.
 * *Solution:* build the page with the current state inserted — that is what the
   ``String`` concatenation in the sketch does.

**Taps feel slow.**
 * *Cause:* the phone reconnects for each request, and ``handleClient()`` is only served
   once per loop.
 * *Solution:* keep the loop free of ``delay()``. A blocking handler makes every tap wait
   for it.

5. Summary
----------

* A link is a control: no JavaScript is needed to send a GET request.
* The board holds the state, and the page is generated from it — that is why two phones
  always agree.
* A redirect after an action is what keeps refresh and back-button behaviour sane.

Next the page stops being a switch and becomes a dashboard: several sensor values,
updated while you watch.
