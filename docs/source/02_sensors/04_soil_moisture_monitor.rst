.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _soil_moisture_monitor:

04 Soil Moisture Monitor
========================

*You will read a soil probe, turn it into a percentage, and print whether the plant needs water.*

Temperature and light are quantities with units. Soil moisture is not: the probe gives you a number
between 0 and 4095, and what that number means depends on your soil, your pot and your probe. So this
is the first lesson that **calibrates** — two measurements you take yourself turn a raw number into a
percentage, and the percentage decides whether to warn.

In this lesson, you will build:

* read a capacitive soil probe and map its raw range onto 0–100 %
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
    *   - :ref:`cpn_soil_moisture`
        - \-

The module is the long board with the name printed on it: a blade with the sensing area, a small
circuit at the top, and a three-wire cable. One red LED and its 220 ohm resistor complete the circuit.

**Software Requirements**

No library is needed: the module turns the probe's capacitance into a voltage, and the ADC reads it.

**Wiring**

.. list-table::
    :widths: 26 26 48
    :header-rows: 1

    *   - From
        - To
        - Note
    *   - ``3V3``
        - module **red** wire
        - the output follows the supply, so this voltage is also the reference
    *   - a ``GND`` socket
        - module **black** wire
        - shared ground
    *   - ``A3``
        - module **yellow** wire
        - the analog output
    *   - ``D2``
        - 220 ohm resistor, then LED anode
        - the warning lamp
    *   - LED cathode
        - a ``GND`` socket
        - the short leg

The probe is not on the breadboard: three jumpers take it to ``3V3``, ``A3`` and a ground rail,
and the warning LED sits on the board with its resistor.

.. image:: /img/wiring/wiring_soil_moisture.png
    :width: 100%
    :align: center
    :alt: Capacitive soil probe on three jumpers to 3V3, A3 and ground, with the warning LED on D2

.. note::

    **Only the blade goes into the soil.** Everything above the line at the top of the board is the
    circuit: the 555 timer, the regulator and the connector. Water there is the one way to destroy this
    module, and it does not recover. Push the blade in to the line, not past it.

2. Code
-------

#. Open ``04_soil_moisture_monitor.ino`` (**File > Open**, folder ``02_sensors/04_soil_moisture_monitor``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud**.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

**Expected result**

.. code-block:: text

   Soil Moisture Monitor
   raw = ADC reading, moisture = 0% (dry) .. 100% (wet)
   raw = 2150   moisture = 0 %   soil too dry - water me
   raw = 2680   moisture = 48 %   soil ok
   raw = 3140   moisture = 94 %   soil ok

The two prompt lines come from ``setup()``. After that one line per second: the raw reading, the
percentage it maps to, and the verdict. The numbers are illustrative — the endpoints in the sketch are
placeholders for the value ranges of this module, and your own blade will report its own. A blade in dry
air sits near ``DRY_RAW``; in a glass of water, near ``WET_RAW``.

.. literalinclude:: ../_code/02_sensors/04_soil_moisture_monitor/04_soil_moisture_monitor.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, D2 as output,
                           print the prompt and what the two numbers mean
   loop      ->  read A3
             ->  map the raw value onto 0 ... 100 % between DRY_RAW and WET_RAW
             ->  keep it inside 0 ... 100, whatever the soil does
             ->  below DRY_ALARM?  turn the warning on; above DRY_ALARM + HYSTERESIS?  off again
             ->  print the raw value, the percentage and the verdict, wait 1 s

**A raw number is not a moisture level.** The ADC returns 0 to 4095, and the same soil reads differently
on two modules. Two constants fix that: the reading with the blade in dry air, and the reading with it
in a glass of water. Everything between them becomes a percentage:

.. code-block:: cpp

   const int DRY_RAW = 2200;      // blade in dry air
   const int WET_RAW = 3200;      // blade in a glass of water

   int moisture = map(raw, DRY_RAW, WET_RAW, 0, 100);
   moisture = constrain(moisture, 0, 100);

**Wet soil is the larger number.** The board is a **capacitive** probe: two copper areas inside the
blade form a capacitor, the soil between them is the dielectric, and a 555 timer turns the capacitance
into a voltage. Water raises the capacitance, so wetter soil means a **higher** voltage and a **larger**
reading. If your numbers run the other way, swap ``DRY_RAW`` and ``WET_RAW``; the rest of the sketch
still works.

