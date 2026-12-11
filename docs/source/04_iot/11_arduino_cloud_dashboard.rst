.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

11 Arduino Cloud Dashboard
==========================

*You will connect the board to Arduino Cloud and watch a value you read on the board
appear in a dashboard in your browser.*

In this lesson, you will build:

* describe the three pieces of Arduino Cloud: thing, variable, dashboard
* give the board its device credentials and see it appear online
* declare a variable and watch a dashboard widget follow it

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

Install **ArduinoIoTCloud** and **Arduino_ConnectionHandler** from the Library Manager.
You also need a free Arduino Cloud account — this is the second lesson in the book that
needs one.

**Creating the thing**

The web interface is revised from time to time, so follow the current official steps; the
three objects to create are always the same:

#. create a **Thing** and choose *Arduino Nano ESP32* as the board
#. add a **variable** — a name such as ``light``, type ``int``, permission
   *Read Only* for a sensor
#. open *Configure* and copy the **device ID** and **secret key**; they belong in the
   sketch, together with your Wi-Fi name and password
#. add a **dashboard** and put a widget on it, bound to ``light``

**Wiring**

A phototransistor from ``3V3`` to ``A2``: the **short** leg is the collector and goes
to ``3V3``, the **long** leg goes to ``A2`` and to a **5.1 kohm** resistor whose other
end reaches ``GND``.
A red LED on ``D2``, with its 220 ohm resistor, shows a value the dashboard can
switch — the cloud variable is read and written, like the last lesson's topic.

.. image:: /img/wiring/wiring_cloud_dashboard.png
    :width: 100%
    :align: center
    :alt: Breadboard with a phototransistor on A2 through its 5.1 kohm resistor to GND, and a red LED on D2 with its 220 ohm resistor

2. Code
-------

Open the sketch of this lesson, ``04_iot/11_arduino_cloud_dashboard/11_arduino_cloud_dashboard.ino``,
and upload it.

**A cloud variable is a declared pair.** The sketch describes the value once — name, type,
direction — and the cloud service keeps a copy. That declaration is what the dashboard
widgets bind to, which is why the variable name matters more here than anywhere else:

.. code:: cpp

   ArduinoCloud.addProperty(light, Permission::Read).publishOnChange(20);

**The connection is managed for you.** Unlike the previous lessons, the board does not
open sockets by hand. The connection handler keeps a TLS link alive, reconnects after a
drop, and hands the cloud object a channel when it is ready:

.. code:: cpp

   ArduinoCloud.begin(ArduinoIoTPreferredConnection);
   ArduinoCloud.update();           // in loop()

**Push, not poll.** ``cloud.update()`` sends whatever changed since the last call, so the
dashboard follows without any request from the browser. That is the difference from the
web server lesson: there the browser asked, here the board tells:

.. code:: cpp

   light = analogRead(A2);
   ArduinoCloud.update();

**The cloud is not your server.** You do not get a hostname and you cannot serve files.
What you get is a synchronised variable and a dashboard. If you need a page of your own,
the previous lessons are the tool; if you need a glance from anywhere in the world, this
is.

.. literalinclude:: ../_code/04_iot/11_arduino_cloud_dashboard/11_arduino_cloud_dashboard.ino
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
    *   - open the Cloud dashboard and move the slider
        - the LED changes: the slider writes a value the board reads
    *   - watch the dashboard sensor panel
        - the light value updates on the Cloud interval, not yours
    *   - close the dashboard and change the light
        - the value is still recorded - the board keeps publishing
    *   - ``LED_PIN`` ``D2`` -> ``D3``
        - the slider still moves, but the LED you watch does not


.. list-table::
    :widths: 40 60
    :header-rows: 1

    *   - Try this
        - What to watch for
    *   - open the dashboard while covering the sensor
        - the widget follows within a few seconds, from any network, not just yours
    *   - watch the Serial Monitor during a reconnect
        - the handler retries by itself; the sketch keeps running
    *   - rename the variable on both sides
        - the widget stops updating until the dashboard is rebound — the name is the
          contract
    *   - unplug the board for a minute
        - the dashboard shows the last known value, and the timestamp tells you it is
          stale

**Challenge.** Add a second variable with *Read & Write* permission and a switch widget,
then make the board's LED follow it. The moment a dashboard can change the device, the
security questions from the MQTT lesson come back — and this time the cloud is holding
the keys.

4. Troubleshooting
------------------

**The Serial Monitor stays on a connecting message.**
 * *Cause:* the device ID, the secret, or the Wi-Fi credentials are wrong, or the board's
   clock cannot be set (TLS needs the correct time).
 * *Solution:* copy both values again from *Configure*, and confirm the earlier Wi-Fi
   lesson connects; the cloud connection fails without a valid time.

**The board is online, but the widget never changes.**
 * *Cause:* the dashboard widget is bound to a different variable name, or the variable is
   declared with the wrong permission.
 * *Solution:* check the exact name in the sketch and in the dashboard; ``int`` and
   ``float`` are different widgets.

**Updates arrive, then stop after a while.**
 * *Cause:* the free plan limits how often the cloud is updated, and a loop that calls
   ``cloud.update()`` thousands of times per second works against you.
 * *Solution:* call it once per loop, and update the variable only when it changes.

5. Summary
----------

* Thing, variable, dashboard: the device declares a value, the cloud mirrors it, the
   browser displays it.
* Push beats poll here: the board reports changes, and the dashboard follows.
* The cloud gives you synchronisation, not a server — and it holds the keys, so the
   permissions you declare matter.

This closes the networking chapter. The board can scan, connect, fetch, serve, publish,
subscribe and report to a cloud. The next chapter adds the one thing all of it has been
missing: eyes.
