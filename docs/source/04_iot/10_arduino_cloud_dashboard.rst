.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _arduino_cloud_dashboard:

10 Arduino Cloud Dashboard
==========================

*You will connect the board to Arduino Cloud and watch a value you read on the board appear in a
dashboard in your browser.*

**What is new here.** The previous lessons built the pieces of an IoT link by hand: a request, a
page, a topic. Arduino Cloud is the same idea assembled by a service. You declare a variable once,
give the device its credentials, and the service keeps a copy of the value that a dashboard in a
browser can show - from anywhere, not just from your own network.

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
    *   - :ref:`cpn_humiture_sensor`
        - \-
    *   - :ref:`cpn_resistor`
        - \-
    *   - :ref:`cpn_led`
        - \-
    *   - :ref:`cpn_resistor`
        - \-

**Software Requirements**

Install **ArduinoIoTCloud** and **DHT sensor library** (Adafruit, which brings *Adafruit Unified
Sensor* with it) from the Library Manager; the connection handler and the JSON library come with
ArduinoIoTCloud. You also need a free Arduino Cloud account - sign in at https://app.arduino.cc.
Every step below uses the Arduino IDE, so the browser's upload agent is not needed; the Arduino
Cloud editor, if you use it instead, uploads through the **Arduino Create Agent**
(https://create.arduino.cc/getting-started/plugin/welcome).

**Setting up Arduino Cloud**

You will create three objects in the browser: a **Thing** (the board and its variables), the
**variables** themselves, and a **dashboard** that shows them. Arduino revises the pages now and
then; the objects and the names you give them stay the same.

#. Sign in at https://app.arduino.cc, open **IoT Cloud** and press **Create** -> **Thing**.

   .. image:: img/cloud_new_thing.png
       :width: 90%
       :align: center
       :alt: The Arduino Cloud home page with the New Thing tile highlighted

#. On the Thing's **Setup** tab, link the board: press **Select device** -> **Set up a new
   device**, choose **Arduino Nano ESP32**, plug the board in and wait for it to be detected, then
   press **Configure**. Give the device a name. The next page shows its **Device ID** and
   **Secret Key** - copy both now, because the secret key cannot be recovered. Then press
   **Configure Wi-Fi** and enter your network name and password.

   .. image:: img/cloud_device_key.png
       :width: 55%
       :align: center
       :alt: The Make your device IoT-ready page, with the Device ID and the Secret Key

   The pictures in this section come from another Arduino board: yours lists **Arduino Nano
   ESP32**. The Device ID and the Secret Key are yours alone.

#. Add the variables. On the **Setup** tab, under **Cloud Variables**, press **Add** and fill the
   dialog as in the table. **Variable Update Policy** can stay as the page sets it: the sketch's
   `thingProperties.h` decides when a value is sent.

   .. image:: img/cloud_variables.png
       :width: 90%
       :align: center
       :alt: The Thing Setup page, with the Add button of Cloud Variables highlighted

   .. list-table::
       :widths: 25 30 45
       :header-rows: 1

       *   - Name
           - Type
           - Permission
       *   - ``led``
           - Boolean
           - Read & Write
       *   - ``temperature``
           - Floating Point Number
           - Read Only

   .. image:: img/cloud_add_variable.png
       :width: 40%
       :align: center
       :alt: The Add variable dialog: name, type, variable permission and update policy

   The dialog in the picture is the one for this lesson: the name ``temperature``, the type
   *Floating Point Number*; its declaration line reads ``float temperature;``.

#. Build the dashboard. Open **Dashboards** -> **Create dashboard**, name it, then press **Add**
   and pick a **Switch** widget; in **Widget Settings** press **Link Variable** and bind it to
   ``led``. Press **Add** again, pick **Value**, and bind that to ``temperature``.

   .. image:: img/cloud_add_widget.png
       :width: 80%
       :align: center
       :alt: The dashboard Add panel: WIDGETS tab, widgets list, Value highlighted

   .. image:: img/cloud_widget_link.png
       :width: 80%
       :align: center
       :alt: Widget Settings with the Link Variable button highlighted

#. Find the **Thing ID** on the Thing page and keep it beside the Device ID and the Secret Key:
   all three go into ``arduino_secrets.h`` in the Code section. The **Sketch** tab shows the
   sketch the editor generated for the Thing; you can leave it alone and open the downloaded one
   instead.

**Wiring**

A DHT11 with a **10 kohm** pull-up: hold it with the grille facing you and the pins pointing down,
so pin 1 is on the left. Pin 1 (VDD) goes to ``3V3``; pin 2 (DATA) goes to ``D4`` and to the 10 kohm
resistor whose other end reaches ``3V3``; pin 3 is left unconnected; pin 4 goes to ``GND``. A
red LED on ``D2``, with its 220 ohm resistor, is the thing the dashboard switch drives.

.. image:: /img/wiring/wiring_cloud_dashboard.png
    :width: 100%
    :align: center
    :alt: Breadboard with a DHT11 on D4 and its 10 kohm pull-up to 3V3, and a red LED on D2 with its 220 ohm resistor

2. Code
-------

#. Open the sketch: **File > Open**, then
   ``04_iot/10_arduino_cloud_dashboard/10_arduino_cloud_dashboard.ino`` in the code you downloaded.
#. Fill in ``arduino_secrets.h`` in the same folder: your network, the Device ID, the Secret Key
   and the Thing ID.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**.

**Expected result**

.. code-block:: text

   Arduino Cloud Dashboard
   temperature = 24.0   dashboard led = off
   temperature = 24.0   dashboard led = off
   the dashboard switched the LED on
   temperature = 24.1   dashboard led = on

The board prints the temperature and the dashboard's LED state every two seconds, and the
dashboard follows: the switch on the page turns the LED on the breadboard on, and the value
widget moves as the room warms or cools. The debug lines the cloud library prints between those
lines are its own, and the numbers belong to your room, so the lines above are illustrative.

.. image:: img/cloud_dashboard.png
    :width: 85%
    :align: center
    :alt: An Arduino Cloud dashboard with a single value widget showing a number

The dashboard in the picture has one value widget, for a temperature; yours has the switch for
``led`` and the value for ``temperature``.

.. literalinclude:: ../_code/04_iot/10_arduino_cloud_dashboard/10_arduino_cloud_dashboard.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, D2 an output, LED off, print the title,
                           dht.begin(), initProperties() - the two variables, from thingProperties.h,
                           ArduinoCloud.begin(ArduinoIoTPreferredConnection),
                           setDebugMessageLevel(2), ArduinoCloud.printDebugInfo()
   loop      ->  ArduinoCloud.update(), every pass
             ->  every 2 s: temperature = dht.readTemperature(), print it and the LED state
   cloud     ->  the dashboard writes led: onLedChange() sets the pin and prints a line

**Three files, not one.** The folder holds the three files the cloud service would generate, so
the lesson still lives in one place:

* ``10_arduino_cloud_dashboard.ino`` - the sketch: ``setup()``, ``loop()`` and ``onLedChange()``
* ``thingProperties.h`` - the two cloud variables and the callback the cloud may call; the Thing
  editor rewrites this file whenever the Thing is changed, so your own code does not go here
* ``arduino_secrets.h`` - the network and the three values that identify your Thing

.. code-block:: cpp

   #include <DHT.h>
   #include "thingProperties.h"
   const uint8_t LED_PIN = D2;
   const uint8_t DHT_PIN = D4;

**A cloud variable is a declared pair.** ``thingProperties.h`` describes the value once - name,
type, direction - and the cloud service keeps a copy. That declaration is what the dashboard
widgets bind to, which is why the variable name matters more here than anywhere else:

.. code-block:: cpp

   void initProperties() {
     ArduinoCloud.addProperty(led, Permission::Write).onUpdate(onLedChange);
     ArduinoCloud.addProperty(temperature, Permission::Read).publishOnChange(0.5f);
     ArduinoCloud.setBoardId(DEVICE_LOGIN_NAME);
     ArduinoCloud.setSecretDeviceKey(DEVICE_KEY);
     ArduinoCloud.setThingId(THING_ID);
   }

**The credentials live in their own file.** ``arduino_secrets.h`` holds your network and the three
cloud values. Keep it out of any public repository: the Device Key is a password for your board:

.. code-block:: cpp

   #define WIFI_SSID "your-network"
   #define WIFI_PASS "your-password"
   #define DEVICE_LOGIN_NAME "your-device-id"
   #define DEVICE_KEY "your-secret-key"
   #define THING_ID "your-thing-id"

**The connection is managed for you.** Unlike the previous lessons, the board does not open sockets
by hand. The connection handler keeps a TLS link alive, reconnects after a drop, and hands the cloud
object a channel when it is ready:

.. code-block:: cpp

   ArduinoCloud.begin(ArduinoIoTPreferredConnection);
   ArduinoCloud.update();       // in loop()

**Push, not poll.** ``ArduinoCloud.update()`` sends whatever changed since the last call, so the
dashboard follows without any request from the browser. The ``publishOnChange(0.5f)`` in the
declaration holds a value back until the reading has moved by half a degree. That is the difference
from the web server lesson: there the browser asked, here the board tells:

.. code-block:: cpp

   float reading = dht.readTemperature();
   temperature = reading;     // the cloud variable; it is sent when it changes

**A write from the dashboard is a callback.** When the switch on the page changes ``led``, the
library calls ``onLedChange()`` - the same shape as the MQTT callback, with the cloud as the
broker:

.. code-block:: cpp

   void onLedChange() {
     digitalWrite(LED_PIN, led ? HIGH : LOW);
     Serial.print("the dashboard switched the LED ");
     Serial.println(led ? "on" : "off");
   }

**The cloud is not your server.** You do not get a hostname and you cannot serve files. What you
get is a synchronised variable and a dashboard. If you need a page of your own, the earlier lessons
are the tool; if you need a glance from anywhere in the world, this is.

3. Experiment
-------------

**Vary one thing at a time.** Upload after each change and watch the dashboard and the monitor:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - flip the switch on the dashboard
        - the LED follows within a second, and the monitor prints ``the dashboard switched the LED
          on``
    *   - warm the DHT11 with your hand
        - the temperature widget rises: the board sends a value once it has moved by half a degree
    *   - close the dashboard and warm the sensor
        - the value is still recorded - the board keeps publishing
    *   - ``LED_PIN`` ``D2`` → ``D3``
        - the switch still moves, but the LED you watch does not

**Try it yourself.** No upload needed. Open the dashboard on a phone using mobile data instead of
the house Wi-Fi: it still shows the same value, because the board is talking to the cloud, not to
your phone. That is the difference from the web server lesson in one experiment.

**Further exercise.** Add a third variable, an ``int`` called ``switch_count`` with *Read* only,
and count how many times the dashboard has flipped the LED. Widget, variable and declaration are
the three places to touch - the same three places as any dashboard value.

4. Troubleshooting
------------------

**The Serial Monitor stays on a connecting message.**

* **Cause:** the Device ID, the Secret Key or the Wi-Fi credentials are wrong, or the board's clock
  cannot be set - TLS needs the correct time.
* **Solution:** copy the values again from the device page, and confirm the earlier Wi-Fi lesson
  connects; the cloud connection fails without a valid time.

**The board is online, but the widget never changes.**

* **Cause:** the dashboard widget is bound to a different variable name, or the variable is
  declared with the wrong permission.
* **Solution:** check the exact name in ``thingProperties.h`` and in the dashboard - the cloud
  variable is ``temperature``, a *Floating Point Number*. A *Value* widget bound to a variable
  of another type stays empty.

**The Serial Monitor prints ``temperature = nan``.**

* **Cause:** the DHT11 did not answer - the data wire, the power pins, the 10 kohm pull-up, or a
  reading asked for sooner than the sensor allows.
* **Solution:** check pin 2 goes to ``D4`` and to the 10 kohm pull-up, pin 1 to ``3V3`` and pin 4
  to ``GND``; the sketch already waits two seconds between readings.

**Updates arrive, then stop after a while.**

* **Cause:** the free plan limits how often the cloud is updated, and a loop that calls
  ``ArduinoCloud.update()`` thousands of times per second works against you.
* **Solution:** call it once per loop, and change the variable only when the reading has moved.

5. Summary
----------

The board reports to a cloud, and the browser reads what the cloud keeps:

* thing, variable, dashboard: the device declares a value, the cloud mirrors it, the browser
  displays it
* push beats poll here: the board reports changes, and the dashboard follows
* a dashboard write arrives as a callback, exactly like an MQTT message
* the cloud gives you synchronisation, not a server - and it holds the keys, so the permissions you
  declare matter

This closes the networking lessons. The board can scan, connect, fetch, serve, publish, subscribe
and report to a cloud. The next chapter adds the one thing all of it has been missing: eyes.
