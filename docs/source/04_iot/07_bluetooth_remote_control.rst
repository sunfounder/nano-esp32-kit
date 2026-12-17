.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _bluetooth_remote_control:

07 Bluetooth Remote Control
===========================

*You will switch an LED from a phone app over Bluetooth, with no router and no Wi-Fi network
involved.*

**What is new here.** Every lesson so far used the network the router builds. Bluetooth is the
other way a phone and a board can talk: two radios, a few metres, no access point, no address to
type. The board announces a name and a set of values, and the phone writes into one of them.

**A shop-bought BLE device speaks the same dialogue.** A watch, a heart-rate strap, a
thermometer and a smart bulb all present a phone with one or more services, each holding
characteristics - the rows the app lists. The app that comes with the device is a BLE client; it
knows in advance which rows the device has and what each one is for. A generic BLE client does
not: you choose the row and the value yourself. This lesson uses a generic BLE client to show
the link.

.. list-table::
    :widths: 28 32 40
    :header-rows: 1

    *   - Device
        - What the phone shows
        - What happens in the link
    *   - heart-rate strap
        - a number that keeps changing
        - a characteristic marked **Notify**; each measurement is a notification
    *   - fitness band or watch
        - the battery percentage
        - a standard **Battery Level** characteristic, read or notified
    *   - thermometer
        - the temperature
        - a characteristic marked **Notify**; each new reading is a notification
    *   - smart bulb or earbud case
        - colour, brightness, a tap
        - the maker's **Writable** characteristic: one short value, as ``on`` is here

**A command is a value both sides agreed on.** A *word* here is just the short text one side
sends: ``on``, ``off`` and ``toggle`` from the phone, ``led on`` and ``led off`` back from the
board. This sketch answers them because you wrote both ends; a bulb answers its maker's
colour code and a watch button answers the maker's own value. The mechanism never changes -
advertise, connect, write a characteristic, be notified - only the words do. That is why a
generic app can find the device and read its layout, while a reader needs the documentation to
know what to send.

In this lesson, you will build:

* find the board in a phone app and write a command to it
* make the board discoverable, then let a phone write a word into it
* tell the difference between a Wi-Fi connection and a BLE link, and when each fits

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

Install **ArduinoBLE** from *Tools → Manage Libraries*. On the phone you need a generic BLE
explorer: *LightBlue* or *nRF Connect* - both exist for iOS and Android. No account is involved.
The steps below use LightBlue; nRF Connect has the same three controls under other names.

.. figure:: img/ble_lightblue.png
    :width: 80%
    :align: center

    *LightBlue* in the app store: a generic BLE explorer, free, no account.

**Wiring**

One LED on ``D2`` with a 220 ohm resistor to ``GND``. The radio is inside the module, so the
wiring is the same as any LED lesson.

.. image:: /img/wiring/wiring_led.png
    :width: 100%
    :align: center
    :alt: Breadboard with one LED, its 220 ohm resistor and the two jumper wires to D2 and GND

2. Code
-------

#. Open the sketch: **File > Open**, then
   ``04_iot/07_bluetooth_remote_control/07_bluetooth_remote_control.ino`` in the code you
   downloaded.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**. It prints ``advertising as NanoESP32-LED``:
   the board is waiting for a phone.
#. Switch Bluetooth on on the phone and open **LightBlue**.

   .. image:: img/ble_turn_on.png
       :width: 55%
       :align: center
       :alt: Android quick settings with Bluetooth highlighted, and the LightBlue app icon

#. On the **Scan** page find ``NanoESP32-LED`` and press **CONNECT**.

   .. image:: img/ble_scan_connect.png
       :width: 90%
       :align: center
       :alt: LightBlue scan list on the left; a connected device page on the right

   A connected device page shows one service and its characteristics. This picture is LightBlue on
   another board: yours is called ``NanoESP32-LED`` and lists one service with two
   characteristics - the row marked **Writable** and the row marked **Notify**. The long code above
   each row is a **UUID**, the identifier of that service or characteristic; the word under it -
   Writable or Notify - says how the row may be used.
