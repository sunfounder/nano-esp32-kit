.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _mqtt_sensor:

08 MQTT Sensor
==============

*You will send a light reading from the board to a public server, and watch it arrive in a client
on your laptop.*

**What is new here.** Every connection so far was between two machines that knew each other: a
server answered the board, or a phone opened the board's page. MQTT puts a third party in the
middle - a **broker** - and after that the sender and the reader never meet. The board publishes
a reading to a **topic**; whoever subscribes to that topic receives it. It is the way a great
many of the sensors around us already report to their owners:

.. list-table::
    :widths: 24 42 34
    :header-rows: 1

    *   - Device
        - Its topic, for instance
        - What the message says
    *   - weather station
        - ``weather/garden/temperature``
        - ``21.4``
    *   - greenhouse sensor
        - ``greenhouse/2/humidity``
        - ``62``
    *   - smart meter
        - ``home/meter/power``
        - ``2400 W``
    *   - doorbell
        - ``frontdoor/bell``
        - ``pressed``
    *   - this board
        - ``SunFounder MQTT Test/light``
        - ``light=1234``

**One reading, many readers.** The board publishes and goes on: it never learns who subscribed,
or whether anybody did. Every client that asks for the topic receives the same copy, and a
client that connects tomorrow receives tomorrow's readings. The broker is the only address
either side needs.

In this lesson, you will build:

* publish one reading to a topic and receive it on a laptop
* send a reading to a public broker and watch it arrive somewhere else
* disconnect on purpose and confirm nothing resends the lost message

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
    *   - :ref:`cpn_phototransistor`
        - \-
    *   - :ref:`cpn_resistor`
        - \-

**Software Requirements**

