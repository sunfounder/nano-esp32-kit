.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _make_some_noise:

09 Make Some Noise
==================

The switch of the previous project is still on the breadboard, and it works. This time the load is
something you can hear: a buzzer, which pulls more current than an LED and would sit right at the
20 mA limit of a pin. The transistor carries it instead, exactly as before.

In this lesson, you will learn to:

* Tell an **active** buzzer from a passive one, and drive the active one with ``digitalWrite()``
* Put the transistor switch of the previous project to work on a different load
* Build simple beep patterns with your own function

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

One 1 kohm resistor for the base. The buzzer is the **active** one.

**Software Requirements**

The one-time setup is described on :doc:`/get_start/first_run`: the Arduino IDE, the board
package, the board **Arduino Nano ESP32** and the Serial Monitor at **115200 baud**. This project
needs nothing beyond it, and no extra library.

**Wiring**

The buzzer hangs between ``3V3`` and the collector of the transistor, and the base is driven by
``D8`` through the 1 kohm resistor. With the **flat side of the S8050 facing you and its legs
pointing down**, the left leg is the emitter, the middle leg is the base and the right leg is the
collector.

.. list-table::
    :widths: 30 30 40
    :header-rows: 1

    *   - Connection
        - Component
        - Note
    *   - ``3V3``
        - buzzer ``+`` leg
        - the leg marked with a ``+``
    *   - buzzer ``-`` leg
        - S8050 **collector**
        - right leg with the flat side facing you
    *   - S8050 **emitter**
        - ``GND``
        - left leg, the one with the arrow
    *   - ``D8``
        - 1 kohm resistor -> S8050 **base**
        - middle leg

.. image:: /img/wiring/wiring_buzzer_transistor.png
    :width: 100%
    :align: center
    :alt: Breadboard with a transistor and a buzzer, wired to D8, 3V3 and GND

The wiring is the same as in the previous project except for the load: the buzzer takes the place
the LED had, between the supply and the collector.

.. note::

    **The kit has two buzzers, and they are almost the same size.** The case does not tell them
    apart; three other things do:

    * **The back.** The **passive** buzzer has an exposed circuit board on its back. The **active**
      one is sealed closed.
    * **The marking.** The active buzzer is polarised, so it carries a ``+`` next to one pin. The
      passive one has no polarity and no ``+``.
    * **The quick test.** Give an active buzzer 5 V and it tones by itself; a passive one only
      clicks.

    This project uses the **active** one. The passive one belongs to the mini piano.

    **Why it sounds a little quiet.** These buzzers are rated for 5 V, and they run on 3.3 V here.
    Because the transistor carries the current, you may move the ``+`` leg to the **5V** pin of the
    expansion board header instead (the board must be powered over USB for that) and the sound
    becomes noticeably louder.

2. Code
-------

#. Open ``09_make_some_noise.ino`` (**File > Open**, folder ``01_basic/09_make_some_noise``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud** to see which pattern is playing.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

.. literalinclude:: ../_code/01_basic/09_make_some_noise/09_make_some_noise.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 1.5 s, D8 as output and low,
                           print "Make Some Noise", one short chirp
   loop      ->  print "One short beep"     beep(100 ms on, 700 ms off)
             ->  print "Two short beeps"    beep(100, 100), beep(100, 700)
             ->  print "One long beep"      beep(600, 700)
             ->  print "S O S  (...)"       3 short, pause, 3 long, pause, 3 short
             ->  wait 1.5 s, then start over

**How It Works**

* An **active** buzzer contains its own oscillator. It only has to be switched on and off, so
  ``digitalWrite()`` is enough — no frequency has to be generated. A **passive** buzzer contains only
  the membrane, which is why the next project needs ``tone()`` for it.
* The transistor works exactly as in the previous project: the pin supplies 2.6 mA of base current,
  the transistor multiplies it by its gain, and the buzzer current flows from ``3V3`` through the
  buzzer and the collector to ``GND``. Only the load changed — which is the point of last lesson's
  circuit.
* ``beep(onTime, offTime)`` wraps one beep into a function. The patterns in ``loop()`` then read like
  sheet music: one short beep, two short beeps, one long beep, and the S-O-S signal in the last
  block.
