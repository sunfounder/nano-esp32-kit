.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _motion_alarm:

02 Motion Alarm
===============

*You will build an alarm that beeps when someone walks past: the buzzer sounds for two seconds and
then waits, however long the person keeps moving.*

In this lesson, you will build:

* read a PIR sensor, whose output is a single digital yes or no
* turn one trigger into an alarm of fixed length, without blocking the sketch
* add a cool-down, so a person walking past cannot restart the alarm over and over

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
    *   - :ref:`cpn_buzzer`
        - \-
    *   - :ref:`cpn_transistor`
        - \-
    *   - :ref:`cpn_pir`
        - \-

The **passive** buzzer, the S8050 and one 1 kohm resistor for its base, and the PIR module.

**Software Requirements**

No library is needed: the PIR output is a digital pin, and the buzzer is driven with ``tone()``.

**Wiring**

The PIR module has three pins — supply, ground and output — and its output goes to ``D5``. The buzzer
goes to ``D8`` through the transistor, exactly as in the alarm project of chapter 1.

.. list-table::
    :widths: 26 26 48
    :header-rows: 1

    *   - From
        - To
        - Note
    *   - ``3V3``
        - PIR ``VCC``
        - most modules of this size run from 3.3 V
    *   - a ``GND`` socket
        - PIR ``GND``
        - shared ground
    *   - ``D5``
        - PIR ``OUT``
        - ``HIGH`` while the module sees movement
    *   - ``3V3``
        - buzzer ``+`` leg
        - the ``5V`` pin makes it louder
    *   - buzzer ``-`` leg
        - S8050 **collector**
        - flat side facing you: right leg
    *   - S8050 **emitter**
        - a ``GND`` socket
        - left leg, marked with the arrow
    *   - ``D8``
        - 1 kohm resistor, then S8050 **base**
        - middle leg

.. note::

    **Which knob is which.** Turn the module over and hold it exactly as the
    :ref:`component page <cpn_pir>` draws it — you are looking at the back of the board, the sensor
    dome points away from you, and the three pins ``VCC`` ``OUT`` ``GND`` run along the edge nearest
    your hand. The two trimmers are now at the far edge, and the order is fixed:

    * the **left** trimmer is **delay adjustment** — how long the output stays high after a trigger,
      about five seconds at one end and minutes at the other;
    * the **right** trimmer is **distance adjustment** — how far the module looks, a few metres even
      at its shortest setting.

    On the same view the jumper block sits on the **right-hand edge**: the position marked ``L`` is
    the pair nearer the trimmers, ``H`` the pair nearer the ``VCC``/``OUT``/``GND`` edge. Leave the
    jumper on **H**.

    If you are still unsure, one turn settles it: move one trimmer fully anticlockwise and wave a hand
    at a fixed distance. If your hand now has to be much closer, that was the distance knob; if one
    wave keeps the alarm busy for much longer, it was the delay knob.

    Both knobs matter, and the delay is the one that surprises people: at its longest setting the
    module keeps its output high for minutes, so ``COOLDOWN`` in the sketch is not what decides when
    the next trigger arrives — the module is.

    **Then narrow the field with a paper tube.** Roll a tube of paper — a toilet roll is the right
    size — and hold it over the sensor before you test anything. The module now sees one narrow patch
    of the room instead of several metres in every direction, so you can wave inside that patch and
    stay outside it. Without the tube, a doorway, a radiator or somebody walking past behind you sets
    the alarm off, and it is impossible to tell whether the code or the room is at fault.

    **Leave the jumper in H.** In ``H`` the output stays high while somebody keeps moving, so one
    movement produces one alarm; in ``L`` it drops by itself after the delay and the next wave starts
    a second alarm.

2. Code
-------

#. Open ``02_motion_alarm.ino`` (**File > Open**, folder ``02_sensors/03_motion_alarm``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud** and keep still for the first minute.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, D5 as input, D8 as output,
                           silence the buzzer, print the warm-up line, wait 3 s more
   loop      ->  now = millis(), read D5
             ->  no alarm running, D5 HIGH, and the cool-down has passed?
                     start the alarm, remember when
             ->  alarm running and ALARM_TIME has passed?
                     stop it, silence the buzzer, start the cool-down
             ->  alarm running and TONE_STEP has passed?
                     switch to the other tone
             ->  loop again at once - no delay anywhere

**The sensor is digital, and that changes the code.** A PIR has already made the decision: its output
is ``HIGH`` while it sees movement. There is no threshold to pick and no number to print, only a level
to watch. What is left is the timing, and that is where this lesson's work is:

.. code-block:: cpp

   bool motion = digitalRead(PIR_PIN) == HIGH;

**One trigger, one alarm.** The alarm must not last as long as the person keeps moving. So the sketch
starts it on an **edge** — the moment the pin goes from LOW to HIGH — and lets a timestamp end it:

.. code-block:: cpp

   if (!alarmOn && motion && now - lastAlarmEnd >= COOLDOWN) {
     alarmOn = true;
     alarmStart = now;
     Serial.println("motion detected - alarm");
   }

   if (now - alarmStart >= ALARM_TIME) {
     alarmOn = false;
     lastAlarmEnd = now;
     noTone(BUZZER_PIN);
   }

