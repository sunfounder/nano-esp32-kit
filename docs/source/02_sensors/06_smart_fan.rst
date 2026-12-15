.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _smart_fan:

06 Smart Fan
============

*You will make a fan run at three speeds, chosen by the temperature, in one direction only.*

The temperature controller in this lesson is the first one that *chooses* instead of
*switching*: the reading selects one of three speeds, and the fan holds that speed until the
temperature has moved far enough to justify the next one. Along the way it settles two
questions the earlier PWM lessons did not have to ask — how to stop a motor that a PWM channel has
taken over, and why a border between two speeds needs a gap.

In this lesson, you will build:

* turn a thermistor reading into a temperature, with the maths from chapter 1
* pick one of three speeds with a dead band at each border
* stop a PWM output with a duty of zero, because ``digitalWrite()`` no longer reaches it
* drive a motor from the H-bridge of the last lesson, in one direction only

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
    *   - :ref:`cpn_resistor`
        - \-
    *   - :ref:`cpn_thermistor`
        - \-
    *   - :ref:`cpn_ta6586`
        - \-
    *   - :ref:`cpn_motor`
        - \-
    *   - Fan blade
        - \-

The **10 kohm NTC thermistor** and its 10 kohm resistor, the **TA6586** chip from the last lesson,
the small DC motor with its **propeller** pressed on, and one 100 nF capacitor if you want the supply
to stay quiet while the fan starts.

**Software Requirements**

No library is needed: the thermistor is an analog sensor, and the driver takes a PWM signal.

**Wiring**

The thermistor is the lower leg of a divider, exactly as in chapter 1, and its junction goes to ``A1``.
The chip takes its two inputs from the board, its supply from ``5V``, and the fan hangs between its two
output nodes.

.. image:: /img/wiring/wiring_smart_fan.png
    :width: 100%
    :align: center
    :alt: Thermistor divider on A1 with a 10 kohm resistor to 3V3, the TA6586 straddling the centre channel with D9 on FI and D10 on BI, 5V on VCC, ground on GND, and the fan between its two output sides

.. figure:: img/schematic_fan.png
   :width: 100%
   :align: center
   :alt: Schematic of the TA6586 with pin 1 beside the notch: pin 1 BI to D10, pin 2 FI to D9,
         pin 3 GND, pin 4 VCC to 5V, pins 8 and 7 joined as one node for the fan's red wire,
         pins 6 and 5 joined for its black wire, and the thermistor divider on A1

   The chip in its own pin order — pin 1 is beside the notch — with the fan between the two output
   nodes and the thermistor divider feeding ``A1``.

.. list-table::
    :widths: 26 26 48
    :header-rows: 1

    *   - From
        - To
        - Note
    *   - ``3V3``
        - 10 kohm resistor
        - the fixed leg of the divider, on top
    *   - other leg of the resistor
        - ``A1`` **and** the thermistor
        - all three in the same row
    *   - other leg of the thermistor
        - a ``GND`` socket
        - no polarity
    *   - ``D9``
        - chip pin **2** (``FI``)
        - the PWM input: this is what sets the speed
    *   - ``D10``
        - chip pin **1** (``BI``)
        - the other direction; it stays ``LOW`` for the whole lesson
    *   - ``5V``
        - chip pin **4** (``VCC``)
        - the fan's supply
    *   - a ``GND`` socket
        - chip pin **3** (``GND``)
        - shared ground
    *   - fan **red** wire
        - chip pins **7** and **8** (``BO``)
        - with this polarity the air blows away from the board
    *   - fan **black** wire
        - chip pins **6** and **5** (``FO``)
        - swap red and black to blow the other way

.. note::

    **Why one direction is enough, and safer.** A fan only ever needs to push air one way, so ``BI``
    stays ``LOW`` and the bridge only ever conducts in one direction. If the wires are swapped the fan
    simply blows the other way — no damage, and nothing in the sketch has to change.

2. Code
-------

#. Open ``06_smart_fan.ino`` (**File > Open**, folder ``02_sensors/06_smart_fan``).
#. Press the propeller onto the motor shaft before the first upload.
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud** and hold the thermistor between two fingers.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

**Expected result**

