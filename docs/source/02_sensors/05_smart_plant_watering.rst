.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _smart_plant_watering:

05 Smart Plant Watering
=======================

*You will build a pot that waters itself: the soil reading decides, a pump does the work, and the
sketch refuses to water again too soon.*

The previous lesson produced a number. This one acts on it. The reading side is already solved — the
same blade, the same two calibration points, the same percentage — so the whole lesson is about the
**output**: a pump, the driver that switches it, and the rules that keep a pump from drowning a plant
or burning itself out.

In this lesson, you will build:

* switch a motor with an H-bridge driver and know which pin state means "off"
* make an actuator run for a fixed time and then wait, without a blocking loop
* protect the pump and the plant with two timers and one safe power-up order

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
    *   - :ref:`cpn_soil_moisture`
        - \-
    *   - :ref:`cpn_ta6586`
        - \-
    *   - :ref:`cpn_pump`
        - \-

The **capacitive soil sensor from the previous lesson** (leave it in the pot), the small DC pump with
its tube, and the **TA6586** motor driver that sits between the board and the pump.

**Software Requirements**

No library is needed: the driver is switched with two GPIO pins, exactly like an LED.

**Wiring**

The sensor keeps the pin it had: ``A3``, ``3V3`` and ``GND``. The driver takes its inputs from two
pins, its own supply from ``5V`` because a pump needs more than 3.3 V, and the pump hangs between its
two outputs.

.. image:: /img/wiring/wiring_plant_watering.png
    :width: 100%
    :align: center
    :alt: Soil probe on three jumpers to 3V3, GND and A3, the TA6586 straddling the centre channel with D9 on FI and D10 on BI, 5V on VCC, ground on GND, and the pump between its two output sides

The chip straddles the centre channel of the breadboard: pins 1 to 4 along one side, 5 to 8 along the
other, and **pin 1 is the corner next to the notch**. The drawing below carries the pin numbers, because
they are the only thing that cannot be read off a list:

.. figure:: img/schematic_watering.png
   :width: 100%
   :align: center
   :alt: Schematic of the TA6586 with pin 1 next to the notch: pin 1 BI to D10, pin 2 FI to D9,
         pin 3 GND, pin 4 VCC to 5V, pins 8 and 7 joined as one output to the pump, pins 6 and 5
         joined as the other, and the soil sensor's red, black and yellow wires to 3V3, GND and A3

   The TA6586 in its own pin order, with the pump between the two output nodes and the soil sensor on
   ``A3``. Both output pins of each side are the same node, so they are joined here.

.. list-table::
    :widths: 26 26 48
    :header-rows: 1

    *   - From
        - To
        - Note
    *   - ``A3``
        - sensor **yellow** wire
        - unchanged from the previous lesson
    *   - ``3V3`` / ``GND``
        - sensor **red** / **black**
        - unchanged as well
    *   - ``D9``
        - chip pin **2** (``FI``)
        - forward input
    *   - ``D10``
        - chip pin **1** (``BI``)
        - backward input
    *   - ``5V``
        - chip pin **4** (``VCC``)
        - the pump's supply, not the board's 3.3 V
    *   - a ``GND`` socket
        - chip pin **3** (``GND``)
        - shared ground, or the chip has no reference
    *   - one pump wire
        - chip pins **5** and **6** (``FO``)
        - the two pins are one node; join them if the wires reach
    *   - the other pump wire
        - chip pins **7** and **8** (``BO``)
        - likewise; either wire either way round

**The driver has a truth table.** The TA6586 is an H-bridge: two inputs, and the pair decides what the
motor does. The middle two rows are the ones that matter here:

.. list-table::
    :widths: 16 16 68
    :header-rows: 1

    *   - ``FI``
        - ``BI``
        - What the pump does
    *   - ``HIGH``
        - ``LOW``
        - runs forward — this is the only state this lesson uses
    *   - ``LOW``
        - ``HIGH``
        - runs backward, which would pump air into the pot
    *   - ``LOW``
        - ``LOW``
        - **coasts** — nothing is driven. This is the safe state
    *   - ``HIGH``
        - ``HIGH``
        - brakes — both outputs short the motor, which is a hard stop

.. note::

    **Both inputs low is not "do nothing", it is a decision.** It is the state the sketch puts the
    driver into before anything else, and the one it returns to after every watering. A pump left in
    either driving state keeps running until something stops it.

2. Code
-------

#. Open ``05_smart_plant_watering.ino`` (**File > Open**, folder ``02_sensors/05_smart_plant_watering``).
#. Put the pump's tube into a glass of water for the first test, not into a pot.
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud**.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

**Expected result**

.. code-block:: text

   Smart Plant Watering
   soil 2150 (0 %) dry
   watering 3 s ...
   done - next watering possible in 60 s
   soil 2400 (16 %) dry
   soil 3100 (90 %) wet

The prompt comes from ``setup()``. After that one line per second with the raw reading, the percentage
and the verdict, plus three lines around each watering. Notice what does **not** happen while the soil
stays dry: the pump does not run again until a minute has passed, and the monitor keeps printing the
same ``dry`` verdict in between. The numbers are illustrative; the two calibration constants are yours.

.. literalinclude:: ../_code/02_sensors/05_smart_plant_watering/05_smart_plant_watering.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial, wait 3 s, both driver inputs LOW *before* pinMode,
                           then the two pins as outputs, then pumpOff()
   loop      ->  read A3, map it to 0 ... 100 % between DRY_RAW and WET_RAW
             ->  below DRY_ALARM, and (never watered or the minute has passed)?
                     print the start, pumpOn(), wait PUMP_TIME, pumpOff(), remember when
             ->  print the reading and the verdict, wait 1 s

