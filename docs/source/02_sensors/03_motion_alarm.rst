.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

03 Motion Alarm
===============

*You will make a buzzer sound once when someone moves, then stay quiet for a moment instead of retriggering ten times.*

In this lesson, you will build:

* read a PIR sensor, whose output is a single digital yes/no
* turn one trigger into a fixed-length alarm, without blocking the sketch
* add a cool-down, so repeated triggers do not repeat the alarm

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
    *   - :ref:`cpn_buzzer`
        - \-
    *   - :ref:`cpn_transistor`
        - \-
    *   - :ref:`cpn_pir`
        - \-

**Software Requirements**

No library is needed: the PIR output is a digital pin.

**Wiring**

The PIR module takes ``VCC`` on ``5V``, ``GND`` on ``GND`` and its output on
``D5``. The buzzer goes to ``D8``, through the S8050 transistor.

2. Code
-------


Open the sketch of this lesson, ``nanoesp32code/02_sensors/03_motion_alarm/03_motion_alarm.ino``, and
upload it.
**The sensor is digital, and that changes the code.** Unlike the photoresistor, a
PIR has already made the decision for you: its output is ``HIGH`` while it sees
movement. There is no threshold to choose and no number to print:

**One trigger, one alarm of fixed length.** The alarm should not last as long as the
person keeps moving. Start it on a rising edge, then let a timer end it:

**A cool-down keeps the alarm meaningful.** Without it, a person walking past the
sensor for ten seconds restarts the alarm a dozen times. Recording *when the alarm
last ended* is enough:

**Why not use** ``delay()`` **here?** Because the loop also has to keep reading the
sensor and the clock. A blocking alarm would freeze the sketch for its whole length,
and the cool-down would stop working:

The sketch of this lesson is listed below in full. Read it top to bottom once, then
come back to the experiment.

.. literalinclude:: ../_code/02_sensors/03_motion_alarm/03_motion_alarm.ino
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
    *   - wave a hand in front of the PIR
        - the buzzer sounds for a moment, then stops by itself
    *   - wait 30 seconds after RESET, then wave
        - the first 30 seconds are warm-up: nothing triggers until then
    *   - cover the PIR with a cup and wave
        - nothing happens - the sensor sees heat, not motion in the air
    *   - ``BUZZER_PIN`` ``D8`` → ``D6``
        - silence: the code now plays a pin that has nothing on it


.. list-table::
    :widths: 40 60
    :header-rows: 1

    *   - Try this
        - What to watch for
    *   - wave a hand in front of the sensor
        - one alarm, of the length set by ``ALARM_TIME``
    *   - keep waving for ten seconds
        - still one alarm — that is the rising-edge rule
    *   - wave again straight after the alarm stops
        - nothing happens until the cool-down has passed
    *   - set ``COOLDOWN`` to ``0``
        - now every movement starts a new alarm, which is the behaviour to avoid

**Challenge.** Add a second mode: if two triggers arrive within five seconds, treat
it as a real intruder and make the alarm twice as long. One trigger is a cat; two in
a row is worth a longer noise.

4. Troubleshooting
------------------

**The alarm fires constantly with nobody in the room.**
 * *Cause:* a PIR needs 30 to 60 seconds to settle after power-up, and it is very
   sensitive to warm air and sunlight.
 * *Solution:* ignore the output for the first minute, keep it away from windows and
   air vents, and turn the sensitivity potentiometer down.

**The alarm never fires.**
 * *Cause:* the module's output polarity, or the enable pin left floating on a module
   that has one.
 * *Solution:* print ``digitalRead`` and wave your hand; if the number never changes,
   check ``VCC`` on ``5V`` and the output on ``D7``.

**The alarm restarts while the person is still moving.**
 * *Cause:* the trigger is being treated as a level instead of an edge.
 * *Solution:* use the ``motion && !alarmOn`` pair — it only fires when the state
   changes from quiet to moving.

5. Summary
----------

* A digital sensor hands you the decision; the work moves to the timing.
* A rising edge starts one alarm, no matter how long the movement lasts.
* A cool-down is what separates a usable alarm from a nuisance.

This closes the sensor chapter. You have now used a divider, a protocol, a bus, a
distance pulse and a digital trigger — and every one of them ended in the same shape:
read, decide, act.