.. code-block:: text

   Smart Fan
   24.3 C -> fan off
   25.6 C -> fan half
   31.2 C -> fan half
   35.8 C -> fan full
   34.1 C -> fan full
   33.8 C -> fan half

The prompt comes from ``setup()``. After that one line per second: the temperature, then the step the
fan is in. Hold the thermistor and the steps climb; let go and they come back down — and notice that the
fan drops from full to half at 34 °C, one degree **below** the 35 it climbed at. That gap is ``HYST``.
The numbers are illustrative; your room decides which step you see first.

.. literalinclude:: ../_code/02_sensors/06_smart_fan/06_smart_fan.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial, wait 3 s, both driver inputs LOW *before* pinMode,
                           then the two pins as outputs, fanOff(),
                           raise the PWM frequency to 20 kHz
   loop      ->  once a second: average four readings of A1, turn them into a temperature
             ->  nonsense value?  print the hint, stop the fan, say nothing else
             ->  step 0/1/2 by the two thresholds, each with a one-degree dead band
             ->  duty 0 -> fanOff(), otherwise fanSpeed(duty)
             ->  print the temperature and the step

**The temperature comes from chapter 1.** The same divider and the same beta equation; only the pin
changed, and this sketch reads millivolts directly instead of ADC counts:

.. code-block:: cpp

   uint32_t mv = 0;
   for (uint8_t i = 0; i < 4; i++) {
     mv += analogReadMilliVolts(THERMISTOR_PIN);
     delay(5);
   }
   mv /= 4;

   float resistance = 10000.0 * mv / (3300.0 - mv);
   float kelvin = 1.0 / (1.0 / (25.0 + 273.15) + log(resistance / 10000.0) / 3950.0);

Four readings are averaged because a divider on a breadboard is a little noisy. The result is checked
before it is used: a disconnected thermistor produces a nonsense temperature, and the sketch says so
instead of spinning the fan.

**Three steps, deliberately.** A smooth curve looks elegant on paper and is impossible to explain at a
glance. Each step owns one duty:

.. code-block:: cpp

   if (step == 0 && celsius >= OFF_TEMP) {
     step = 1;
   } else if (step == 1 && celsius < OFF_TEMP - HYST) {
     step = 0;
   } else if (step == 1 && celsius >= FULL_TEMP) {
     step = 2;
   } else if (step == 2 && celsius < FULL_TEMP - HYST) {
     step = 1;
   }

.. list-table::
    :widths: 32 26 42
    :header-rows: 1

    *   - Temperature
        - Duty
        - The fan
    *   - below ``OFF_TEMP`` (25 °C)
        - ``0``
        - stands still
    *   - ``OFF_TEMP`` up to ``FULL_TEMP``
        - ``HALF_DUTY`` (200)
        - turning, at about four fifths of full
    *   - ``FULL_TEMP`` (35 °C) and above
        - ``FULL_DUTY`` (255)
        - full speed


``HALF_DUTY`` is not half of anything: below about 200 this motor only buzzes without turning, so 200
is the lowest duty that actually moves air.

**A border needs a dead band.** A step is *entered* at its threshold and *left* one degree lower, which
is what ``HYST`` does. Without it a temperature sitting on 25.0 °C makes the fan switch on and off every
second, and the monitor fills with alternating lines. A slowly changing measurement crosses every
border, so every border needs one.

**Stopping a PWM output is a duty of zero.** ``analogWrite()`` hands the pin to a PWM channel inside the
chip, and from that moment the pin follows that channel. ``digitalWrite()`` still writes the GPIO output
latch, but the pin no longer listens to it — which is why ``fanOff()`` looks like this:

.. code-block:: cpp

   void fanOff() {
     analogWrite(MOTOR_FI, 0);
     digitalWrite(MOTOR_BI, LOW);
   }

A sketch that stops the motor with ``digitalWrite(MOTOR_FI, LOW)`` leaves it running at the last duty
while the monitor happily prints ``off``.

**Why the frequency is raised to 20 kHz.** ``analogWrite()`` starts at 1 kHz, which is inside the range
you can hear, and a small fan turns that into a whine you notice more than the airflow.
``analogWriteFrequency(20000)`` moves the switching above the audible range. It is global for
``analogWrite()`` in this core, so it is set once in ``setup()``.