**Two functions, and the safe one is the default.** ``pumpOff()`` and ``pumpOn()`` are the only places
that touch the driver, so the truth table appears exactly twice:

.. code-block:: cpp

   void pumpOff() {                  // both low: nothing is driven, the pump coasts
     digitalWrite(MOTOR_FI, LOW);
     digitalWrite(MOTOR_BI, LOW);
   }

   void pumpOn() {
     digitalWrite(MOTOR_BI, LOW);
     digitalWrite(MOTOR_FI, HIGH);
   }

**The order of those five lines in `setup()` matters more than it looks.** ``pinMode(OUTPUT)`` connects
the pin to its output latch, and that latch is not guaranteed to hold zero after a reset. If ``FI``
came up high while ``BI`` stayed low, the pump would start by itself at power-up with its full inrush
current. Writing both pins low first, and only then making them outputs, removes that possibility:

.. code-block:: cpp

   digitalWrite(MOTOR_FI, LOW);
   digitalWrite(MOTOR_BI, LOW);
   pinMode(MOTOR_FI, OUTPUT);
   pinMode(MOTOR_BI, OUTPUT);

**One comparison for the decision, two timers for the safety.** The reading decides *whether*, the
timers decide *when*. A pump that keeps running while the soil is dry is a pump that empties a
reservoir onto the floor:

.. code-block:: cpp

   if (dry && (lastWatering == 0 || millis() - lastWatering > WAIT_TIME)) {
     pumpOn();
     delay(PUMP_TIME);
     pumpOff();
     lastWatering = millis();
   }

``lastWatering == 0`` means "never watered", so the very first dry reading waters immediately instead
of waiting a minute. After that the timestamp does the work.

**Why a `delay()` is acceptable here.** While the pump runs, nothing else has to happen: the soil does
not change in three seconds. That is the opposite of the parking-assistant lesson, where beeping and
measuring had to share the loop. A blocking wait is wrong when something else must keep running, not in
general.

**The reading is the previous lesson's, unchanged.** ``DRY_RAW`` and ``WET_RAW`` are the same two
numbers you measured there; copy them across. The percentage and the ``DRY_ALARM`` threshold come with
them, which is why this sketch has no calibration logic of its own.



3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and watch the monitor, the pump and
listen.

.. list-table::
    :widths: 44 56
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - the blade in water, then in dry air
        - wet: the pump never starts. Dry: it waters once, then waits
    *   - keep the blade in dry air for three minutes
        - one watering per minute, not one continuous run: the two timers are working
    *   - ``PUMP_TIME`` ``3000`` → ``500``
        - a short spit of water instead of a soak; the wait is unchanged
    *   - ``WAIT_TIME`` ``60000`` → ``5000``
        - the pump may run again after five seconds, which is how a plant gets drowned
    *   - ``DRY_ALARM`` ``40`` → ``80``
        - the pot is watered while it is still comfortably wet
    *   - ``DRY_RAW`` and ``WET_RAW`` swapped
        - the percentage runs backwards and the pump waters the wettest soil it can find
    *   - unplug the pump and keep the blade in dry air
        - everything prints exactly as before: the code cannot tell whether the pump is there, which is why the monitor matters

**Try it yourself.** No upload needed. Put the tube in a glass of water and watch the level while the
pump runs: three seconds move a surprising amount of water. Then decide what your own pot needs —
``PUMP_TIME`` is a property of your pump and your pot, not of the sketch.

**Challenge.** Add a second safety layer: remember the reading at the last watering and refuse to water
again if it has not changed at all. A stuck sensor and a genuinely dry pot look identical to this
sketch, and that is exactly the failure that kills a plant.

4. Troubleshooting
------------------

**The pump starts the moment the board powers up**

* **Cause:** ``pinMode(OUTPUT)`` ran before the two inputs were written low, so the pin came up in whatever state the latch held.
* **Solution:** Keep the order: both ``digitalWrite(..., LOW)`` lines, then both ``pinMode(..., OUTPUT)`` lines, then ``pumpOff()``.

**The pump never runs, although the monitor says dry**

* **Cause:** The driver is not powered or not connected: ``FI`` on ``D9``, ``BI`` on ``D10``, ``VCC`` on ``5V``, and the pump between ``F0`` and ``B0``.
* **Solution:** Check the four driver connections and the shared ground. Measure ``5V`` at the driver with the pump disconnected; if it collapses when the pump starts, the supply is the problem, not the sketch.

**The board resets as soon as the pump starts**

* **Cause:** The inrush current of the pump pulls the 5 V rail down, and the ESP32 resets with it.
* **Solution:** Keep the pump's wires short and separate from the sensor's, take ``5V`` and ``GND`` from the same header pins, and never let the pump run dry — a dry pump draws more current than a wet one.

**The plant is watered although the soil is wet**

* **Cause:** ``DRY_RAW`` and ``WET_RAW`` are the wrong way round, or ``DRY_ALARM`` is too high.
* **Solution:** Check the percentage in the monitor: a wet blade must show a high number. If it shows a low one, swap the two calibration constants.

**The pump runs but no water arrives**

* **Cause:** Air in the tube, or the tube is on the output side of the pump.
* **Solution:** Prime the tube by running the pump in a glass of water for a few seconds, and check the arrow on the pump body for the outlet.

5. Summary
----------

* A motor driver has a truth table, and **both inputs low** is the state to be in before anything else happens
* The output latch is not trustworthy after a reset: write the safe state before the pins become outputs
* One comparison decides whether to act; a timestamp decides when it may act again
* A blocking ``delay()`` is right when nothing else must run — and wrong when something must
* The reading belongs to the previous lesson: reuse its calibration instead of inventing a second one

Next you give a fan the same treatment, with one addition: the temperature chooses not just *whether*
but *how fast*.
