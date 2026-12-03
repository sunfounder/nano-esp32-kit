.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _soil_moisture_monitor:

04 Soil Moisture Monitor
========================

*You will read a soil probe, turn it into a percentage, and print whether the plant needs water.*

Temperature and light are quantities with units. Soil moisture is not: a probe gives you a number
between 0 and 4095, and what that number means depends on your soil, your pot and your probe. So this
lesson is the first one that **calibrates** — two measurements you take yourself turn a raw number into
a percentage, and the percentage decides whether to warn.

In this lesson, you will build:

* read a resistive probe and map its raw range onto 0–100 %
* calibrate two endpoints from your own soil instead of trusting a datasheet
* add a warning threshold with a dead band, so the LED does not flicker at the border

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
    *   - :ref:`cpn_led`
        - \-
    *   - Soil moisture sensor module
        - \-

The module is a small board with a two-prong probe on a cable, three pins on the other side and often
a small trimmer. One red LED and its 220 ohm resistor complete the circuit.

**Software Requirements**

No library is needed: the probe is a resistor that changes with water content, and the module adds the
divider for you.

**Wiring**

.. list-table::
    :widths: 26 26 48
    :header-rows: 1

    *   - From
        - To
        - Note
    *   - ``3V3``
        - module ``VCC``
        - at ``5V`` the analog output can exceed what the ADC reads, so the percentage saturates
    *   - a ``GND`` socket
        - module ``GND``
        - shared ground
    *   - ``A3``
        - module ``AO``
        - the analog output, not the digital ``DO`` pin next to it
    *   - ``D2``
        - 220 ohm resistor, then LED anode
        - the warning lamp
    *   - LED cathode
        - a ``GND`` socket
        - the short leg

.. note::

    **Three pins, and only two matter.** The module has ``VCC``, ``GND``, ``AO`` and usually ``DO``.
    ``DO`` is a comparator output with its own trimmer: it switches when the probe crosses whatever the
    trimmer says, and it tells you nothing about *how* dry the soil is. This lesson uses ``AO``, so the
    trimmer can stay where it is.

2. Code
-------

#. Open ``04_soil_moisture_monitor.ino`` (**File > Open**, folder ``02_sensors/04_soil_moisture_monitor``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud**.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, D2 as output,
                           print the prompt and what the two numbers mean
   loop      ->  read A3
             ->  map the raw value onto 0 ... 100 % between DRY_RAW and WET_RAW
             ->  keep it inside 0 ... 100, whatever the soil does
             ->  below DRY_ALARM?  turn the warning on; above DRY_ALARM + HYSTERESIS?  off again
             ->  print the raw value, the percentage and the verdict, wait 1 s

**A raw number is not a moisture level.** The ADC returns 0 to 4095, and the same soil can read 3100 on
one probe and 2700 on another. Two constants fix that: the reading in dry air and the reading in a glass
of water. Everything between them becomes a percentage:

.. code-block:: cpp

   const int DRY_RAW = 3200;      // probe in dry air
   const int WET_RAW = 1200;      // probe in a glass of water

   int moisture = map(raw, DRY_RAW, WET_RAW, 0, 100);
   moisture = constrain(moisture, 0, 100);

``map()`` does not clamp: a reading outside the two endpoints produces a negative number or one above
100, which is why ``constrain()`` follows it. The order of the two constants matters — on this module
**wet soil gives the smaller number**, because water lowers the resistance between the prongs and with
it the voltage on ``AO``. If your probe behaves the other way round, swap the two values and nothing else
changes.

**Two states and a threshold.** A gardener does not want a percentage, they want to know whether to
water. One comparison plus a dead band does that, and the dead band is what keeps the LED from
chattering when the soil sits at exactly 40 %:

.. code-block:: cpp

   if (!warning && moisture < DRY_ALARM) {
     warning = true;
   } else if (warning && moisture > DRY_ALARM + HYSTERESIS) {
     warning = false;
   }

``HYSTERESIS`` is 5 percentage points, not a fraction: the LED comes on below 40 % and goes off again
above 45 %. That is the same shape as the light sensor challenge in chapter 1 and as the PIR alarm in
lesson 02 — a threshold with a memory.