#. Open the characteristic whose row says **Writable**. Change **Data format** to **UTF-8 String**,
   type ``on`` and press **WRITE**.

   .. image:: img/ble_write.png
       :width: 95%
       :align: center
       :alt: LightBlue characteristic page: data format menu, text field and WRITE button

   1 pick the format, 2 choose UTF-8 String, 3 type a word the sketch knows - ``on``, ``off`` or
   ``toggle`` - 4 press WRITE.

   .. note::

      The phone app looks a little different in every version, and on Android and on iOS.
      Whatever the screens say, the actions are always the same: find the characteristic whose
      row says **Writable**, set its **Data format** to **UTF-8 String**, type ``on``, ``off`` or
      ``toggle`` into the box, and press **WRITE**. Then watch the LED on the board - the Serial
      Monitor prints the same word it received. nRF Connect calls the same steps *Scan*, *Connect*
      and *Write*.
#. The LED comes on. The monitor prints ``Bluetooth command: on`` and ``LED is now on``. Write
   ``off`` and ``toggle`` the same way.
#. To let the board answer, go back and open the characteristic whose row says **Notify**. Choose
   **UTF-8 String** and press **SUBSCRIBE**.

   .. image:: img/ble_subscribe.png
       :width: 42%
       :align: center
       :alt: LightBlue: choosing UTF-8 String and the SUBSCRIBE button

   Every change now appears under **READ/INDICATED VALUES** as ``led on`` or ``led off``.

   .. image:: img/ble_notify.png
       :width: 60%
       :align: center
       :alt: A notification value arriving in LightBlue

   The value the board has just reported: ``led on``. When the LED goes out, the
   notification says ``led off``.

**Expected result**

.. code-block:: text

   Bluetooth Remote Control
   advertising as NanoESP32-LED
   connect with a BLE app, or type on / off / toggle here
   a phone connected: e8:9c:25:4a:0b:3d
   Bluetooth command: on
   LED is now on

In the phone app, scan for a device called ``NanoESP32-LED``, connect, and write one of the words
``on``, ``off`` or ``toggle`` to the characteristic whose row says **Writable**; the LED
follows and the monitor prints ``LED is now on``. The words can also be typed
into the Serial Monitor. When the phone goes away the monitor says ``the phone disconnected -
advertising again`` and the board starts waiting for the next one.

.. literalinclude:: ../_code/04_iot/07_bluetooth_remote_control/07_bluetooth_remote_control.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, D2 an output, LED off, print the title,
                           BLE.begin() -> failed: one line and stop
                           the short name, the device name, the advertised service,
                           two characteristics added, the service added, advertise()
   loop      ->  a phone connected? while it stays connected: a written command, or a serial line
                                   on / off / toggle changes the state, the pin and the report
               not connected: a serial line works the same way

**A BLE peripheral advertises a service.** The board does not wait for a connection: it broadcasts its
name and the service it offers, and a phone scans for it. Advertising is the Wi-Fi scanner seen
from the other side:

.. code-block:: cpp

   BLE.begin();
   BLE.setLocalName(DEVICE_NAME);
   BLE.setDeviceName(DEVICE_NAME);
   BLE.setAdvertisedService(ledService);
   ledService.addCharacteristic(rxCharacteristic);
   ledService.addCharacteristic(txCharacteristic);
   BLE.addService(ledService);
   BLE.advertise();

**A service holds characteristics.** The service is a container, and each characteristic is one
value inside it. Every container and every value has a **UUID** (universally unique identifier): a
long string chosen so that no other service or characteristic shares it. The pair of identifiers is
what the phone app shows you - a human-readable name is only a convenience. The two UUIDs used here
are the ones the "Nordic UART" service is known by, so any BLE app already understands the
layout:

.. code-block:: cpp

   BLEService ledService("6E400001-B5A3-F393-E0A9-E50E24DCCA9E");
   BLEStringCharacteristic rxCharacteristic("6E400002-B5A3-F393-E0A9-E50E24DCCA9E",
                                            BLEWrite | BLEWriteWithoutResponse, 20);
   BLEStringCharacteristic txCharacteristic("6E400003-B5A3-F393-E0A9-E50E24DCCA9E",
                                            BLERead | BLENotify, 20);

**Writing is the remote control.** The phone writes a word, and the board reacts. There is no
polling: the sketch checks ``written()`` while a phone is connected and reads the word only when it
has actually changed:

.. code-block:: cpp

   while (central.connected()) {
     if (rxCharacteristic.written()) {
       Serial.print("Bluetooth command: ");
       Serial.println(rxCharacteristic.value());
       handleCommand(rxCharacteristic.value());
     }
   }

