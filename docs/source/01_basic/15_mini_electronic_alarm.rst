.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _mini_electronic_alarm:

15 Mini Electronic Alarm
========================

This is the first complete **device** of the course. It has an input (the tilt switch), an output (the
buzzer), and a state of its own: once the alarm is triggered it keeps sounding until the switch is
upright again. Everything you have learned so far appears in these few lines.

In this lesson, you will learn to:

* Combine a sensor and an actuator into one device
* Keep a state in a variable and act on the **transition** into that state
* Generate a two-tone siren with ``tone()``
* Explain why a small state machine is written the way it is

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
    *   - :ref:`cpn_tilt_switch`
        - \-

The **passive** buzzer, the S8050, one 1 kohm resistor for its base, and the tilt switch. Nothing
else — the pull-up of the switch lives inside the chip.

**Software Requirements**

The one-time setup is described on :doc:`/get_start/first_run`: the Arduino IDE, the board
package, the board **Arduino Nano ESP32** and the Serial Monitor at **115200 baud**. This project
needs nothing beyond it, and no extra library.

**Wiring**

Two sub-circuits that you already know, side by side: the tilt switch on ``D5`` is the trigger, and
the buzzer on ``D8`` is driven through the transistor, as in the mini piano project. With the **flat
side of the S8050 facing you and its legs pointing down**, the left leg is the emitter, the middle
leg is the base and the right leg is the collector.

.. list-table::
    :widths: 30 26 44
    :header-rows: 1

    *   - From
        - To
        - Note
    *   - ``D5``
        - tilt switch, first leg
        - no pull-up resistor: ``INPUT_PULLUP`` in the sketch is the pull-up
    *   - tilt switch, second leg
        - a ``GND`` socket
        - the switch closes while it is tilted
    *   - ``3V3``
        - buzzer ``+`` leg
        - use the ``5V`` pin for a louder alarm
    *   - buzzer ``-`` leg
        - S8050 **collector**
        - right leg with the flat side facing you
    *   - S8050 **emitter**
        - a ``GND`` socket
        - left leg, marked with the arrow
    *   - ``D8``
        - 1 kohm resistor, then S8050 **base**
        - middle leg

.. image:: /img/wiring/wiring_alarm.png
    :width: 100%
    :align: center
    :alt: Breadboard with a tilt switch, a transistor, a buzzer and their resistors, wired to D5, D8, 3V3, 5V and GND

.. note::

    The sketch plays two alternating frequencies, which only a **passive** buzzer can do — the one
    with the exposed circuit board on its back. If you use the active buzzer instead, you hear a
    click per change: replace the two ``tone()`` calls with ``digitalWrite(BUZZER_PIN, HIGH)`` and
    ``digitalWrite(BUZZER_PIN, LOW)`` and accept a single pitch.

2. Code
-------

#. Open ``15_mini_electronic_alarm.ino`` (**File > Open**, folder ``01_basic/15_mini_electronic_alarm``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud**, then tilt the switch.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

.. literalinclude:: ../_code/01_basic/15_mini_electronic_alarm/15_mini_electronic_alarm.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 1.5 s, D8 as output,
                           D5 as input with the internal pull-up, silence the buzzer,
                           print the two prompt lines
   loop      ->  read D5          LOW = tilted
             ->  tilted, and not alarming yet?   alarmOn = true, print "ALARM!"
             ->  upright, and alarming?         alarmOn = false, noTone, print, wait 100 ms
             ->  alarmOn?   tone(800) 150 ms, tone(1200) 150 ms, repeat
                 otherwise  wait 20 ms

**How It Works**

* The device has exactly two states: *armed and quiet* and *alarm sounding*. The variable ``alarmOn``
  stores which of the two is active, and it is declared outside ``loop()`` so that it survives from
  one pass to the next — the same technique as ``ledState`` in the toggle switch project.
* ``tilted && !alarmOn`` and ``!tilted && alarmOn`` are the two **transitions**. They are the only
  places where the state changes. The sketch therefore prints the message once per event instead of
  hundreds of times, and the siren does not restart on every pass.
