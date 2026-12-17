.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _wifi_scanner:

01 Wi-Fi Scanner
================

*You will run one sketch and see, on the Serial Monitor, every Wi-Fi network the board can hear:
the sketch needs no password and no network of its own.*

**What is new here.** The board has a Wi-Fi radio inside the module; nothing is wired to it. A scan
is one question to that radio: list the access points in range. Each answer carries four fields -
name, signal, channel and encryption - and reading them is what the rest of the chapter builds on.

**It will not get you online.** The sketch joins nothing: it only listens, prints what it hears
and stops. That is deliberate, and it is the order of things - you cannot pick a network to join
until you can see which ones exist. Joining is the next lesson.

In this lesson, you will build:

* list the networks around you, with their name, signal and encryption
* read the four columns a scan returns: name, signal, channel and encryption
* spot which networks your phone sees and the board cannot, and why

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

Nothing to install: the Wi-Fi stack is part of the board package, and this lesson needs no network
of its own.

**Wiring**

No wiring: the radio is inside the module. This is the first lesson of the chapter that uses only
the board.

2. Code
-------

#. Open the sketch: **File > Open**, then ``04_iot/01_wifi_scanner/01_wifi_scanner.ino`` in the
   code you downloaded.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**.

**Expected result**

.. code-block:: text

   Wi-Fi Scanner - the networks around you
   scanning ...
   4 network(s) found
      #   RSSI  CH  secure  SSID
      1    -47   6  yes     HOME-2G
      2    -71   1  no      CoffeeShop
      3    -83  11  yes     DIRECT-3F
      4    -88  13  yes     NEIGHBOUR-2G
   scanning ...

A new scan starts every ten seconds; the rows belong to the scan that printed them. The names, the
numbers and the channels belong to your room, so the ones above are illustrative. If the radio
hears nothing, the monitor says ``no network found`` instead of the count.

.. literalinclude:: ../_code/04_iot/01_wifi_scanner/01_wifi_scanner.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, the radio in station mode,
                           print the title, wait 1 s
   loop      ->  every 10 s: print "scanning ...", ask the radio for the list (blocking),
                           print the count and the table, one row per network
             ->  WiFi.scanDelete(): free the list

**The scan is one call and one loop.** ``WiFi.scanNetworks()`` blocks for a few seconds while the
radio visits every channel, then returns how many networks it heard. One pass of the loop prints
one row:

.. code-block:: cpp

   int found = WiFi.scanNetworks();          // blocking, takes a few seconds
   Serial.println("   #   RSSI  CH  secure  SSID");
   for (int i = 0; i < found; i++) {
     Serial.printf("%4d %6d %3d  %-6s  %s\n",
                   i + 1,
                   WiFi.RSSI(i),
                   WiFi.channel(i),
                   WiFi.encryptionType(i) == WIFI_AUTH_OPEN ? "no" : "yes",
                   WiFi.SSID(i).c_str());
   }

**Each column is a field of the scan.** The header line names them, and the loop fills each one
from a call on the index ``i``:

.. list-table::
    :widths: 18 82
    :header-rows: 1

    *   - Column
        - What it tells you
    *   - ``SSID``
        - the name the network advertises; it is not unique
    *   - ``RSSI``
        - the signal in dBm: **closer to zero is stronger**, so -47 is a good connection and -88 a
          marginal one
    *   - ``CH``
        - the channel: 2.4 GHz networks use 1 to 13, and a channel above 13 is a 5 GHz network the
          board cannot hear
    *   - ``secure``
        - the encryption the network advertises; ``no`` means anyone nearby can join

**Scanning is listening, not joining.** The mode line is what makes a scan possible at all: only a
radio in station mode has something to scan with. ``WiFi.disconnect()`` clears whatever the board
was joined to:

.. code-block:: cpp

   WiFi.mode(WIFI_STA);
   WiFi.disconnect();

**A scan takes a moment.** The radio has to visit every channel, so the sketch waits between scans
instead of starting a new one on every pass. Asked too often, the list comes back short:

.. code-block:: cpp

   if (millis() - lastScan < SCAN_INTERVAL) {
     return;
   }
   lastScan = millis();

**The list is freed after use.** ``WiFi.scanDelete()`` releases the memory the scan used. Forgetting
that call is the usual reason a scanner works twice and then stops.

3. Experiment
-------------

**Vary one thing at a time.** Upload after each change; the Serial Monitor is the output:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``SCAN_INTERVAL`` ``10000`` → ``2000``
        - a new scan every two seconds: the radio spends more time scanning than idle, and the list
          can come back short
    *   - open your phone hotspot and scan again
        - the hotspot's name joins the list - the board sees networks, not people
    *   - run it near the router, then in another room
        - the same names stay, with lower dBm: walls cost roughly ten of them
    *   - compare the list with your phone's list
        - your phone sees more networks - it also has 5 GHz, which the board does not

**Try it yourself.** No upload needed. Walk through the room with the board and read the RSSI
column: every meter changes it, and a wall changes it more than a meter. Then cover the antenna
area with your hand - every value drops a few dBm, which is the cheapest antenna experiment there
is.

**Further exercise.** Print only the networks stronger than -70 dBm, and add the count underneath.
That turns the raw list into the form a connection routine needs: what is worth trying.

4. Troubleshooting
------------------

**``no network found`` appears, although the phone sees networks.**

* **Cause:** no 2.4 GHz network is in range, or the radio is not in station mode.
* **Solution:** check the phone on 2.4 GHz; a network that broadcasts only on 5 GHz is invisible to
  this board.

**Only one or two networks appear, while the phone sees ten.**

* **Cause:** the scan ran too soon after the previous one, or the board sits inside a metal case.
* **Solution:** keep a second between scans and keep the antenna area clear.

**A network you know is missing, although the phone sees it.**

* **Cause:** it is a 5 GHz network, or it hides its SSID.
* **Solution:** neither is a fault of the sketch. Hidden networks do not answer a scan; you have to
  connect to them by name.

5. Summary
----------

You can now see the radio's whole neighbourhood:

* a Wi-Fi network broadcasts its name and its encryption; listening is not joining
* signal strength in dBm is a negative number where closer to zero is better
* the ESP32 radio lives on 2.4 GHz, so a 5 GHz-only network does not exist for it

Next you will pick one of those networks and actually join it, which is where the password - and
the first real failure modes - appear.