**One handler, two keyboards.** The Serial Monitor calls the same ``handleCommand()``, so the words
behave identically whether they arrive over Bluetooth or over USB. That is also the fastest way to
test the sketch without a phone:

.. code-block:: cpp

   if (Serial.available() > 0) {
     handleCommand(Serial.readStringUntil('\n'));
   }

**The second characteristic reports back.** A phone that subscribes to the characteristic marked
**Notify** is notified whenever the state changes - the other direction of the same link. The
sketch only writes there when somebody is listening:

.. code-block:: cpp

   if (txCharacteristic.subscribed()) {
     txCharacteristic.writeValue(ledOn ? "led on" : "led off");
   }

**A link is not an account.** Anyone in radio range can connect and write, which is fine for a lamp
on your desk and unacceptable for a door lock. Adding pairing and bonding is a separate topic, and
the sketch deliberately keeps this one visible.

3. Experiment
-------------

**Vary one thing at a time.** Upload after each change and watch the LED:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``DEVICE_NAME`` ``NanoESP32-LED`` → ``my-lamp``
        - the name in the phone's scan list changes: that name is what makes it findable
    *   - type ``on`` then ``off`` in the Serial Monitor
        - the same two states, without a phone: one handler serves both keyboards
    *   - type ``blink``
        - ``unknown command - use on, off or toggle``: the code compares words, it does not guess
    *   - walk out of range while connected
        - the link drops and the LED keeps its last state - the board is not watching you

**Try it yourself.** No upload needed. Type the three words in the Serial Monitor and watch the LED:
they go through exactly the same handler as a phone's write. Then connect a phone and subscribe to
the characteristic marked **Notify**: the notification text is the same ``led on`` / ``led off`` the
monitor prints.

**Further exercise.** Add a fourth word, ``blink``, that makes the LED blink three times and then
reports the state it ended in. The handler can block for a second here - and the phone's write
waits for it, which is the first thing to notice about a link that one side drives.

4. Troubleshooting
------------------

**``could not start Bluetooth - check that ArduinoBLE is installed`` appears.**

* **Cause:** the **ArduinoBLE** library is not installed, or another BLE library from the board
  package was picked up instead.
* **Solution:** install ArduinoBLE from the Library Manager and make sure the sketch does not also
  include the core's own BLE library - both define ``BLEDevice``.

**The device does not appear in the phone's scan.**

* **Cause:** the sketch is not advertising, or the phone app has no permission for Bluetooth
  scanning.
* **Solution:** check that ``BLE.advertise()`` ran and that the monitor printed ``advertising as
  NanoESP32-LED``; grant the app the permissions it asks for.

**The app connects, but the characteristic cannot be written.**

* **Cause:** the phone is looking at the reporting characteristic, or the write characteristic is
  missing its ``BLEWrite`` property.
* **Solution:** write to the row marked **Writable**; the row marked **Notify** is read and notify
  only.

**The LED does not change when you press WRITE.**

* **Cause:** the **Data format** is still *Hex* - the app then sends bytes, not letters - or the
  write went to the characteristic marked **Notify**, which the sketch does not read.
* **Solution:** set the Data format to **UTF-8 String**, and write to the row marked **Writable**.

**Nothing appears under READ/INDICATED VALUES.**

* **Cause:** the characteristic marked **Notify** was opened but not subscribed, or the format is
  *Hex*.
* **Solution:** choose **UTF-8 String** and press **SUBSCRIBE**; the sketch reports the state only
  while a phone is subscribed.

**``unknown command - use on, off or toggle`` appears.**

* **Cause:** the word arrived with something else in it - a newline is trimmed, a stray space
  inside the word is not, and the comparison is exact.
* **Solution:** send just the word, whole and in lower case; ``handleCommand`` trims and lowers the
  text it is given.

5. Summary
----------

The phone talks to the board without a router in between:

* BLE advertises a service, and a service holds characteristics; the UUIDs are the addresses, the
  names are for humans
* a write is a remote command, and ``written()`` is how the sketch notices one
* the same handler serves Bluetooth and the Serial Monitor, which is how you test it
* BLE needs no router and no IP address, which makes it right for a local remote and wrong for
  anything that must be reachable from elsewhere
* the service-and-characteristic layout is what every Bluetooth accessory exposes; the vendor's
  app is a client like LightBlue, one that knows the vendor's UUIDs in advance

Next the chapter goes back online, but in the other direction: the board publishes its readings to
a message broker that anyone can subscribe to.