``map()`` does not clamp: a reading outside the two endpoints produces a negative number or one above
100, which is why ``constrain()`` follows it. And because there are no exposed electrodes, this module
can stay powered: nothing on it corrodes.

**Two states and a threshold.** A gardener does not want a percentage, they want to know whether to
water. One comparison plus a dead band does that, and the dead band keeps the LED from chattering when
the soil sits at exactly 40 %:

.. code-block:: cpp

   if (!warning && moisture < DRY_ALARM) {
     warning = true;
   } else if (warning && moisture > DRY_ALARM + HYSTERESIS) {
     warning = false;
   }

``HYSTERESIS`` is 5 percentage points: the LED comes on below 40 % and goes off again above 45 %. That is
the same shape as the light sensor challenge in chapter 1 and as the PIR alarm in lesson 02 — a threshold
with a memory.

**One reading per second is plenty.** Soil changes over hours, not milliseconds. The sketch waits a full
second, which also gives the module time to settle after the previous reading, and prints the raw value
as well so the calibration numbers are visible on screen while you work.



3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and watch the monitor and the LED.

.. list-table::
    :widths: 44 56
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - hold the blade in dry air
        - the raw value sits near ``DRY_RAW``, the percentage falls below 40 and the LED warns
    *   - put the blade in a glass of water
        - the raw value climbs towards ``WET_RAW``, the percentage goes to 100 and the LED goes off
    *   - the blade in a pot that needs water
        - a value somewhere in the middle, which is the range the calibration is for
    *   - ``DRY_ALARM`` ``40`` → ``70``
        - the LED warns almost always: the threshold moved, not the soil
    *   - ``HYSTERESIS`` ``5`` → ``0``
        - at exactly 40 % the LED flickers, which is what those five points were preventing
    *   - ``DRY_RAW`` and ``WET_RAW`` swapped
        - the percentage runs the wrong way: dry air reads as 100 % and a glass of water as 0 %
    *   - water the pot and watch for two minutes
        - the percentage climbs in steps, not smoothly: the water takes time to spread through the soil
    *   - hold the blade halfway out of the water
        - the reading sits between the two ends, because only part of the sensing area has water around it

**Try it yourself.** No upload needed. Take the blade out of the water and watch the number fall: it
takes several seconds, because the film of water on the board dries slowly. That lag is why a garden
sensor is read every few minutes and not every second, and why the sketch's one second is a compromise.

**Challenge.** Keep the highest and lowest raw value you have ever seen in two variables and print them
as a running calibration. After a day in a real pot the probe has told you its own endpoints, which is
better than any number copied from this page.

4. Troubleshooting
------------------

**The percentage sticks at 0 or 100**

* **Cause:** The raw value is outside the calibrated range — usually because ``DRY_RAW`` and ``WET_RAW`` are the wrong way round, or one of them was left at the placeholder.
* **Solution:** Watch the ``raw =`` value in dry air and in water, then put those two numbers into the constants. On this module the **wet** reading is the larger one.

**The reading creeps up for a minute after watering**

* **Cause:** Water takes time to spread through the soil, and the capacitor measures whatever is next to the blade at that moment.
* **Solution:** Water, wait a minute, then trust the number. A sensor read the instant after watering reports the puddle, not the pot.

**The number jumps when I touch the cable or the blade**

* **Cause:** A capacitive sensor measures a very small capacitance, and your hand adds to it.
* **Solution:** Keep fingers off the blade and the cable while you read, and run the wires away from the pot rather than across it.

**The reading drifts over days**

* **Cause:** The output follows the supply voltage, and it also moves with soil temperature and with how tightly the soil sits against the blade.
* **Solution:** Recalibrate in the pot a few days apart and keep the middle value. If the numbers move in step with the supply, power the board from the same source you calibrated with.

**The module died after a watering**

* **Cause:** Water reached the circuit at the top of the board. The blade is the sensor; the rest is not waterproof.
* **Solution:** Nothing to repair — replace it. Insert to the marked line only, and water around the blade rather than onto it.

5. Summary
----------

* An analog sensor gives a range, not a measurement with a unit
* Two calibration points, taken from your own probe, turn that range into a percentage you can compare
* This module is capacitive, so **wet soil is the larger number** and nothing corrodes while it is powered
* ``map()`` does not clamp, so ``constrain()`` follows it
* A threshold plus a dead band is what turns a number into a decision

Next you act on this number: a pump, a motor driver, and the rules that keep a plant from being drowned.
