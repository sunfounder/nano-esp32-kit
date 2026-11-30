.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

07 Smart Fan
============

*You will make a fan run at three speeds, chosen by the temperature, in one
direction only.*

In this lesson, you will build:

* reuse the thermistor of chapter 1 as the input of a controller
* turn a temperature into three clear steps, so the behaviour is easy to follow
* drive a motor in one direction only, and keep the direction pin out of the way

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
    *   - :ref:`cpn_resistor`
        - \-
    *   - :ref:`cpn_transistor`
        - \-
    *   - :ref:`cpn_motor`
        - \-
    *   - Fan Blade
        - \-
    *   - :ref:`cpn_thermistor`
        - \-

**Software Requirements**

No library is needed: the thermistor is an analog sensor, and the driver takes a
PWM signal.

**Wiring**

The thermistor sits in a divider with the 10 kohm resistor and goes to ``A1``. The
driver takes ``D9`` on ``FI`` and ``D10`` on ``BI``, ``5V`` on ``VCC`` and the
shared ground, with the fan between ``F0`` and ``B0``.

2. Code
-------


Open the sketch of this lesson, ``nanoesp32code/02_sensors/07_smart_fan/07_smart_fan.ino``, and
upload it.
**The temperature comes from chapter 1.** The same divider, the same beta equation;
only the sensor pin changed:

Four readings are averaged first, because a single ADC sample of a divider is a
little noisy. The result is checked before it is used — a disconnected thermistor
gives a reading that translates to a nonsense temperature, and the sketch says so
instead of spinning the fan.

**The controller is three steps, deliberately.** A smooth curve looks elegant on
paper and is impossible to explain at a glance:

**One direction means one pin stays low.** ``BI`` is never used after
initialisation, so the fan cannot reverse. The safety block is the same as the last
lesson: the latch is written low before the pins become outputs.

The sketch of this lesson is listed below in full. Read it top to bottom once, then
come back to the experiment.

.. literalinclude:: ../_code/02_sensors/07_smart_fan/07_smart_fan.ino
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
    *   - hold the thermistor between two fingers
        - the fan spins up as the temperature passes 30 degrees
    *   - ``OFF_TEMP`` ``30.0`` → ``25.0``
        - the fan starts earlier and runs almost always in a warm room
    *   - ``FULL_TEMP`` ``35.0`` → ``40.0``
        - the fan creeps up more slowly and reaches full speed much later
    *   - blow on the thermistor
        - the speed drops: it responds to temperature, not to moving air


.. list-table::
    :widths: 40 60
    :header-rows: 1

    *   - Try this
        - What to watch for
    *   - pinch the thermistor between two fingers
        - the temperature rises, the fan steps up, the word changes
    *   - change ``OFF_TEMP`` to ``26``
        - the fan starts at room temperature and never goes quiet
    *   - change the ``128`` to ``60``
        - the middle step becomes almost inaudible; the full step is unchanged
    *   - cover the fan blade for a second
        - the speed stays commanded, the airflow just stops — that is the difference
          between a command and a measurement

**Challenge.** Add a fourth step between half and full, and pick the boundaries so
that the fan spends most of its time in the quiet steps.

4. Troubleshooting
------------------

**The fan never spins, although the Serial Monitor shows a rising temperature.**
 * *Cause:* the driver's direction pins or its supply are wrong.
 * *Solution:* check ``FI`` on ``D9``, ``BI`` on ``D10``, ``VCC`` on ``5V`` and the
   shared ground.

**The reported temperature is far off, sometimes below zero.**
 * *Cause:* the thermistor and the 10 kohm resistor are swapped in the divider.
 * *Solution:* the resistor goes towards ``3V3``, the thermistor towards ``GND``, and
   the junction to ``A1``.

**The fan starts at full speed when the board powers up.**
 * *Cause:* ``pinMode(OUTPUT)`` before the latch was written low.
 * *Solution:* the five-line block in ``setup()`` — same rule as the previous lesson.

5. Summary
----------

* A thermistor and a resistor are all the input this controller needs.
* Three steps are easier to explain, and to test, than a smooth curve.
* Keeping one direction pin low is the simplest way to make a fan safe.

Next you will turn to a module that answers a different question: not *how warm is
it*, but *how is the board lying, and is it moving*.