* Inside the alarm state the sketch alternates between two frequencies with ``tone()``. A new
  ``tone()`` on the same pin simply replaces the old one, so two lines and two short delays are
  enough for a convincing siren.
* The buzzer keeps sounding by itself — ``tone()`` runs in the background — but the sketch still has
  to keep the two pitches alternating, which is what the two ``delay(150)`` calls do.
* ``noTone()`` in ``setup()`` and when the alarm ends makes sure the buzzer is really silent. Without
  it, a tone that was started once could keep playing.
* The short ``delay(100)`` after the switch returns to upright is the same contact debounce you
  already met at the tilt switch — a mechanical switch never closes cleanly.
* Because of those delays, the sketch looks at the switch only about three times per second while the
  alarm sounds: right the switch and it stops within a third of a second. That is the price of
  writing the siren with ``delay()`` — the blink-without-waiting project showed how ``millis()``
  removes that price, and the sensor chapter uses it everywhere.

**Expected result**

.. code-block:: text

   Mini Electronic Alarm is armed
   Tilt the switch to sound the alarm.
   ALARM! The switch was tilted.
   The switch is upright again - alarm stopped.
   ALARM! The switch was tilted.

The two prompt lines come from ``setup()``. Then one line per event, and while the alarm is on you
hear 800 Hz and 1200 Hz alternating, four times per second. The Serial Monitor stays quiet during the
alarm — it has nothing to add, the device is already telling you something louder.

3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and listen.

.. list-table::
    :widths: 44 56
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``TONE_LOW`` ``800`` → ``300``
        - a much deeper siren; the alarm sounds more like a machine than a warning
    *   - ``TONE_HIGH`` ``1200`` → ``2400``
        - a shriller alarm — high frequencies cut through a room
    *   - swap the two tone values
        - the siren sweeps the other way: it now falls instead of rising
    *   - both to ``400`` and ``600``
        - a deep, calm two-tone signal, closer to a door chime than an alarm
    *   - remove the transition conditions and use ``if (tilted)`` only
        - the monitor fills with the same line and the siren stutters, because the state is no
          longer remembered
    *   - replace the two ``tone()`` calls with ``digitalWrite(BUZZER_PIN, HIGH)`` and ``LOW``, and
          use the active buzzer
        - a single-pitch beeping alarm instead of a siren

**Try it yourself.** No upload needed. Tilt the switch and right it again immediately: the alarm stops
a moment later, not instantly. Count how long it takes — that delay is the ``delay(150)`` block plus
the debounce, and it is the difference between a sketch that waits and a sketch that watches.

**Challenge.** Turn the alarm into a "door alarm" with a memory: after it has been triggered once, it
stays quiet but shows a red LED until you tilt the switch a second time to acknowledge it. You have
just built a state machine with three states.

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

**No sound at all, and the monitor still reports the alarm**

* **Cause:** The transistor is the wrong way round, or the buzzer's ``-`` leg is on ``GND`` instead of the collector — the same two mistakes as in the make-some-noise project.
* **Solution:** Flat side facing you: left leg (arrow) to ``GND``, middle leg through the 1 kohm resistor to ``D8``, right leg to the buzzer's ``-`` leg.

**The siren stops and starts in a strange rhythm**

* **Cause:** The two ``delay(150)`` calls inside the alarm block are much longer than the ``delay(20)`` of the quiet state, so the sketch reacts slowly while it is alarming.
* **Solution:** This is intended: while the alarm sounds, the board does not have to watch anything else. If it should, replace the delays with ``millis()``, as the blink-without-waiting project did.

5. Summary
----------

You have built your first complete device. It has an input, an output, a state and a behaviour that a
user can understand without reading the code.

* A device is more than a circuit: it has states, and it moves between them on events
* Keeping a state in a variable outside ``loop()`` is what turns a reaction into a behaviour
* A transition condition such as ``tilted && !alarmOn`` reacts exactly once per event
* ``tone()`` and ``noTone()`` turn the passive buzzer into a siren, a melody or a simple beep
* A sketch that spends its time in ``delay()`` cannot watch anything else — which is exactly what the previous project solved

One lesson is left in this chapter, and it is the first one that reads two things at once: a
joystick, which is two potentiometers and a push button in a single module.
