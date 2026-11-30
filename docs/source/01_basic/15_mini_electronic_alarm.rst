.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _mini_electronic_alarm:

15 Mini Electronic Alarm
========================

This is the last project of the chapter and the first complete **device**. It has an input (the tilt switch), an output (the buzzer), and a state of its own: once the alarm is triggered it keeps sounding until the switch is upright again. Everything you have learned so far appears in these few lines.

In this lesson, you will learn to:

* Combine a sensor and an actuator into one device
* Keep a state in a variable and act on the **transition** into that state
* Generate a two-tone siren with ``tone()``
* Read a small state machine and explain why it is written the way it is

1. Setup
--------

**What You Need**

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
    *   - :ref:`cpn_tilt_switch`
        - \-

**Software Requirements**

Same as in the first project of this chapter: **Arduino IDE 2.x**, the **Arduino ESP32 Boards** package, the board **Arduino Nano ESP32**, Serial Monitor at **115200 baud**.

**Wiring**

The tilt switch on ``D5`` is the trigger, the passive buzzer on ``D8`` — driven through the transistor, as in the mini piano project — is the alarm. With the **flat side of the S8050 facing you and its legs pointing down**, the left leg is the emitter, the middle leg is the base and the right leg is the collector.

.. list-table::
    :widths: 30 30 40
    :header-rows: 1

    *   - Connection
        - Component
        - Note
    *   - ``3V3``
        - 10 kohm resistor, first leg
        - pull-up for the tilt switch
    *   - 10 kohm resistor, second leg
        - ``D5``
        - same node as the switch leg
    *   - ``D5``
        - tilt switch, first leg
        - 10 kohm pull-up to ``3V3``, the internal pull-up is on as well
    *   - tilt switch, second leg
        - ``GND``
        - the switch closes while it is tilted
    *   - ``3V3``
        - buzzer ``+`` leg
        - use the ``5V`` pin for a louder alarm
    *   - buzzer ``-`` leg
        - S8050 **collector**
        - right leg with the flat side facing you
    *   - S8050 **emitter**
        - ``GND``
        - left leg, marked with the arrow
    *   - ``D8``
        - 1 kohm resistor -> S8050 **base**
        - middle leg

.. The wiring diagram of this project is not drawn yet. When the picture is ready,
.. save it as /img/wiring/wiring_alarm.png and replace this comment with:
..
.. image:: /img/wiring/wiring_alarm.png
    :width: 100%
    :align: center

.. note::

    The sketch plays two alternating frequencies, which only a **passive** buzzer can do.
    If you use the active buzzer instead, replace the two ``tone()`` calls with
    ``digitalWrite(BUZZER_PIN, HIGH)`` and ``digitalWrite(BUZZER_PIN, LOW)``.

2. Code
-------

#. Open ``15_mini_electronic_alarm.ino`` (**File > Open**, folder ``01_basic/15_mini_electronic_alarm``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud**, then tilt the switch.

.. literalinclude:: ../_code/01_basic/15_mini_electronic_alarm/15_mini_electronic_alarm.ino
   :language: cpp
   :linenos:

**How It Works**

* The device has exactly two states: *armed and quiet* and *alarm sounding*. The variable ``alarmOn`` stores which of the two is active, and it is declared outside ``loop()`` so that it survives from one pass to the next — the same technique as ``ledState`` in the toggle switch project.
* ``tilted && !alarmOn`` and ``!tilted && alarmOn`` are the two **transitions**. They are the only places where the state changes. The sketch therefore prints the message once per event instead of hundreds of times, and the siren does not restart on every pass.
* Inside the alarm state the sketch alternates between two frequencies with ``tone()``. ``tone()`` with a new frequency simply replaces the old one, so two lines and two short delays are enough for a convincing siren.
* ``noTone()`` in ``setup()`` and when the alarm ends makes sure the buzzer is really silent. Without it, a tone that was started once could keep playing.
* The short ``delay(100)`` after the switch returns to upright is the same contact debounce you already met at the tilt switch — a mechanical switch never closes cleanly.

3. Experiment
-------------

**Make it yours.** One value at a time, then upload again.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - tilt the switch
        - the alarm sounds in a two tone siren - that is ``TONE_LOW`` alternating with ``TONE_HIGH``
    *   - ``TONE_LOW`` ``800`` → ``300``
        - a much deeper siren, and the alarm feels different
    *   - ``TONE_HIGH`` ``1200`` → ``2400``
        - a shriller alarm: high frequencies cut through a room
    *   - swap the two tone values
        - the siren sweeps the other way


.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Try this
        - What happens
    *   - Change ``TONE_LOW`` and ``TONE_HIGH`` to ``400`` and ``600``
        - A deeper, less urgent siren
    *   - Use ``1000`` and ``2000``
        - A piercing alarm, useful to test how annoying a device can be
    *   - Remove the transition conditions and use ``if (tilted)`` only
        - The Serial Monitor fills with the same message and the siren stutters
    *   - Add a second tilt switch on ``D6`` and trigger the alarm from either switch
        - Two sensors, one device — combine the two readings with ``||``
    *   - Add a blinking LED on ``D2`` while the alarm sounds
        - A device that warns in two ways at once

**Challenge.** Turn the alarm into a "door alarm" with a memory: after it has been triggered once, it stays quiet but shows a red LED until you tilt the switch a second time to acknowledge it. You have just built a state machine with three states.

4. Troubleshooting
------------------

**The alarm sounds all the time**

* **Cause:** The tilt switch is connected with the wrong orientation, or its second leg reaches ``3V3`` instead of ``GND``.
* **Solution:** Check both legs. With the pull-up on the pin, only a connection to ``GND`` is correct; the switch must read ``HIGH`` while it lies upright.

**The alarm cannot be switched off**

* **Cause:** ``alarmOn`` is never reset, for example because the second ``if`` was changed to ``tilted`` as well.
* **Solution:** Keep the two conditions mirrored: one for tilted and not yet alarming, one for upright and still alarming.

**Only a click is heard instead of a siren**

* **Cause:** The active buzzer is in the circuit; it cannot play two frequencies.
* **Solution:** Use the passive buzzer, or follow the note above and replace the ``tone()`` calls with ``digitalWrite()``.

**The siren stops and starts in a strange rhythm**

* **Cause:** The two ``delay(150)`` calls inside the alarm block are much longer than the ``delay(20)`` of the quiet state, so the sketch reacts slowly while it is alarming.
* **Solution:** This is intended: while the alarm sounds, the board does not have to watch anything else. If it should, replace the delays with ``millis()``, exactly as you will do in the coming chapters.

5. Summary
----------

You have built your first complete device. It has an input, an output, a state and a behaviour that a user can understand without reading the code.

* A device is more than a circuit: it has states, and it moves between them on events
* Keeping a state in a variable outside ``loop()`` is what turns a reaction into a behaviour
* A transition condition such as ``tilted && !alarmOn`` reacts exactly once per event
* ``tone()`` and ``noTone()`` turn the passive buzzer into a siren, a melody or a simple beep

One lesson is left in this chapter, and it is the first one that reads two things at
once: a joystick, which is two potentiometers and a push button in a single module.