Install **PubSubClient** (Nick O'Leary) from *Tools → Manage Libraries*. It is a small MQTT
client; the broker is somebody else's computer. The sketch talks to ``mqtt-dashboard.com``, a free public broker, so
no account is needed.

On the laptop, nothing to install: the HiveMQ WebSocket client runs in a browser page and
talks to the same broker. Open `the HiveMQ WebSocket client
<https://www.hivemq.com/demos/websocket-client/>`_ and do three things.

#. In the **Connection** panel the page has already put ``mqtt-dashboard.com`` in **Host** -
   the same public broker the sketch uses. Press **Connect**, and leave **Port** and **SSL** as
   the page has them. If your **Host** shows a different name, type the one above into it: the
   phone and the board only meet when both are on the same broker.

   .. image:: img/hivemq_connect.png
       :width: 100%
       :align: center
       :alt: The HiveMQ client's Connection panel, with the Connect button highlighted

#. Open **Subscriptions** and press **Add New Topic Subscription**.

   .. image:: img/hivemq_subscribe.png
       :width: 100%
       :align: center
       :alt: The Subscriptions panel, with Add New Topic Subscription highlighted

#. Type the topic the sketch publishes to and press **Subscribe**. It is the sketch's ``PREFIX``
   followed by ``/light`` - with the prefix as it ships, ``SunFounder MQTT Test/light``, which is
   what the picture shows. On a public broker the topic has to be one nobody else picked, and
   it is case-sensitive.

   .. image:: img/hivemq_topic.png
       :width: 100%
       :align: center
       :alt: The subscribe dialog, with the Topic field and the Subscribe button highlighted

**Wiring**

A phototransistor from ``3V3`` to ``A2``: the **short** leg is the collector and goes to ``3V3``,
the **long** leg goes to ``A2`` and to a **5.1 kohm** resistor whose other end reaches ``GND``. The
voltage at that junction is what the sketch publishes.

.. image:: /img/wiring/wiring_realtime_chart.png
    :width: 100%
    :align: center
    :alt: Phototransistor on the breadboard: short leg to 3V3, long leg to A2 and through the 5.1 kohm resistor to GND

2. Code
-------

#. Open the sketch: **File > Open**, then ``04_iot/08_mqtt_sensor/08_mqtt_sensor.ino`` in the code
   you downloaded.
#. Edit ``WIFI_SSID`` and ``WIFI_PASS`` at the top, and change ``PREFIX`` to a name of your
   own if you like - the topic is that prefix plus ``/light``.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**, and the browser page subscribed to the topic
   as the Software Requirements section describes.

**Expected result**

.. code-block:: text

   MQTT Sensor
   connecting to Wi-Fi........
   Wi-Fi ok
   broker mqtt-dashboard.com ... connected
   SunFounder MQTT Test/light <- light=1234
   SunFounder MQTT Test/light <- light=1255

The monitor prints one line every five seconds, and the same reading appears in the browser
page under the subscribed topic at the same moment:

.. code-block:: text

   SunFounder MQTT Test/light    light=1234
   SunFounder MQTT Test/light    light=1255

The raw readings belong to your room, so the numbers above are illustrative. ``broker ... failed, state -2`` means the broker never answered: check the network
and that the browser's **Host** is the same broker the sketch uses, before changing any code.

.. literalinclude:: ../_code/04_iot/08_mqtt_sensor/08_mqtt_sensor.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, print the title,
                           build the topic from PREFIX, join the network,
                           mqtt.setServer(), connect to the broker
   loop      ->  Wi-Fi lost? join again;  broker lost? connect again
             ->  mqtt.loop(): the keep-alive and the incoming bookkeeping
             ->  every 5 s: read A2, build "light=<number>", publish it, print the line

**Three words, one picture.** A **broker** is a post office. A **topic** is the address written on
the envelope. **Publish** means dropping the envelope in the slot; the board never learns who picks
it up, or whether anybody does:

.. code-block:: cpp

   String reading = "light=";
   reading += analogRead(LIGHT_PIN);
   mqtt.publish(topic.c_str(), reading.c_str());

**The topic is a path, not a channel.** Topics are slash-separated strings, hierarchical by
convention only: ``home/kitchen/temperature`` is a name, not a filesystem. The sketch builds its
topic once from one prefix, which is also the one setting you should change: a public broker is a
public room:

.. code-block:: cpp

   #define PREFIX "SunFounder MQTT Test"
   topic = String(PREFIX) + "/light";

**Connecting is the only handshake.** The client connects to the broker over plain TCP on port
1883, says hello, and then publishes. There is no request per message, which is exactly why MQTT is
cheap enough for a small board. The client id is derived from the chip, so two boards do not
collide:

.. code-block:: cpp

   String id = "nanoesp32-" + String((uint32_t)ESP.getEfuseMac(), HEX);
   if (mqtt.connect(id.c_str())) {
     Serial.println("connected");
   }

**The loop keeps the link alive.** ``mqtt.loop()`` has to run often: it sends the keep-alive that
stops the broker from dropping an idle client, and it is also where an incoming message would be
handled - in this lesson there are none yet:

.. code-block:: cpp

   if (!mqtt.connected()) {
     connectMqtt();
   }
   mqtt.loop();

**Fire and forget has a price.** Quality of service 0 means the broker keeps no copy: if the
message is lost, it is lost, and nobody tells you. That is fine for a reading that is replaced every
few seconds, and unacceptable for a command that must not be dropped.

**A public broker is a public room.** Anyone who guesses the topic can read what you publish, and
anyone can publish into it. Keep the topic unguessable, publish nothing private, and never use a
public broker for a real device.

3. Experiment
-------------

**Vary one thing at a time.** Upload after each change and watch both the monitor and the client:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``PREFIX`` → your own name
        - the topic changes with it, and only a client subscribed to the new name sees anything
    *   - ``PUBLISH_PERIOD`` ``5000`` → ``1000``
        - a line every second in both places: the broker does not need a pause
    *   - publish from the laptop into the same topic
        - the board does not react: it only publishes - the next lesson adds the other direction
    *   - commit with ``PREFIX`` left as it ships
        - anyone can read your readings: a public topic is a name, not a secret

**Try it yourself.** No upload needed. Open the same page in a second browser tab and subscribe
to the same topic: both tabs receive every message, and the board never knew there were two. Then
cover the sensor with your hand: the next line's number drops in both tabs at once.

**Further exercise.** Publish a retained message once at startup, so a subscriber that connects
later immediately receives the last known value. It is one extra argument on ``publish``, and it
changes what "the current reading" means.

4. Troubleshooting
------------------

**``broker ... failed, state -2`` appears.**

* **Cause:** the broker name is wrong, or outgoing TCP on port 1883 is blocked.
* **Solution:** check that the Wi-Fi line above it says ``Wi-Fi ok``; then try another public
  broker. Some school networks block everything except HTTP and HTTPS.

**``no Wi-Fi - check the name, the password, the 2.4 GHz band`` appears.**

* **Cause:** the two credentials are still the placeholders, or the network is 5 GHz only.
* **Solution:** edit both constants and use a 2.4 GHz network.

**The browser client receives nothing.**

* **Cause:** the topic does not match, character for character, or the page is connected to a
  different broker, or the sketch never connected.
* **Solution:** copy the topic from the Serial Monitor, including case; check the page's **Host**
  is ``mqtt-dashboard.com``; and confirm the monitor shows ``connected``.

5. Summary
----------

The board publishes, and the reader is somebody it will never meet:

* broker, topic, publish: the sender never addresses the reader
* topics are names with a structure, and the structure is your design decision
* QoS 0 is cheap and lossy - right for readings, wrong for commands

Next the board also subscribes, and the same link starts working in both directions: a topic
becomes a switch.