* The name of a pattern is printed **before** it plays, because the line and the sound belong
  together: while you read "One long beep", you hear the long one.

**Expected result**

.. code-block:: text

   Make Some Noise
   One short beep
   Two short beeps
   One long beep
   S O S  (three short, three long, three short)
   One short beep

The first line comes from ``setup()``, together with a single chirp that has no line of its own.
Then one name per pattern, each followed by its beeps, and after the S-O-S block the sketch waits a
second and a half before it starts again — one full round takes about eleven seconds.

3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and listen.

.. list-table::
    :widths: 44 56
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``SHORT_BEEP`` ``100`` → ``30``
        - a click rather than a beep: this number is how long the buzzer is on
    *   - ``LONG_BEEP`` ``600`` → ``1500``
        - a long, siren-like note, and the whole pattern feels slower
    *   - swap the two values of ``SHORT_BEEP`` and ``LONG_BEEP``
        - the rhythm changes shape without changing the total length
    *   - the buzzer's ``+`` leg from ``3V3`` to ``5V``
        - exactly the same pattern, clearly louder
    *   - pull the resistor out of ``D8``
        - silence with a click at the very start: the base is left floating, so the transistor
          never switches on
    *   - swap in the passive buzzer and upload the sketch unchanged
        - a click for each beep, no tone at all: a passive buzzer needs a frequency, which the next
          project gives it

**Try it yourself.** No upload needed. Listen to the S-O-S block and count: three short, three long,
three short. Then look at the code and find the three loops that do it — the pauses are the
``150`` and the ``200`` in the ``delay()`` calls, and they are what make the signal readable, not the
beeps themselves.

**Challenge.** Compose a five-note melody with ``beep()`` and let it repeat once every ten seconds.
Write the melody as a list of durations at the top of the sketch, so the tune can be changed without
touching the code below it.

4. Troubleshooting
------------------

**No sound at all, not even a click**

* **Cause:** The transistor is inserted the wrong way round, so the emitter and collector are exchanged and the base has no effect.
* **Solution:** Check the three legs against the table: flat side facing you, left leg (with the arrow) to ``GND``, middle leg through the resistor to ``D8``, right leg to the buzzer.

**No sound, and the transistor is marked S8550**

* **Cause:** A PNP transistor is in an NPN circuit. In this wiring it never switches on, so the buzzer gets no current at all.
* **Solution:** Swap in an S8050. The two parts look the same; compare the printing on the flat face. The S8550 stays in the box for now.

**A click for every beep, but no tone**

* **Cause:** The passive buzzer is in the circuit. It has no oscillator of its own, so a steady voltage makes only the click of the membrane.
* **Solution:** Use the active buzzer — the sealed one, with a ``+`` next to one pin. The passive one gets its frequency in the mini piano project.

**The buzzer sounds continuously**

* **Cause:** The buzzer's ``-`` leg is connected to ``GND`` instead of the collector, so it is always powered.
* **Solution:** Move the ``-`` leg to the collector of the transistor; only then can the transistor interrupt the current.

**The sound is very quiet**

* **Cause:** The buzzer is powered from ``3V3`` while it is rated for 5 V.
* **Solution:** Connect its ``+`` leg to the ``5V`` pin of the expansion board header, as described in the note above.

**The board resets when the buzzer starts**

* **Cause:** A buzzer with a high current draw pulls the 3.3 V rail down when it is switched on.
* **Solution:** Power the buzzer from the 5 V pin and keep the wires short. If it still happens, add one of the 100 nF capacitors from the kit between the 5 V and the GND rails of the breadboard.

5. Summary
----------

You have added an electronic switch to your toolbox. Any load that is too large for a pin — a buzzer, a lamp, a motor, a relay — can now be controlled.

* A transistor lets a small current from a pin switch a much larger current
* Emitter to ``GND``, collector to the load, base through a resistor to the pin: the classic low-side switch
* An active buzzer only needs to be switched on and off, no frequency has to be generated
* Your own function ``beep(onTime, offTime)`` turns timing values into music
* The kit has both buzzer types; which one is in the circuit decides whether the sketch needs a frequency

The next project makes real music with the **passive** buzzer: it has no oscillator of its own, so the board has to create the frequency — and the kit has three buttons waiting to become piano keys.
