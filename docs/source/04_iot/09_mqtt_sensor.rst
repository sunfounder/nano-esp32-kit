.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

09 MQTT Sensor
==============

*You will send a light reading from the board to a public server, and watch it arrive
in a client on your laptop.*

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

Install **PubSubClient** (Nick O'Leary) from *Tools → Manage Libraries*. It is a small
MQTT client; the broker is somebody else's computer. No account is needed for the public
broker used here.

**Wiring**

A phototransistor from ``3V3`` to ``A2``: the **short** leg is the collector and goes to
``3V3``, the **long** leg goes to ``A2`` and to a **5.1 kohm** resistor whose other end
reaches ``GND``. The voltage at that junction is what the sketch publishes.

.. image:: /img/wiring/wiring_realtime_chart.png
    :width: 100%
    :align: center
    :alt: Phototransistor on the breadboard: short leg to 3V3, long leg to A2 and through the 5.1 kohm resistor to GND

2. Code
-------

Open the sketch of this lesson, ``04_iot/09_mqtt_sensor/09_mqtt_sensor.ino``, and
upload it.

**Three words, one picture.** A **broker** is a post office. A **topic** is the address
written on the envelope. **Publish** means dropping the envelope in the slot; the board
never learns who picks it up, or whether anybody does:

.. code:: cpp

   mqtt.publish(topic, message);

**The topic is a path, not a channel.** Topics are slash-separated strings, and they are
hierarchical by convention only: ``home/kitchen/temperature`` is a name, not a
filesystem. A subscriber can ask for the exact name, or for a wildcard that matches a
whole branch — which is why the spelling matters and the structure is worth planning:

.. code:: cpp

   const char *TOPIC = "sunfounder/kit/reading";

**Connecting is the only handshake.** The client connects to the broker over plain TCP on
port 1883, says hello, and then publishes. There is no request for each message, which is
exactly why MQTT is cheap enough for a small board:

.. code:: cpp

   mqtt.setServer(BROKER, 1883);
   mqtt.connect(clientId);

**Fire and forget has a price.** Quality of service 0 means the broker keeps no copy: if
the message is lost, it is lost, and nobody tells you. That is fine for a reading that is
replaced every few seconds, and unacceptable for a command that must not be dropped.

**A public broker is a public room.** Anyone who guesses the topic can read what you
publish, and anyone can publish into it. Keep the topic unguessable, publish nothing
private, and never use a public broker for a real device.

.. literalinclude:: ../_code/04_iot/09_mqtt_sensor/09_mqtt_sensor.ino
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
    *   - open a public MQTT client and subscribe to the topic
        - you see the readings arrive, one message per publish
    *   - print a second reading without a subscriber
        - nothing changes: publishing does not need an audience
    *   - change ``MQTT_PREFIX`` to a unique name
        - the topic changes, so other clients no longer see it
    *   - two boards with the same prefix
        - their readings mix in one topic: a topic is a name, not a channel per device


.. list-table::
    :widths: 40 60
    :header-rows: 1

    *   - Try this
        - What to watch for
    *   - subscribe to the topic with an MQTT client on your laptop
        - the readings appear in the client, seconds after you shade the sensor
    *   - open a second client and subscribe to the same topic
        - both receive every message; the board never knew there were two
    *   - cover the sensor with your hand
        - the sketch reconnects; messages sent during the gap are simply gone
    *   - publish to the same topic from your laptop
        - the board does not react, because it only publishes — the next lesson changes
          that

**Challenge.** Publish a retained message once at startup, so a subscriber that connects
later immediately receives the last known value. It is one extra argument on
``publish``, and it changes what "the current reading" means.

4. Troubleshooting
------------------

**The sketch never connects to the broker.**
 * *Cause:* the Wi-Fi link is down, or the broker name is wrong, or port 1883 is blocked.
 * *Solution:* confirm the previous lesson connects, then try another public broker; some
   school networks block outgoing TCP except HTTP and HTTPS.

**A client subscribes but nothing arrives.**
 * *Cause:* the topic in the client does not match, character for character, or the
   publish happens only every few seconds and you are looking at the wrong moment.
 * *Solution:* copy the topic from the Serial Monitor, and subscribe with the exact same
   string, including case.

**Messages arrive, then stop after a while.**
 * *Cause:* the connection dropped and the sketch did not reconnect, or the broker closed
   it for inactivity.
 * *Solution:* check ``mqtt.connected()`` in the loop and reconnect; public brokers drop
   idle clients.

5. Summary
----------

* Broker, topic, publish: the sender never addresses the reader.
* Topics are names with a structure, and the structure is your design decision.
* QoS 0 is cheap and lossy — right for readings, wrong for commands.

Next the board also subscribes, and the same link starts working in both directions: a
topic becomes a switch.
