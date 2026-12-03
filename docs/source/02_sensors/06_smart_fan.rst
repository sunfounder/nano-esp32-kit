.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

06 Smart Fan
============

*You will make a fan run at three speeds, chosen by the temperature, in one
direction only.*

In this lesson, you will build:

* reuse the thermistor of chapter 1 as the input of a controller
* turn a temperature into three clear steps, so the behaviour is easy to follow
* drive a motor in one direction only, and keep the direction pin out of the way
* switch a PWM output off again — that is a duty of zero, not a ``digitalWrite()``
* keep the border between two steps quiet with a dead band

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
shared ground. The fan's red wire goes to ``B0`` and its black wire to ``F0``: with
that polarity the air blows away from the board. Swap the two wires and the fan blows
the other way — nothing else has to change, because the driver only ever drives one
direction.

2. Code
-------


Open the sketch of this lesson, ``02_sensors/06_smart_fan/06_smart_fan.ino``, and
upload it.
**The temperature comes from chapter 1.** The same divider, the same beta equation;
only the sensor pin changed:

Four readings are averaged first, because a single ADC sample of a divider is a
little noisy. The result is checked before it is used — a disconnected thermistor
gives a reading that translates to a nonsense temperature, and the sketch says so
instead of spinning the fan.

**The controller is three steps, deliberately.** A smooth curve looks elegant on
paper and is impossible to explain at a glance:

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
        - slower, but not half: about 80% of full speed
    *   - ``FULL_TEMP`` (35 °C) and above
        - ``FULL_DUTY`` (255)
        - full speed

**A border needs a dead band.** A step is *entered* at its threshold and *left* one
degree lower, which is what ``HYST`` does. Without it, a temperature that sits
exactly on 25.0 °C makes the fan switch on and off every second, and the
monitor scrolls with alternating lines. A temperature that changes slowly crosses
every border, so every border needs one.

**Switching the fan off is a duty of zero.** ``analogWrite()`` hands the pin to a
PWM channel inside the chip, and from that moment the pin follows that channel only.
``digitalWrite()`` still writes the GPIO output latch, but the pin no longer listens
to it — so a sketch that stops a motor with ``digitalWrite(pin, LOW)`` leaves it
running at the last duty while the monitor happily prints "off". ``fanOff()``
therefore writes ``analogWrite(MOTOR_FI, 0)``.

**Why the frequency is raised to 20 kHz.** ``analogWrite()`` starts at 1 kHz, which
is inside the range you can hear, and a small fan turns it into a whine you will
notice more than the airflow. ``analogWriteFrequency(20000)`` moves the switching
above the audible range. It is a global setting in this core, so it is done once in
``setup()``.

**One direction means one pin stays low.** ``BI`` is never used after
initialisation, so the fan cannot reverse. The safety block is the same as the last
lesson: the latch is written low before the pins become outputs.

The sketch of this lesson is listed below in full. Read it top to bottom once, then
come back to the experiment.

.. literalinclude:: ../_code/02_sensors/06_smart_fan/06_smart_fan.ino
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
        - the fan spins up as the temperature passes 25 degrees
    *   - ``OFF_TEMP`` ``25.0`` → ``28.0``
        - the fan only starts in a genuinely warm room, so it stays quiet at 26 or 27 degrees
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
    *   - change the ``200`` to ``60``
        - the middle step becomes almost inaudible; the full step is unchanged
    *   - cover the fan blade for a second
        - the speed stays commanded, the airflow just stops — that is the difference
          between a command and a measurement
    *   - change ``fanOff()`` back to ``digitalWrite(MOTOR_FI, LOW)``
        - the fan never stops once it has spun, although the monitor says "off": the
          pin belongs to the PWM channel now and the GPIO write is ignored
    *   - remove the dead band — ``celsius < OFF_TEMP - HYST`` → ``celsius < OFF_TEMP``
        - with the temperature just above 25 °C the fan switches on and off every
          second, and the two words alternate down the monitor

**Challenge.** Add a fourth step *below* the middle one — the middle step already sits
at 80 % of full speed, so there is little room above it. Pick the boundaries so that
the fan spends most of its time in the two quiet steps, and hold the thermistor for a
while to see which step it settles in.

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

**The fan keeps running although the Serial Monitor prints "off".**
 * *Cause:* something switched the pin off with ``digitalWrite()``. Once
   ``analogWrite()`` has put ``MOTOR_FI`` on a PWM channel, a GPIO write does not
   reach it any more.
 * *Solution:* switch it off with a duty of zero, ``analogWrite(MOTOR_FI, 0)``, the
   way ``fanOff()`` in this sketch does. ``digitalWrite()`` is only effective on a
   pin that has never been used with ``analogWrite()``.

**The fan switches on and off every second, without the temperature changing.**
 * *Cause:* the reading sits right on a threshold, and without a dead band a small
   noise in the measurement is enough to cross the border in both directions.
 * *Solution:* keep the dead band — ``HYST`` — and leave it at one degree or more.

5. Summary
----------

* A thermistor and a resistor are all the input this controller needs.
* Three steps are easier to explain, and to test, than a smooth curve.
* A PWM output is switched off with a duty of zero; ``digitalWrite()`` stops
  reaching a pin once ``analogWrite()`` has taken it.
* A dead band at every threshold keeps a controller from flapping between two steps.
* Keeping one direction pin low is the simplest way to make a fan safe.

Next you will turn to a module that answers a different question: not *how warm is
it*, but *how is the board lying, and is it moving*.
