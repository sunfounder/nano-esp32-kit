.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

01 Temperature & Humidity Monitor
=================================

*You will read temperature and humidity from one DHT11 sensor and print both, plus
a "feels like" value, on the Serial Monitor.*

In this lesson, you will build:

* compare a digital sensor with the thermistor of chapter 1: a protocol instead of
  a curve
* read two values in one go, and turn a pair of numbers into a comfort statement
* respect a sensor that needs a slow rhythm, without freezing the sketch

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

**Software Requirements**

Install **DHT sensor library** (Adafruit) from *Tools → Manage Libraries*. It pulls
in *Adafruit Unified Sensor* automatically.

**Wiring**

This kit uses the bare four-pin DHT11, not a breakout module, so the pull-up is your
job. Hold the sensor with the grille facing you and the pins pointing down: pin 1 is
on the left.

.. list-table::
    :widths: 20 30 50
    :header-rows: 1

    *   - Pin
        - Name
        - Connect to
    *   - 1
        - VDD
        - ``3V3``
    *   - 2
        - DATA
        - ``D2``, with a 10 kohm resistor from DATA to ``3V3``
    *   - 3
        - NC
        - leave it unconnected
    *   - 4
        - GND
        - ``GND``

Without that resistor the sensor answers nothing at all — the most common reason
this lesson prints *no reading*. A breakout module would contain it already; the
bare device does not.

2. Code
-------


Open the sketch of this lesson, ``nanoesp32code/02_sensors/01_temp_humidity_monitor/01_temp_humidity_monitor.ino``, and
upload it.
**Two readings, one packet.** ``readHumidity()`` and ``readTemperature()`` look like
two calls, but the library performs one exchange on the wire and unpacks both fields.
That is what a digital sensor buys you compared with the divider of chapter 1:

**Check before you print.** A failed transfer returns NaN, and printing NaN forever
is worse than printing nothing:

**A slow rhythm is part of the sensor.** The DHT11 cannot be polled faster than
about one reading per second, so the sketch reads every two seconds and does nothing
in between. Using ``millis()`` here matters: the rest of the loop stays responsive:

**Two numbers make a sentence.** ``computeHeatIndex()`` combines them into a
"feels like" value, which is what a person actually notices:

The sketch of this lesson is listed below in full. Read it top to bottom once, then
come back to the experiment.

.. literalinclude:: ../_code/02_sensors/01_temp_humidity_monitor/01_temp_humidity_monitor.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.** One value at a time, then upload again.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``DHT_TYPE = DHT11`` → ``DHT22``
        - a different sensor gives more decimals, and reading it takes longer
    *   - breathe on the sensor while watching the Serial Monitor
        - humidity climbs in a few seconds; temperature barely moves
    *   - move ``DHT_PIN`` from ``D2`` to ``D4`` in code only
        - readings become ``nan``: the pin in the code must match the wire
    *   - cover the sensor with your hand
        - humidity rises fast - your hand is a humidity source


.. list-table::
    :widths: 40 60
    :header-rows: 1

    *   - Try this
        - What to watch for
    *   - breathe gently on the sensor
        - humidity climbs quickly, temperature slowly
    *   - put it next to a window in the sun
        - both numbers rise, and the heat index rises faster than the temperature
    *   - cover the grille with a finger
        - the readings stall or fail — that is a sensor with no airflow
    *   - compare the temperature with chapter 1's thermistor
        - they agree within a degree or two, which is the accuracy of a DHT11

**Challenge.** Water a plant only when the humidity is low *and* the temperature is
high. Two conditions is the smallest interesting rule, and it is the same shape as
the automation table in the last chapter.

4. Troubleshooting
------------------

**The Serial Monitor prints** ``no reading``.
 * *Cause:* the 10 kohm pull-up is missing, or the four pins are in the wrong order.
 * *Solution:* resistor from DATA to ``3V3``, pin 1 to ``3V3``, pin 2 to ``D2``, pin
   4 to ``GND``, pin 3 left alone.

**Readings work, but only every few seconds.**
 * *Cause:* that is the sensor. A DHT11 needs about a second between two transfers.
 * *Solution:* nothing to fix — the sketch already waits two seconds on purpose.

**The values are plausible but always a little high.**
 * *Cause:* the sensor warms itself while powered, and it is close to the board.
 * *Solution:* keep it away from the ESP32 and from direct sunlight; a few tenths of
   a degree are normal.

5. Summary
----------

* A digital sensor carries a packet, a checksum and its own conversion.
* Checking for NaN turns a silent failure into a clear message.
* Two numbers together say more than one: temperature alone does not describe
  comfort, and humidity alone does not either.

Next you will use the same kind of threshold decision, but on a sensor that has no
protocol at all — a photoresistor that simply changes its resistance.
