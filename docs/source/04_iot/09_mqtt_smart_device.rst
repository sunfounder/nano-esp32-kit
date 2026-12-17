.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _mqtt_smart_device:

09 MQTT Smart Device
====================

*You will turn the LED on and off by sending a message from your laptop, and the board will send
its new state back.*

**What is new here.** The previous lesson was one-way: the board published and never heard
anything. This one subscribes as well, so the same link becomes a control path: one topic carries
the command in, another carries the state out. And it adds the two details that separate a demo
from a device: the state is published *retained*, and the broker publishes a last will for the
board if it disappears. Devices you control from a phone use the same pair of topics:

.. list-table::
    :widths: 20 40 40
    :header-rows: 1

    *   - Device
        - The command topic, for instance
        - The state topic
    *   - smart plug
        - ``home/plug/cmd`` gets ``on``
        - ``home/plug/state`` answers ``on``
    *   - wall thermostat
        - ``home/heating/cmd`` gets ``21``
        - ``home/heating/state`` answers ``heating``
    *   - garage door
        - ``garage/door/cmd`` gets ``open``
        - ``garage/door/state`` answers ``opening``
    *   - this board
        - ``SunFounder MQTT Test/cmd`` gets ``on``, ``off`` or ``toggle``
        - ``SunFounder MQTT Test/state`` answers ``on`` or ``off``, and ``offline`` if the board
          disappears

**The command topic changes something; the state topic reports it.** Keeping them apart is what
makes a device honest to talk to: a reader can follow the state without touching the command
topic, and the device's own report cannot be mistaken for an order. The state is published
retained, so a client that connects later still sees the last value; if the board disappears,
the broker publishes ``offline`` for it.

**One command, many devices - and many hands on the command.** Nothing here assumes one board and
one phone. If five boards subscribe to the same command topic, one **Publish** switches them all
at once - a row of shelf lights, a floor of identical lamps. If three doorbells publish to
``frontdoor/bell``, one subscriber sees all three. The broker does not care how many
clients stand on either side, and it does not tell the board who sent the message.

In this lesson, you will build:

* subscribe to a topic and handle messages as they arrive
* explain why the client's ``loop()`` is the delivery mechanism, not a formality
* treat a payload as bytes, and decide who is allowed to publish
* make the state understandable to a subscriber that connects late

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

The same **PubSubClient** library as the previous lesson, and the same public broker,
``mqtt-dashboard.com``. On the laptop, the same HiveMQ page in a browser, nothing to install.

**Wiring**

One LED on ``D2`` with a 220 ohm resistor to ``GND``. The phototransistor from the previous
lesson can stay on ``A2`` - publishing and subscribing are independent of the circuit.

.. image:: /img/wiring/wiring_led.png
    :width: 100%
    :align: center
    :alt: Breadboard with one LED, its 220 ohm resistor and the two jumper wires to D2 and GND

2. Code
-------

.. note::

   **This example uses two topics, in opposite directions.**

   * ``SunFounder MQTT Test/cmd`` - the board subscribes to it; you publish ``on``, ``off`` or
     ``toggle`` here.
   * ``SunFounder MQTT Test/state`` - the board publishes to it; you subscribe here to see the
     state.

   The two names are built from the sketch's ``PREFIX`` - ``PREFIX`` plus ``/cmd`` and ``PREFIX`` plus
   ``/state`` - so changing the prefix changes both. The **Subscriptions** field takes the state
   topic, because that is where the board reports; the **Publish** field takes ``/cmd``, because
   that is where the board listens. Fill them the other way round and the board never hears a
   command; subscribe on the topic you publish on and the only message you read is your own.

#. Open the sketch: **File > Open**, then ``04_iot/09_mqtt_smart_device/09_mqtt_smart_device.ino``
   in the code you downloaded.
#. Edit ``WIFI_SSID`` and ``WIFI_PASS`` at the top, and change ``PREFIX`` to a name of your
   own if you like. The two topics are that prefix plus ``/cmd`` and ``/state``.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**. It should print ``Wi-Fi ok`` and then
   ``MQTT connected``: the board is now subscribed to ``.../cmd`` and has published its
   state to ``.../state``.
