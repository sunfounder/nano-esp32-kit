.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

05 Soil Moisture Monitor
========================

*You will read a soil probe, turn it into a percentage, and print whether the plant
needs water.*

In this lesson, you will build:

* read a resistive soil probe and map its raw range onto a percentage
* calibrate with two measurements instead of trusting a datasheet
* give a sensor a warning threshold, and explain why wet and dry endpoints drift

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
    *   - Soil Moisture Sensor
        - \-

**Software Requirements**

No library is needed: the probe is a resistor that changes with water content.

**Wiring**

The probe's analog output goes to ``A0``, with ``VCC`` on ``3V3`` and ``GND`` on
``GND``. Powering it from ``3V3`` instead of ``5V`` keeps the output inside the ADC
range of the Nano ESP32. A red LED on ``D2``, with its 220 ohm resistor, lights up
when the soil is too dry.

2. Code
-------


Open the sketch of this lesson, ``nanoesp32code/02_sensors/05_soil_moisture_monitor/05_soil_moisture_monitor.ino``, and
upload it.
**A raw number is not a moisture level.** The ADC returns a value between 0 and
4095, and what it means depends on your soil. Two constants turn it into something
comparable:

Choose ``DRY_RAW`` in air and ``WET_RAW`` in a glass of water, then everything in
between is a percentage of that range. The two numbers differ from sensor to sensor,
which is why this lesson calibrates instead of assuming.

**Three words beat a number.** A gardener wants to know whether to water, not that
the soil is at 41 percent:

**One reading per second is plenty.** Soil changes slowly, and a probe that is
powered continuously corrodes faster. Reading once a second, and printing the raw
value as well, makes the calibration step visible while you do it:

The sketch of this lesson is listed below in full. Read it top to bottom once, then
come back to the experiment.

.. literalinclude:: ../_code/02_sensors/05_soil_moisture_monitor/05_soil_moisture_monitor.ino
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
    *   - push the probe into a glass of water
        - the percentage goes to 100 and the LED stays off: it is wet, nothing to warn about
    *   - hold the probe in dry air
        - the percentage falls below 40 and the LED warns
    *   - ``DRY_ALARM`` ``40`` → ``70``
        - the LED warns almost always: the alarm line moved, not the soil
    *   - ``HYSTERESIS`` ``3`` → ``0``
        - right at the threshold the LED flickers, which is what 3 percent was preventing


.. list-table::
    :widths: 40 60
    :header-rows: 1

    *   - Try this
        - What to watch for
    *   - probe in dry air
        - the raw value is high, the percentage close to 0
    *   - probe in a glass of water
        - the raw value drops a lot; note it as ``WET_RAW``
    *   - a pot that needs water
        - the value lands between the two endpoints, which is the useful range
    *   - stir the probe in wet soil
        - the number moves, because the probe measures the contact as much as the
          water — that is why real sensors average several readings

**Challenge.** Store the highest and lowest raw values you have ever seen in two
variables and print them as a running calibration. After a few days outdoors the
probe will tell you its own endpoints.

4. Troubleshooting
------------------

**The percentage sticks at 0 or 100.**
 * *Cause:* the raw value is outside the calibrated range, usually because
   ``DRY_RAW`` and ``WET_RAW`` are swapped.
 * *Solution:* print the raw value first; dry air gives the larger number, water the
   smaller one.

**The reading drifts over days.**
 * *Cause:* a resistive probe corrodes while powered, and its surface changes.
 * *Solution:* power the probe from a GPIO pin and switch it on only while reading —
   that is the standard trick for these probes, and it doubles their life.

**Watering is triggered although the pot is wet.**
 * *Cause:* the probe is only touching the surface, or the soil is uneven.
 * *Solution:* push it in to the marked depth, water from the top, and give the water
   a minute to spread before trusting the reading.

5. Summary
----------

* An analog sensor gives a range, not a measurement with a unit.
* Two calibration points turn that range into a percentage you can compare.
* A probe that is switched off between readings lasts longer and drifts less.

Next you will act on this number: a pump, a motor driver, and the safety rules that
keep a plant from being drowned.
