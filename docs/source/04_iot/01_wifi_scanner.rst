.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

01 Wi-Fi Scanner
================

*You will run one sketch and see, on the Serial Monitor, every Wi-Fi network the
board can hear — with no password and no setup at all.*

In this lesson, you will build:

* list the networks around you, with their name, signal and encryption
* read the three fields a scan returns: name, signal strength and encryption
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

Nothing to install: the Wi-Fi stack is part of the board package, and this lesson
needs no network of its own.

**Wiring**

No wiring. This is the first lesson of the chapter that uses only the board.

2. Run the App
--------------

Open the sketch of this lesson, ``nanoesp32code/04_iot/01_wifi_scanner/01_wifi_scanner.ino``,
and upload it. Open the Serial Monitor at 115200 baud. After a few seconds the board
prints a list like this:

.. code:: text

   4 network(s) found
    # RSSI CH secure SSID
      0    -47  6    yes HOME-2G
      1    -71 36    yes NEIGHBOUR-5G
      2    -83  1     no CoffeeShop
      3    -88 11    yes DIRECT-3F

**The whole sketch is one call and one loop.** The scan is blocking — it takes a few
seconds and returns how many networks it heard — and then every entry is read by
index:

**Three fields, three meanings.** The name is the SSID — what the network calls
itself, and it is not unique. The number in dBm is the signal: **closer to zero is
stronger**, so -47 is a good connection and -88 is a marginal one. The channel tells
you where in the band it lives; 2.4 GHz networks use 1 to 13, and anything above 13
belongs to the 5 GHz band the board cannot hear. The secure column is the encryption
the network advertises; "no" means anyone nearby can join.

**Scanning is listening, not joining.** ``WiFi.scanNetworks()`` asks the radio to
step through the channels and note what it hears. It never associates with a
network, so it needs no password, and that is why this lesson comes first.

**A scan takes a moment.** The radio has to visit every channel, so the sketch waits
between scans instead of starting a new one every loop. Ask too often and the results
come back short. ``WiFi.scanDelete()`` releases the list — forgetting it is the
usual reason a scanner works twice and then stops.

The sketch of this lesson is listed below in full. Read it top to bottom once, then
come back to the experiment.

.. literalinclude:: ../_code/04_iot/01_wifi_scanner/01_wifi_scanner.ino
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
    *   - run it near a router, then in another room
        - the same networks appear with a much lower signal: strength is distance
    *   - walk until a network disappears
        - that is the practical range of 2.4 GHz indoors
    *   - watch the Serial Monitor for one full scan
        - each network is printed once per scan: the list is the whole output
    *   - open your phone hotspot and scan again
        - a new name appears - the board sees networks, not people


.. list-table::
    :widths: 40 60
    :header-rows: 1

    *   - Try this
        - What to watch for
    *   - walk around the room with the board
        - the dBm values change; walls cost roughly 10 dBm each
    *   - hold the board next to the router
        - the strongest network climbs to about -30 dBm
    *   - compare the list with your phone's list
        - your phone sees more networks — it also has 5 GHz; the ESP32 is 2.4 GHz only
    *   - cover the antenna area with your hand
        - every value drops a few dBm, which is the cheapest antenna experiment
          there is

**Challenge.** Print only the networks stronger than -70 dBm, and add a count. That
turns the raw list into the form a real connection routine needs: "what is worth
trying".

4. Troubleshooting
------------------

**The list is empty.**
 * *Cause:* there is no 2.4 GHz network nearby, or the radio did not start.
 * *Solution:* if your phone also sees nothing on 2.4 GHz, that is the answer. A
   router that broadcasts only 5 GHz is invisible to this board.

**Only one or two networks appear, while the phone sees ten.**
 * *Cause:* the scan ran too soon after the previous one, or the board is inside a
   metal case.
 * *Solution:* keep a second between scans and keep the antenna area clear.

**A network you know is missing, although the phone sees it.**
 * *Cause:* it is a 5 GHz network, or it hides its SSID.
 * *Solution:* neither is a fault of the sketch. Hidden networks do not answer a
   scan; you have to connect to them by name.

5. Summary
----------

* A Wi-Fi network broadcasts its name and its encryption; listening is not joining.
* Signal strength in dBm is a negative number where closer to zero is better.
* The ESP32 radio lives on 2.4 GHz, so a 5 GHz-only network simply does not exist
  for it.

Next you will pick one of those networks and actually join it, which is where the
password — and the first real failure modes — appear.