3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and watch the fan and the monitor.

.. list-table::
    :widths: 44 56
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - hold the thermistor between two fingers
        - the steps climb from ``off`` to ``half`` and, with warm enough fingers, to ``full``
    *   - blow on the thermistor
        - the steps drop: it responds to the sensor, not to the moving air
    *   - ``OFF_TEMP`` ``25.0`` → ``28.0``
        - the fan stays quiet in a warm room and only starts above 28 °C
    *   - ``OFF_TEMP`` ``25.0`` → ``22.0``
        - the fan starts in a cool room and never goes quiet
    *   - ``HALF_DUTY`` ``200`` → ``60``
        - the middle step makes the motor buzz without turning: the duty is below what this fan needs
    *   - ``HYST`` ``1.0`` → ``0.0``
        - the word alternates between ``off`` and ``half`` while the temperature hovers at 25 °C
    *   - ``fanOff()`` back to ``digitalWrite(MOTOR_FI, LOW)``
        - the fan never stops once it has spun, although the monitor says ``off``
    *   - cover the propeller with your hand for a second
        - the printed step does not change: the sketch commands a speed and cannot measure one

**Try it yourself.** No upload needed. Set ``HALF_DUTY`` to 200 and then to 255 and listen: the
difference is small, because a fan's airflow follows the duty only roughly. That is the reason this
lesson has three steps and not ten — the motor cannot tell them apart.

**Challenge.** Add a fourth step *below* the middle one, with a duty just above the point where the
motor starts turning. Find that point experimentally first, then pick the thresholds so the fan spends
most of its time in the two quiet steps.

4. Troubleshooting
------------------

**The monitor prints the thermistor looks disconnected - check 3V3, A1, GND**

* **Cause:** The divider is open: the thermistor's leg is not in the same row as the resistor and the wire to ``A1``, or the resistor does not reach ``3V3``.
* **Solution:** Check the three parts of the divider: resistor to ``3V3``, thermistor to ``GND``, and the junction to ``A1``. Then check that the wire is really in ``A1`` and not one row over.

**The fan never spins, although the temperature climbs**

* **Cause:** The chip is not driving: ``FI`` on pin 2, ``BI`` on pin 1, ``VCC`` on pin 4, ``GND`` on pin 3, and the fan between pins 7/8 and 6/5.
* **Solution:** Check the pin numbers against the figure, then check the fan's own wires: the motor is not a polarity-free part in the sense that it does not care — it cares which way it spins, and the chip only drives when ``BI`` is ``LOW`` and ``FI`` is not.

**The fan keeps running while the monitor says off**

* **Cause:** Something stopped it with ``digitalWrite(MOTOR_FI, LOW)``. Once ``analogWrite()`` has taken the pin, a GPIO write does not reach it.
* **Solution:** Switch it off with a duty of zero, ``analogWrite(MOTOR_FI, 0)``, as ``fanOff()`` does. ``digitalWrite()`` only works on a pin that has never been used with ``analogWrite()``.

**The fan switches between two steps while the temperature stands still**

* **Cause:** ``HYST`` is zero, so the measurement crosses the border in both directions.
* **Solution:** Keep at least one degree of dead band. On a slow quantity like room temperature that is invisible in practice and it removes the flapping.

**The fan whines even at low speed**

* **Cause:** The PWM frequency is still 1 kHz, which is inside the audible range.
* **Solution:** Keep ``analogWriteFrequency(20000)`` in ``setup()``. A fan that is silent at full speed but whines at low speed is hearing the switching, not the motor.

5. Summary
----------

* A thermistor and a resistor are all the input this controller needs
* Three steps are easier to explain, and to test, than a smooth curve
* A PWM output is switched off with a duty of zero; ``digitalWrite()`` stops reaching a pin once ``analogWrite()`` has taken it
* Every border between two steps needs a dead band, or a slow measurement makes the output flap
* Keeping one direction pin low is the simplest way to make a motor safe

Next you turn to a module that answers a different question: not *how warm is it*, but *how is the board
lying, and is it moving*.
