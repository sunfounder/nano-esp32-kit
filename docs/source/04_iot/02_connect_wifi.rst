.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

02 Connect to Wi-Fi
===================

*You will type your network name and password into two lines, upload, and watch the
board print an IP address you can open from your phone.*

In this lesson, you will build:

* put your own network into a sketch without breaking it for everybody else
* watch the dots, the timeout and the IP address that follow ``WiFi.begin()``
* keep the link alive: notice when it drops, and reconnect without a reset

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

**Software Requirements**

Nothing to install. The Wi-Fi stack ships with the board package.

**Wiring**

No wiring: the radio is inside the module. What you need instead is the **name and
password of a 2.4 GHz network**. The ESP32 cannot see or join a 5 GHz-only network,
and that is the most common reason this lesson fails on the first try.

2. Code
-------

Open the sketch of this lesson, ``nanoesp32code/04_iot/02_connect_wifi/02_connect_wifi.ino``, and
upload it.

**The credentials are placeholders on purpose.** The sketch ships with
``your-ssid`` and ``your-password``, and you replace them in your own copy. Leave the
placeholders in the version you share or commit: a real password in a repository is a
password you have given away.

**Connecting is a request plus a wait.** ``WiFi.begin()`` only starts the process; the
association takes a second or two. The sketch waits and prints dots, and the timeout is
what keeps a wrong password from hanging it forever:

.. code:: cpp

   WiFi.mode(WIFI_STA);
   WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
   while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) {
     delay(250);
     Serial.print('.');
   }

**A connection is not a promise.** Once associated the board has an IP address and a
signal strength, but the link can still drop. The loop checks the status on every pass
and reconnects when needed, so the board recovers without a reset button.

The IP address is worth noticing: it is printed in the form ``http://192.168.x.x``. A
browser on the same network can reach the board at that address — as soon as a later
lesson puts a server there.

.. literalinclude:: ../_code/04_iot/02_connect_wifi/02_connect_wifi.ino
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
    *   - put a wrong password in the sketch
        - the status reports a failure, and nothing else in the sketch runs
    *   - move the board away from the router
        - it connects, but the first message takes longer to leave
    *   - turn the router off and reset
        - the sketch waits, then gives up: that is what "not connected" means
    *   - connect, then note the address it prints
        - that address is how everything later in the chapter finds this board


.. list-table::
    :widths: 40 60
    :header-rows: 1

    *   - Try this
        - What to watch for
    *   - upload with the right name and password
        - a few dots, then the IP address and the signal in dBm
    *   - change one letter of the password
        - fifteen seconds of dots, then the hints; the board does not freeze
    *   - switch the router off and on again
        - the loop reconnects by itself within a minute
    *   - compare the dBm with the scanner lesson
        - the same network shows a similar value — the radio has not changed

**Challenge.** Print how long the association took, in milliseconds, and compare a
cold start (board just powered) with a warm one (router just rebooted). The difference
is usually the router's DHCP, not the board.

4. Troubleshooting
------------------

**The dots never stop, and then the hints appear.**
 * *Cause:* wrong name, wrong password, or a 5 GHz-only network.
 * *Solution:* check the spelling of the SSID exactly, copy the password instead of
   retyping it, and confirm the network appears in the scanner lesson.

**The IP address is printed, but no browser can reach the board.**
 * *Cause:* that is expected here — the board has no server yet.
 * *Solution:* nothing to fix; the address becomes useful in the web server lesson.

**The board connects, then drops after a few minutes.**
 * *Cause:* a weak signal, or a router that hides idle clients.
 * *Solution:* compare the dBm with the scanner lesson; below about -80 dBm the link
   becomes unreliable, and moving the board closer is the fix.

5. Summary
----------

* Credentials live in two constants, and the shared version keeps the placeholders.
* Connecting is a start call plus a bounded wait: the timeout is what saves a wrong
  password from freezing the sketch.
* A connection can drop, so the loop checks it — that one check is the difference
  between a demo and a device.

Now that the board has an IP address, the next two lessons give it something to do
with the network: first the correct time, then real weather data.
