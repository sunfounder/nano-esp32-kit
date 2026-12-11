.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

10 MQTT Smart Device
====================

*You will turn the LED on and off by sending a message from your laptop, and the board
will send its new state back.*

In this lesson, you will build:

* subscribe to a topic and handle messages as they arrive
* explain why the client's ``loop()`` is the delivery mechanism, not a formality
* treat a payload as bytes, and decide who is allowed to publish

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

The same **PubSubClient** library as the previous lesson, and the same public broker.

**Wiring**

One LED on ``D2`` with a 220 ohm resistor to ``GND``. The value from the previous lesson
can stay on ``A2`` — publishing and subscribing are independent of the circuit.

.. image:: /img/wiring/wiring_led.png
    :width: 100%
    :align: center
    :alt: Breadboard with one LED, its 220 ohm resistor and the two jumper wires to D2 and GND

2. Code
-------

Open the sketch of this lesson, ``04_iot/10_mqtt_smart_device/10_mqtt_smart_device.ino``,
and upload it.

**Subscribing registers a function.** The client is told which topic to watch and which
function to call when something arrives. After that the sketch does not poll for
messages; the library delivers them:

.. code:: cpp

   mqtt.subscribe(COMMAND_TOPIC);
   mqtt.setCallback(onCommand);

**The callback receives bytes, not text.** A payload has a length and no terminator, so
copying it into a buffer and adding a zero is the safe way to use it as a string. This is
the detail that separates a working sketch from one that crashes on a long message:

.. code:: cpp

   void onCommand(const char *topic, byte *payload, unsigned int length) {
     char text[32];
     if (length >= sizeof(text)) length = sizeof(text) - 1;
     memcpy(text, payload, length);
     text[length] = '\0';
   }

**Nothing is delivered until** ``mqtt.loop()`` **runs.** The library needs that call to
read the socket, keep the connection alive and dispatch callbacks. A sketch that
publishes perfectly but never receives is almost always missing it:

.. code:: cpp

   mqtt.loop();          // in the main loop, on every pass

**Anyone who can publish is a remote control.** There is no authentication on a public
broker, and the command topic is a name somebody could guess. For a desk lamp that is
acceptable; for anything that matters, put a secret in the topic, or use a private broker
with credentials — and never treat a topic name as a password.

**One device, two directions.** The same client publishes its state and subscribes to its
commands. Keeping the two topics separate is what prevents a device from reacting to its
own reports:

.. code:: cpp

   const char *STATE_TOPIC   = "sunfounder/kit/led/state";
   const char *COMMAND_TOPIC = "sunfounder/kit/led/set";

.. literalinclude:: ../_code/04_iot/10_mqtt_smart_device/10_mqtt_smart_device.ino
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
    *   - publish ``on`` from another client
        - the LED changes with nothing on the Serial Monitor - it was told, not polled
    *   - publish before the board connects
        - the message is lost: this subscription only hears what arrives while it listens
    *   - send ``off`` twice
        - the second is harmless: the action is idempotent
    *   - watch the Serial Monitor on connect
        - it prints the subscription, which is the only proof it is listening


.. list-table::
    :widths: 40 60
    :header-rows: 1

    *   - Try this
        - What to watch for
    *   - publish ``on`` to the command topic from a laptop
        - the LED comes on, and the board publishes its new state
    *   - publish ``banana``
        - nothing happens, and the sketch says so: unknown commands are not errors
    *   - publish to the state topic instead
        - the LED does not change — that is the point of two topics
    *   - comment out ``mqtt.loop()`` and upload again
        - publishing still works, receiving stops completely

**Challenge.** Make the board publish its state only when it changes, and add a
``retained`` flag so a fresh subscriber learns the current state immediately. That pair —
change-only plus retained — is how real device topics are built.

4. Troubleshooting
------------------

**The board publishes but never reacts to commands.**
 * *Cause:* ``mqtt.loop()`` is missing from the main loop, or the subscription happened
   before the connection was established.
 * *Solution:* subscribe after ``connect()`` succeeds, and call ``mqtt.loop()`` on every
   pass.

**Commands work once, then stop.**
 * *Cause:* the connection dropped, and reconnecting happened without subscribing again.
 * *Solution:* re-subscribe inside the reconnect path, not only in ``setup()``.

**The board reacts to its own state messages.**
 * *Cause:* publishing and subscribing use the same topic.
 * *Solution:* separate the state topic from the command topic, as the sketch does.

5. Summary
----------

* Subscribing binds a topic to a function, and ``loop()`` is what delivers the call.
* Payloads are bytes with a length: copy, terminate, then parse.
* Anyone who can publish to a command topic can drive the device — design the topics and
   the broker accordingly.

This closes the networking chapter. The board can now fetch, serve, publish and
subscribe. Next the camera chapter will give it something much richer to send.