**One reading per second is plenty.** Soil changes over hours, not milliseconds, and a resistive probe
that is powered all the time corrodes faster. The sketch therefore waits a full second and prints the
raw value as well, so the calibration numbers are visible on screen while you work.

.. literalinclude:: ../_code/02_sensors/04_soil_moisture_monitor/04_soil_moisture_monitor.ino
   :language: cpp
   :linenos:

**Expected result**

.. code-block:: text

   Soil Moisture Monitor
   raw = ADC reading, moisture = 0% (dry) .. 100% (wet)
   raw = 3120   moisture = 0 %   soil too dry - water me
   raw = 2180   moisture = 51 %   soil ok
   raw = 1240   moisture = 98 %   soil ok

The two prompt lines come from ``setup()``. After that one line per second: the raw reading, the
percentage it maps to, and the verdict. The numbers are illustrative — the endpoints in the sketch are
placeholders, and your probe will report its own. In dry air expect something near ``DRY_RAW``; in a
glass of water, near ``WET_RAW``.

3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and watch the monitor and the LED.

.. list-table::
    :widths: 44 56
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - hold the probe in dry air
        - the raw value climbs towards ``DRY_RAW``, the percentage falls below 40 and the LED warns
    *   - put the probe in a glass of water
        - the raw value drops towards ``WET_RAW``, the percentage goes to 100 and the LED goes off
    *   - the probe in a pot that needs water
        - a value somewhere in the middle, which is the range the calibration is for
    *   - ``DRY_ALARM`` ``40`` → ``70``
        - the LED warns almost always: the threshold moved, not the soil
    *   - ``HYSTERESIS`` ``5`` → ``0``
        - at exactly 40 % the LED flickers, which is what those five points were preventing
    *   - ``DRY_RAW`` and ``WET_RAW`` swapped
        - the percentage runs the wrong way: dry soil reads as 100 %. The numbers are not wrong, the direction is
    *   - stir the probe in wet soil
        - the reading moves, because the probe measures contact as much as water — real sensors average several readings for exactly this reason

**Try it yourself.** No upload needed. Push the probe into a pot, watch for one minute, then water the
pot and watch again: the change arrives slowly and unevenly, because water takes time to spread. That is
why a garden sensor is read every few minutes and not every second.

**Challenge.** Keep the highest and lowest raw value you have ever seen in two variables and print them
as a running calibration. After a day in a real pot the probe has told you its own endpoints, which is
better than any number copied from this page.

4. Troubleshooting
------------------

**The percentage sticks at 0 or 100**

* **Cause:** The raw value is outside the calibrated range — usually because ``DRY_RAW`` and ``WET_RAW`` are the wrong way round, or one of them was left at the placeholder.
* **Solution:** Watch the ``raw =`` value in dry air and in water, then put those two numbers into the constants. Dry air gives the larger number on this module.

**The reading drifts over days**

* **Cause:** A resistive probe corrodes while it is powered, and its surface changes as a result.
* **Solution:** Power the probe from a GPIO pin and switch it on only while reading. That is the standard trick for these probes and it roughly doubles their life; it is also why the sketch reads once a second and not continuously.

**The LED warns although the pot is wet**

* **Cause:** The probe only touches the surface, or the soil is uneven and the water has not spread yet.
* **Solution:** Push it in to the marked depth, water from the top, and give the water a minute before trusting the reading.

**The percentage never reaches 100, even in water**

* **Cause:** ``WET_RAW`` was measured in damp soil instead of in a glass of water, so the top of the range is too close to the middle.
* **Solution:** Calibrate the wet end in a glass of water. If the value still stops short, your probe's range is simply narrower than the placeholder — the percentage stays usable, it is just compressed.

5. Summary
----------

* An analog sensor gives a range, not a measurement with a unit
* Two calibration points, taken from your own probe, turn that range into a percentage you can compare
* ``map()`` does not clamp, so ``constrain()`` follows it
* A threshold plus a dead band is what turns a number into a decision
* A probe that is switched off between readings lasts longer and drifts less

Next you act on this number: a pump, a motor driver, and the rules that keep a plant from being drowned.