**A cool-down keeps the alarm meaningful.** Without one, a person walking past for ten seconds starts
the alarm again the moment it ends, and the buzzer becomes a background noise nobody hears. Recording
*when the last alarm ended* is enough to keep a real gap between two alarms.

**Why not delay() here?** Because the loop also has to keep reading the sensor and the clock. A
blocking alarm would freeze the sketch for its whole length — the tone would keep sounding, but nothing
could end it early and the cool-down could never start. The two alternating tones are therefore also a
``millis()`` comparison:

.. code-block:: cpp

   if (now - lastTone >= TONE_STEP) {
     lastTone = now;
     highTone = !highTone;
     tone(BUZZER_PIN, highTone ? TONE_HIGH : TONE_LOW);
   }

.. literalinclude:: ../_code/02_sensors/02_motion_alarm/02_motion_alarm.ino
   :language: cpp
   :linenos:

**Expected result**

.. code-block:: text

   Motion Alarm - the module needs about a minute, keep still
   ready - it may still fire a few times while settling
   motion detected - alarm
   alarm over - cooling down

Four lines, and that is the whole story: the prompt pair comes from ``setup()``, then one line when an
alarm starts and one when it ends. The buzzer alternates between 880 Hz and 1320 Hz for two seconds,
then goes quiet for five. Wave your hand during the cool-down and nothing happens; that is the point,
not a fault.

3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and watch the monitor and the buzzer.

.. list-table::
    :widths: 44 56
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - wave a hand in front of the sensor
        - one alarm of two seconds, then silence — however long you keep waving
    *   - wave again straight after the alarm stops
        - nothing happens until the cool-down has passed
    *   - ``COOLDOWN`` ``5000`` → ``0``
        - every movement starts a new alarm: the buzzer becomes background noise
    *   - ``ALARM_TIME`` ``2000`` → ``500``
        - a short chirp instead of an alarm; the cool-down is unchanged
    *   - ``TONE_STEP`` ``180`` → ``20``
        - the two tones blend into one buzzy pitch
    *   - the **delay** knob on the module, turned clockwise
        - fewer alarms per minute: the module holds its output high longer after each trigger,
          so the next rising edge arrives later — not the sketch, the module is the limit
    *   - keep still and wait through the warm-up with the room empty
        - no line appears: the sensor is watching for *changes* in heat, not for heat
    *   - ``PIR_PIN`` ``D5`` → ``D7``, in the sketch only
        - nothing ever triggers, because that pin is not connected to anything

**Try it yourself.** No upload needed. With the paper tube in place, take it away for one test and
count how long it takes before the alarm fires by itself: that is what the module sees without the
tube, and it is the reason the tube is part of the setup rather than a trick.

Then test what the sensor can and cannot see: a thin sheet of paper in front of the tube does **not**
stop the alarm, because infrared passes through paper, while a piece of glass does. That is why a PIR
behind a window is useless, and why the tube has to be open at both ends.

**Challenge.** Add a second stage: if two alarms happen within a minute, make the third one four times
as long. That is an alarm that escalates, and it needs nothing more than a counter and one comparison.

4. Troubleshooting
------------------

**The alarm fires constantly with nobody in the room**

* **Cause:** The module is still settling — during its first minute it can output a few pulses of its own — or it sees a moving heat source: sunlight through a window, a radiator, an air vent.
* **Solution:** Let it settle for a minute after power-up, keep it away from windows and vents, and turn the **distance** knob down until it only covers the area you care about. A paper tube over the sensor does the same job mechanically and more sharply.

**The alarm never fires**

* **Cause:** ``OUT`` is on a different pin than ``D5``, or the module's **delay** knob is turned so far that its output is still high from the last trigger.
* **Solution:** Check the pin first, then turn the delay knob to its shortest setting. Print ``digitalRead(PIR_PIN)`` and wave your hand: if the number never changes, the problem is the wiring, not the code.

**The alarm restarts while the person is still moving**

* **Cause:** The trigger is being treated as a level instead of an edge, or ``COOLDOWN`` is 0.
* **Solution:** Keep the ``!alarmOn && motion`` pair and a cool-down above zero. Only the moment the pin goes HIGH may start an alarm.

**The alarm sounds, but the Serial Monitor says nothing**

* **Cause:** The monitor was opened after the alarm had already started, and the sketch only prints on the two edges.
* **Solution:** Press RESET, wait for ``ready``, then move. Every alarm prints its start and its end.

5. Summary
----------

* A digital sensor hands you the decision; the work moves to the timing
* A rising edge starts one alarm, however long the movement lasts
* A timestamp ends the alarm, and a second timestamp keeps a cool-down
* A cool-down is what separates a usable alarm from a nuisance
* Nothing in the loop waits, so the sensor is still read while the buzzer sounds

Next you measure a distance instead of a state: a sensor that sends a pulse and times how long it
takes to come back.