#. In the browser, open `the HiveMQ WebSocket client
   <https://www.hivemq.com/demos/websocket-client/>`_. The **Host** field is already
   ``mqtt-dashboard.com``; press **Connect**.
#. On the **Subscriptions** panel, press **Add New Topic Subscription**, type
   ``SunFounder MQTT Test/state`` and press **Subscribe**. The current state appears at once -
   ``off`` or ``on`` - because the board published it retained when it connected.
#. Open the **Publish** panel when you want to send a command:

   * **Topic**: ``SunFounder MQTT Test/cmd``
   * **Message**: ``on``, ``off`` or ``toggle``
   * leave **Retain** unchecked - a retained command would be sent to the board again the next
     time it connects
   * press **Publish**.

**Expected result**

.. code-block:: text

   MQTT Smart Device
   connecting to Wi-Fi........
   Wi-Fi ok
   MQTT connected
   command on -> on
   command banana -> unknown command: banana

and in the browser, under the subscribed state topic:

.. code-block:: text

   SunFounder MQTT Test/state    on

With the page open, this is what happens, in order:

#. The moment you press **Subscribe** on ``.../state``: the state the board published as it
   connected arrives - ``off``.
#. **Publish** ``on`` on ``.../cmd``: the LED on ``D2`` lights, the monitor prints
   ``command on -> on``, and the message ``on`` appears under the state topic.
#. Send ``off``: the LED goes out, the monitor prints ``command off -> off``, the state
   says ``off``.
#. Send ``toggle``: the LED flips and the monitor prints ``command toggle -> on``
   (or ``command toggle -> off``).
#. Send ``banana``: the monitor prints ``unknown command: banana``, the LED stays as
   it was and no new state is published.
#. Send anything on ``.../state``: nothing happens - the board subscribes to ``.../cmd``
   only.
#. Pull the power with the browser still open: the broker publishes ``offline`` on ``.../state``.
   Power the board again: the state it publishes replaces ``offline``.

The state is published retained, so a subscription added later shows the current state at once,
before any command is sent. The prefix belongs to whoever edits the sketch, so the topic above is
only the one it ships with.

.. literalinclude:: ../_code/04_iot/09_mqtt_smart_device/09_mqtt_smart_device.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, print the title,
                           D2 an output, LED at its off state,
                           the command topic, the state topic and the client id from PREFIX,
                           join the network; mqtt.setServer(); mqtt.setCallback(onMqttMessage)
                           connect: subscribe to the command topic and publish the state
   loop      ->  Wi-Fi lost? join again;  broker lost? connect again (which subscribes again)
             ->  mqtt.loop(): the keep-alive and the delivery of the callback
             ->  wait 20 ms

**Two topics, one device.** The commands arrive on one topic and the state leaves on another. The
prefix is the only thing to edit:

.. code-block:: cpp

   topicCmd   = String(PREFIX) + "/cmd";
   topicState = String(PREFIX) + "/state";
   clientId   = "nanoesp32-" + String((uint32_t)ESP.getEfuseMac(), HEX);

**Subscribing registers a function.** The client is told which topic to watch and which function
to call when something arrives - and the subscription happens after ``connect()`` succeeds, so a
reconnect subscribes again:

.. code-block:: cpp

   mqtt.setCallback(onMqttMessage);
   // inside connectMqtt(), after mqtt.connect(...) returned true:
   mqtt.subscribe(topicCmd.c_str());
   publishState();

**The callback receives bytes, not text.** A payload has a length and no terminator, so copying it
into a buffer and adding a zero is the safe way to use it as a string. This is the detail that
separates a working sketch from one that crashes on a long message:

.. code-block:: cpp

   void onMqttMessage(char *topic, byte *payload, unsigned int length) {
     char text[16];
     if (length >= sizeof(text)) {
       length = sizeof(text) - 1;
     }
     memcpy(text, payload, length);
     text[length] = '\0';

**The callback decides.** Three words are understood and anything else is reported and dropped -
the board never guesses what a message meant:

.. code-block:: cpp

   if (!strcmp(text, "on")) {
     deviceOn = true;
   } else if (!strcmp(text, "off")) {
     deviceOn = false;
   } else if (!strcmp(text, "toggle")) {
     deviceOn = !deviceOn;
   } else {
     Serial.printf("unknown command: %s\n", text);
     return;
   }

**Nothing is delivered until** ``mqtt.loop()`` **runs.** The library needs that call to read the
socket, keep the connection alive and dispatch callbacks. A sketch that publishes perfectly but
never receives is almost always missing it:

.. code-block:: cpp

   mqtt.loop();               // without this no message is ever delivered

**A state a latecomer can read.** The state is published with the retain flag, and the connection
carries a last will: if the board disappears, the broker itself publishes ``offline``:

.. code-block:: cpp

   mqtt.publish(topicState.c_str(), deviceOn ? "on" : "off", true);
   // and in connectMqtt():
   if (mqtt.connect(clientId.c_str(), nullptr, nullptr,
                    topicState.c_str(), 1, true, "offline")) {

**Anyone who can publish is a remote control.** There is no authentication on a public broker, and
the command topic is a name somebody could guess. For a desk lamp that is acceptable; for anything
that matters, put a secret in the topic, or use a private broker with credentials - and never
treat a topic name as a password.

.. note::

   The sketch ships with ``PREFIX`` as ``SunFounder MQTT Test``. Change it: on a public
   broker the topic is the only thing standing between your lamp and anybody else's client.

3. Experiment
-------------

**Vary one thing at a time.** Upload after each change and watch the LED, the monitor and the
laptop client:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - publish ``on`` from a laptop client
        - the LED comes on, the monitor prints ``command on -> on``, the client receives ``on`` on
          the state topic
    *   - publish ``banana``
        - ``unknown command: banana`` - an unknown command is reported, not fatal
    *   - publish ``off`` twice
        - the second is harmless: the action is idempotent
    *   - publish to the state topic instead of the command topic
        - the LED does not change - that is the point of two topics

**Try it yourself.** No upload needed. Add a subscription to the state topic *after* the board has
published: the retained message appears at once, without the board doing anything. Then reset the
board while the page is still watching: the broker publishes the last will ``offline`` on the
state topic.

**Further exercise.** Make the board publish its state only when it changes instead of after every
command. Then remove the retain flag and compare: without it, a client that connects later has to
ask before it knows anything.

4. Troubleshooting
------------------

**The board publishes but never reacts to commands.**

* **Cause:** ``mqtt.loop()`` is missing from the loop, or the subscription happened before the
  connection was established.
* **Solution:** subscribe after ``connect()`` succeeds, and call ``mqtt.loop()`` on every pass.

**Commands work once, then stop.**

* **Cause:** the connection dropped, and reconnecting happened without subscribing again.
* **Solution:** re-subscribe inside the reconnect path, not only in ``setup()``.

**The board reacts to its own state messages.**

* **Cause:** publishing and subscribing use the same topic.
* **Solution:** separate the state topic from the command topic, as the sketch does.

**A fresh client sees nothing until the next command.**

* **Cause:** the state was published without the retain flag, or with a different topic.
* **Solution:** keep the ``true`` argument of ``publish``, and subscribe to the state
  topic (``SunFounder MQTT Test/state``), not the command topic.

5. Summary
----------

The board is now both a sensor and a device on the same broker:

* subscribing binds a topic to a function, and ``mqtt.loop()`` is what delivers the call
* payloads are bytes with a length: copy, terminate, then parse
* a retained state and a last will make the device legible to a subscriber that arrives late
* anyone who can publish to a command topic can drive the device - design the topics and the broker
  accordingly

This closes the networking lessons. The board can fetch, serve, publish and subscribe. Next it
gets a dashboard of its own in the cloud, and then the camera gives it something much richer to
send.
