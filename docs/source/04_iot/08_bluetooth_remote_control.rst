.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

08 Bluetooth Remote Control
===========================

*You will switch an LED from a phone app over Bluetooth, with no router and no Wi-Fi
network involved.*

In this lesson, you will build:

* find the board in a phone app and write one byte to it
* make the board discoverable, then let a phone write a value into it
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

Install **ArduinoBLE** from *Tools → Manage Libraries*. On the phone you need a generic
BLE explorer — *LightBlue* on iOS, *nRF Connect* on Android. No account is involved.

**Wiring**

One LED on ``D2`` with a 220 ohm resistor to ``GND``. The radio is inside the module, so
the wiring is the same as any LED lesson.

.. image:: /img/wiring/wiring_led.png
    :width: 100%
    :align: center
    :alt: Breadboard with one LED, its 220 ohm resistor and the two jumper wires to D2 and GND

2. Code
-------

Open the sketch of this lesson, ``04_iot/08_bluetooth_remote_control/08_bluetooth_remote_control.ino``,
and upload it.

**A BLE peripheral advertises a service.** The board does not wait for a connection: it
broadcasts its name and the service it offers, and a phone scans for it. Advertising is
the equivalent of the Wi-Fi scanner lesson, seen from the other side:

.. code:: cpp

   BLE.begin();
   BLE.setLocalName("NanoESP32");
   BLE.setAdvertisedService(ledService);
   ledService.addCharacteristic(ledCharacteristic);
   BLE.addService(ledService);
   BLE.advertise();

**A service holds characteristics.** The service is a container labelled by a UUID, and
each characteristic is one value inside it, with a UUID of its own. That pair of
identifiers is what the phone app shows you — a human-readable name is only a
convenience:

.. code:: cpp

   BLEService ledService("19B10000-E8F2-537E-4F6C-D104768A1214");
   BLEByteCharacteristic ledCharacteristic("19B10001-E8F2-537E-4F6C-D104768A1214",
                                            BLERead | BLEWrite);

**Writing is the remote control.** The phone writes a byte, and the board reacts. There
is no polling: the sketch checks ``written()`` in the loop and reads the new value only
when it has actually changed:

.. code:: cpp

   if (ledCharacteristic.written()) {
     digitalWrite(LED_PIN, ledCharacteristic.value() ? HIGH : LOW);
   }

**A link is not an account.** Anyone in radio range can connect and write, which is fine
for a lamp on your desk and unacceptable for a door lock. Adding pairing and bonding is a
separate topic, and the sketch deliberately keeps this one visible.

.. literalinclude:: ../_code/04_iot/08_bluetooth_remote_control/08_bluetooth_remote_control.ino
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
    *   - note the device name and connect from your phone
        - the board appears by name: that name is what makes it findable
    *   - send ``led on`` then ``led off``
        - the LED follows each message, one at a time
    *   - send a word the sketch does not know
        - nothing happens: the code compares strings, it does not guess
    *   - walk out of range while connected
        - the link drops and the LED keeps its last state - the board is not watching you


.. list-table::
    :widths: 40 60
    :header-rows: 1

    *   - Try this
        - What to watch for
    *   - scan with the phone app
        - a device named in the sketch appears; the name is chosen by ``setLocalName``
    *   - open it and write ``01`` to the characteristic
        - the LED comes on; write ``00`` and it goes off
    *   - walk out of range
        - the phone reports a disconnect, and the sketch notices within a second
    *   - switch the Wi-Fi router off
        - nothing changes: this lesson never used it, which is the point of BLE

**Challenge.** Add a second characteristic that the board *notifies* — the phone
subscribes and shows the value live, without asking. That is how a BLE sensor reports,
and it is the counterpart of the write you just used.

4. Troubleshooting
------------------

**The device does not appear in the phone's scan.**
 * *Cause:* the sketch is not advertising, or the phone needs location permission for
   BLE scanning on Android.
 * *Solution:* check ``BLE.advertise()`` ran, and grant the app the location permission
   it asks for.

**The app connects, but the characteristic cannot be written.**
 * *Cause:* the characteristic was created without the ``BLEWrite`` property.
 * *Solution:* declare it with ``BLERead | BLEWrite`` — the properties are what the phone
   is allowed to do.

**The LED reacts only after a few seconds.**
 * *Cause:* a long ``delay()`` in the loop delays the ``written()`` check.
 * *Solution:* keep the loop short; BLE events are processed when the loop comes around.

5. Summary
----------

* BLE advertises a service, and a service holds characteristics; the UUIDs are the
  addresses, the names are for humans.
* A write is a remote command, and ``written()`` is how the sketch notices one.
* BLE needs no router and no IP address, which makes it the right tool for a local
  remote — and the wrong one for anything that must be reachable from elsewhere.

Next the chapter goes back online, but in the other direction: the board publishes its
readings to a message broker that anyone can subscribe to.
