.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

06 Smart Plant Watering
=======================

*You will build a watering system that pumps for three seconds when the soil is dry,
then waits a minute before it may do it again.*

In this lesson, you will build:

* read a soil sensor and compare it with one threshold
* drive a pump through a motor driver, including the safety rules that come with it
* initialise the driver so the pump cannot start by itself, and stop it on its own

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
    *   - Soil Moisture Sensor
        - \-
    *   - Mini Water Pump
        - \-
    *   - TA6586 Motor Driver
        - \-

**Software Requirements**

No library is needed.

**Wiring**

The soil sensor goes to ``A0`` with ``3V3`` and ``GND``. The motor driver takes
``D9`` on its ``FI`` input and ``D10`` on its ``BI`` input, its ``VCC`` from
``5V`` because the pump needs more than 3.3 V, and the pump hangs between its
``F0`` and ``B0`` outputs. Both boards share ground.

.. list-table::
    :widths: 18 18 64
    :header-rows: 1

    *   - FI
        - BI
        - What the motor does
    *   - PWM
        - LOW
        - turns forward, the speed follows the duty cycle
    *   - LOW
        - PWM
        - turns backward
    *   - LOW
        - LOW
        - coasts — nothing is driven, this is the safe state
    *   - HIGH
        - HIGH
        - brakes — the winding is shorted and the motor stops hard

2. Code
-------


Open the sketch of this lesson, ``nanoesp32code/02_sensors/06_smart_plant_watering/06_smart_plant_watering.ino``, and
upload it.
**Two small functions carry the whole lesson.** One writes both inputs low, which
is the safe state; the other drives forward:

**The initialisation order matters more than it looks.** ``pinMode(OUTPUT)``
connects the pin straight to its output latch, and that latch is not guaranteed to
hold zero after a reset. If ``FI`` came up high while ``BI`` stayed low, the pump
would start by itself at power-up, with its full inrush current:

**The decision is one comparison, and the safety is two timers.** The pump runs for
``PUMP_TIME`` and then refuses to start again for ``WAIT_TIME``:

The ``delay`` is acceptable here because nothing else has to happen while the pump
runs — unlike the previous lesson, where beeping and measuring had to share the
loop.

The sketch of this lesson is listed below in full. Read it top to bottom once, then
come back to the experiment.

.. literalinclude:: ../_code/02_sensors/06_smart_plant_watering/06_smart_plant_watering.ino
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
    *   - put the probe in water
        - the pump stays off: wet soil needs nothing
    *   - hold the probe in air
        - the pump runs until you put it back in water
    *   - ``DRY_LEVEL`` ``2200`` → ``1800``
        - the pump starts later, so the soil gets drier before watering
    *   - disconnect the pump but keep the probe on the table
        - the code still prints its decision: it cannot tell whether the pump is there


.. list-table::
    :widths: 40 60
    :header-rows: 1

    *   - Try this
        - What to watch for
    *   - the sensor in a glass of water, then in dry air
        - the raw number moves by a thousand or more
    *   - change ``DRY_LEVEL`` until dry soil triggers and wet soil does not
        - that number is the whole calibration for your soil
    *   - change ``WAIT_TIME`` to ``5000``
        - the pump may run again after five seconds instead of a minute
    *   - unplug the pump and watch the Serial Monitor
        - the sketch keeps measuring; the driver pins simply have nothing to do

**Challenge.** Add a second safety layer: refuse to water if the sensor reading has
not changed at all since the last watering. A stuck sensor and a real dry pot look
identical otherwise.

4. Troubleshooting
------------------

**The pump starts the moment the board powers up.**
 * *Cause:* ``pinMode(OUTPUT)`` ran before the inputs were written low.
 * *Solution:* write both inputs low first, then set them as outputs — that is the
   five-line block in the sketch.

**The pump never runs, although the Serial Monitor shows dry soil.**
 * *Cause:* the driver is not being enabled, or the pump has no supply.
 * *Solution:* check ``FI`` on ``D9``, ``BI`` on ``D10``, and that the driver's
   ``VCC`` is on ``5V`` while its ``GND`` shares ground with the board.

**The board resets as soon as the pump starts.**
 * *Cause:* the inrush current of the pump pulls the 5 V rail down.
 * *Solution:* keep the pump on its own wires from the expansion board and keep the
   ground wires short. Running dry draws more current, so keep the sensor wet while
   experimenting.

5. Summary
----------

* A soil sensor is a switch with a number attached: one threshold is enough.
* A motor driver has a truth table, and "both low" is the state to be in before
  anything else happens.
* Two timers turn a pump into something you can leave plugged in.

Next you will give a fan the same treatment: the temperature decides the speed, and
the fan never reverses.
