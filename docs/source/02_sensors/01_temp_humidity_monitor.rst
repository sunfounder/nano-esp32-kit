.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _temp_humidity_monitor:

01 Temperature & Humidity Monitor
=================================

*You will read temperature and humidity from one DHT11 and print both, with a comfort
word and a "feels like" value, on the Serial Monitor.*

In this lesson, you will build:

* read two measurements from a single sensor, over one data wire
* turn that pair of numbers into a sentence a person understands
* keep a sensor with a slow rhythm from freezing the rest of the sketch

1. Setup
--------

**What You Need**

.. list-table::
    :widths: 30 20
    :header-rows: 1

    *   - COMPONENT
        - PURCHASE LINK

    *   - Arduino Nano ESP32 + Nano ESP32 Expansion Board
        - \-
    *   - :ref:`cpn_breadboard`
        - \-
    *   - :ref:`cpn_wires`
        - \-
    *   - :ref:`cpn_humiture_sensor`
        - \-
    *   - :ref:`cpn_resistor`
        - \-

The sensor is the **bare four-pin DHT11**, not a breakout module, so the pull-up resistor is part of
the circuit.

**Software Requirements**

Install **DHT sensor library** (Adafruit) from **Tools > Manage Libraries**; it pulls in
*Adafruit Unified Sensor* by itself. :doc:`/get_start/libraries` lists every library the course uses
and what each one is for.

**Wiring**

Hold the sensor with the grille facing you and the pins pointing down. Pin 1 is then on the left:

.. list-table::
    :widths: 14 22 64
    :header-rows: 1

    *   - Pin
        - Name
        - Connect to
    *   - 1
        - VDD
        - ``3V3``
    *   - 2
        - DATA
        - ``D2``, and a 10 kohm resistor from that same point to ``3V3``
    *   - 3
        - NC
        - nothing — leave it alone
    *   - 4
        - GND
        - a ``GND`` socket

Pin 3 is the one that stays empty, so the four legs go into four adjacent holes and the
10 kohm resistor reaches from the DATA column to the supply column beside it.

.. image:: /img/wiring/wiring_temp_humidity.png
    :width: 100%
    :align: center
    :alt: DHT11 on the breadboard, DATA on D2 with a 10 kohm pull-up to 3V3, and the power pins on the supply

.. note::

    **The pull-up is the whole difference between working and not.** DATA is an open-drain line: the
    sensor can only pull it low, and something has to pull it high again. With the resistor missing,
    the sensor answers nothing at all and the sketch prints its ``no reading`` line forever. A breakout
    module hides that resistor inside; this bare device does not.

2. Code
-------

#. Open ``01_temp_humidity_monitor.ino`` (**File > Open**, folder
   ``02_sensors/01_temp_humidity_monitor``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud**.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

**Expected result**

.. code-block:: text

   Temperature & Humidity Monitor
   waiting for the first reading ...
   23.0 C  73.4 F  45 %RH  feels like 24.1 C  comfortable, pleasant
   23.1 C  73.6 F  46 %RH  feels like 24.3 C  comfortable, pleasant
   24.8 C  76.6 F  72 %RH  feels like 26.5 C  humid, pleasant
   no reading - check DATA on D2, VCC on 3V3, GND, and the pull-up

The two prompt lines come from ``setup()``, and the first reading appears about two seconds later. One
line every two seconds after that. The numbers are illustrative: a DHT11 reports whole degrees and
whole percent, so expect small jumps rather than a smooth curve, and expect ±2 °C of accuracy — its
datasheet says so, and the comparison with the thermistor of chapter 1 shows it.

.. literalinclude:: ../_code/02_sensors/01_temp_humidity_monitor/01_temp_humidity_monitor.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, start the sensor,
                           print the two prompt lines
   loop      ->  less than 2 s since the last reading?  return at once
             ->  otherwise read humidity and temperature (one transfer)
             ->  either value NaN?  print the no-reading line and return
             ->  compute the heat index, print one line with a comfort word
             ->  loop again immediately - the wait happens at the top, not in a delay

**One wire, one packet.** ``readHumidity()`` and ``readTemperature()`` look like two separate trips to
the sensor, but a DHT11 answers with a single packet that contains both fields. The library refuses a
second transfer inside its own minimum interval and hands back the reading it already has, so the
three calls in this sketch cost one exchange:

.. code-block:: cpp

   float humidity = dht.readHumidity();
   float celsius = dht.readTemperature();      // the default is Celsius
   float fahrenheit = dht.readTemperature(true);

That is the real difference from the thermistor of chapter 1: a divider and an ADC reading became a
**protocol**. The sensor does its own conversion and sends a checksum; the library checks it.

**Check before you print.** A failed transfer returns NaN, and a sketch that prints ``nan`` forever
looks broken without saying why. One ``if`` turns the failure into a message that names the wires:

.. code-block:: cpp

   if (isnan(humidity) || isnan(celsius)) {
     Serial.println("no reading - check DATA on D2, VCC on 3V3, GND, and the pull-up");
     return;
   }

**A slow sensor, a loop that still runs.** A DHT11 needs about a second between transfers, so the
sketch must not ask more often. It compares ``millis()`` with the time of the last reading and returns
early until two seconds have passed — the same pattern that replaced ``delay()`` in chapter 1:

.. code-block:: cpp

   if (millis() - lastRead < READ_INTERVAL) return;
   lastRead = millis();

A ``delay(2000)`` here would work too, and it would also stop everything else. The comparison costs
nothing and leaves the loop free.

**Two numbers become a sentence.** Temperature alone does not describe comfort and neither does
humidity: 25 °C feels different at 30 % and at 90 %. The heat index combines them, and a second
function turns both into words:

.. code-block:: cpp

   float heatIndex = dht.computeHeatIndex(fahrenheit, humidity);   // in Fahrenheit
   float heatIndexC = dht.convertFtoC(heatIndex);

   comfortWord(celsius, humidity);     // prints "comfortable, pleasant" and friends

``computeHeatIndex()`` takes Fahrenheit by default, which is why the sketch reads the temperature in
Fahrenheit as well and converts the result back. Passing Celsius without telling the function would
give a plausible but wrong number — a classic silent bug.



3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and watch the monitor.

.. list-table::
    :widths: 44 56
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - breathe gently on the grille
        - humidity climbs within a few seconds while the temperature barely moves: the sensor
          reacts to water, not to your breath's warmth
    *   - cover the grille with a finger
        - the readings stall or fail with the ``no reading`` line — a sensor with no airflow
    *   - ``DHT_PIN`` ``D2`` → ``D4``, in the sketch only
        - the ``no reading`` line appears: the pin in the code has to be the pin in the circuit
    *   - ``READ_INTERVAL`` ``2000`` → ``200``
        - the numbers stop changing or turn into ``nan``: the sensor cannot answer that fast, and the
          library hands back what it already has
    *   - ``DHT_TYPE`` ``DHT11`` → ``DHT22``
        - nonsense values — the type has to match the part in the socket, and only a DHT22 reports
          decimals
    *   - the comfort band in ``comfortWord()``, ``30.0`` and ``65.0`` → ``40.0`` and ``60.0``
        - the same room becomes "dry" or "humid" more easily: the thresholds are a choice, not a fact

**Try it yourself.** No upload needed. Leave the sketch running for a minute and watch the temperature
against the thermistor project of chapter 1 in the same room. They agree within a degree or two, and
the DHT11 is the less precise of the two — it trades accuracy for the humidity it reports.

**Challenge.** Water a plant only when the humidity is low **and** the temperature is high. Two
conditions is the smallest interesting rule, and the hysteresis from the light sensor challenge is
what keeps it from switching on and off at the border.

4. Troubleshooting
------------------

**The Serial Monitor prints no reading - check DATA on D2, VCC on 3V3, GND, and the pull-up**

* **Cause:** The 10 kohm pull-up is missing, or the four legs are in the wrong order — the sensor's pin 1 is not where you think it is.
* **Solution:** Resistor from DATA to ``3V3``, pin 1 to ``3V3``, pin 2 to ``D2``, pin 4 to ``GND``, pin 3 left unconnected. Then check that the sketch's ``DHT_PIN`` names the pin you used.

**Readings only arrive every few seconds**

* **Cause:** That is the sensor, not a fault. A DHT11 needs about a second between two transfers and reports at most once per second.
* **Solution:** Nothing to fix. The sketch waits two seconds on purpose.

**The values are plausible but always a little high**

* **Cause:** The sensor warms itself while powered, and it sits close to the board's regulator.
* **Solution:** Move it away from the ESP32 and out of direct sunlight. A few tenths of a degree are normal for a self-heated sensor.

**The temperature agrees, but the humidity looks wrong**

* **Cause:** Condensation on the grille, or a sensor that has just come in from a cold room.
* **Solution:** Let it sit in the room for ten minutes before you trust the humidity. Water on the grille blocks the airflow the sensor needs.

5. Summary
----------

* A digital sensor carries a packet, a checksum and its own conversion — the protocol replaced the divider and the curve
* One transfer can hold several measurements, and the library will not transfer again inside its minimum interval
* Checking for NaN turns a silent failure into a message that names the wiring
* ``millis()`` at the top of the loop keeps a slow sensor from stopping everything else
* Two numbers describe comfort better than either one alone

Next you take a sensor that hands you a decision already - a PIR that says yes or no - and build the
timing around it: one trigger, one alarm, and a cool-down before the next one.
