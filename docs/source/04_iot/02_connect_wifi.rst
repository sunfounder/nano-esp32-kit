.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _connect_wifi:

02 Connect to Wi-Fi
===================

*You will type your network name and password into two lines, upload, and watch the board print
an IP address you can open from your phone.*

**What is new here.** The scanner listened; this lesson joins. Joining needs two things the sketch
cannot guess - your network's name and its password - and that is the first configuration a reader
has to take out into the world.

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

Nothing to install: the Wi-Fi stack ships with the board package.

**Wiring**

No wiring: the radio is inside the module. What you need instead is the **name and password of a
2.4 GHz network**. The ESP32 cannot see or join a 5 GHz-only network, and that is the most common
reason this lesson fails on the first try.

2. Code
-------

#. Open the sketch: **File > Open**, then ``04_iot/02_connect_wifi/02_connect_wifi.ino`` in the
   code you downloaded.
#. Edit ``WIFI_SSID`` and ``WIFI_PASSWORD`` at the top of the sketch.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**.

**Expected result**

.. code-block:: text

   Connect to Wi-Fi
   connecting to "your-network" ...................
   connected. IP address: 192.168.1.23
   signal strength: -47 dBm
   open this address in a browser on the same network: http://192.168.1.23
   still connected, IP 192.168.1.23, -47 dBm

Each dot is a quarter of a second of waiting, so a typical join prints a dozen of them. The address
and the signal belong to your network, so the numbers above are illustrative. Once the link is up
the monitor prints the same address again every ten seconds; pull the router's plug and it says
``connection lost - reconnecting`` instead.

.. literalinclude:: ../_code/04_iot/02_connect_wifi/02_connect_wifi.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, print the title,
                           station mode, WiFi.begin(), wait up to 15 s, a dot per 250 ms
                           -> joined: the IP, the signal and the address to open
                           -> not joined: the two lines that say what to check
   loop      ->  every 10 s: joined? print the address and the signal : reconnect

**The credentials are placeholders on purpose.** The sketch ships with ``your-network`` and
``your-password``; replace them in your own copy, and leave the placeholders in the version you
share or commit - a real password in a repository is a password you have given away:

.. code-block:: cpp

   const char *WIFI_SSID     = "your-network";
   const char *WIFI_PASSWORD = "your-password";

**Connecting is a request plus a wait.** ``WiFi.begin()`` only starts the process; the association
takes a second or two. The sketch waits and prints a dot now and then, and the timeout is what
keeps a wrong password from hanging it forever:

.. code-block:: cpp

   WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
   unsigned long start = millis();
   while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) {
     delay(250);
     Serial.print('.');
   }

**A connection is not a promise.** Once associated the board has an IP address and a signal
strength, but the link can still drop. The loop checks the status on every pass and reconnects when
needed, so the board recovers without the reset button:

.. code-block:: cpp

   if (WiFi.status() == WL_CONNECTED) {
     Serial.print("still connected, IP ");
     Serial.println(WiFi.localIP());
   } else {
     Serial.println("connection lost - reconnecting");
     connectToWifi();
   }

**The address is the point of it all.** ``WiFi.localIP()`` is the number the rest of the chapter
uses to find this board: a browser on the same network can reach it, and a later lesson puts a
server behind it:

.. code-block:: cpp

   Serial.print("open this address in a browser on the same network: http://");
   Serial.println(WiFi.localIP());

3. Experiment
-------------

**Vary one thing at a time.** Upload after each change; the Serial Monitor is the output:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - one letter of ``WIFI_PASSWORD``
        - fifteen seconds of dots, then the two lines that say what to check: the sketch does not
          freeze
    *   - turn the router off and press **RESET**
        - the same fifteen seconds and the same lines: that is what "not connected" means
    *   - move the board away from the router
        - it joins, but the signal strength drops; below about -80 dBm the link becomes unreliable
    *   - compare the dBm with the scanner lesson
        - the same network shows a similar value - the radio has not changed

**Try it yourself.** No upload needed. Note the address the board prints, then type ``http://`` and
that address into a browser on a phone on the same network. Nothing answers yet: the board has no
server, which is exactly what the web server lesson adds. An address is not a service.

**Further exercise.** Print how long the association took, in milliseconds, and compare a cold
start (board just powered) with a warm one (router just rebooted). The difference is usually the
router's DHCP, not the board.

4. Troubleshooting
------------------

**``no connection - check the name, the password`` appears.**

* **Cause:** a wrong name, a wrong password, or a 5 GHz-only network.
* **Solution:** check the spelling of the SSID exactly, copy the password instead of retyping it,
  and confirm the network appears in the scanner's list.

**The IP address is printed, but no browser can reach the board.**

* **Cause:** that is expected here - the board has no server yet.
* **Solution:** nothing to fix; the address becomes useful in the web server lesson.

**``connection lost - reconnecting`` appears after a few minutes.**

* **Cause:** a weak signal, or a router that hides idle clients.
* **Solution:** check the dBm it printed while connected; below about -80 dBm the link is
  unreliable, and moving the board closer is the fix.

5. Summary
----------

The board is on the network, with an address of its own:

* credentials live in two constants, and the shared version keeps the placeholders
* connecting is a start call plus a bounded wait: the timeout is what saves a wrong password from
  freezing the sketch
* a connection can drop, so the loop checks it - that one check is the difference between a demo
  and a device

Now that the board has an IP address, the next lessons give it something to do with the network:
first the correct time, then the weather.
