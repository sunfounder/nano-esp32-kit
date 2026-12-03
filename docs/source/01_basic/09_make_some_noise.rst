.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _make_some_noise:

08 Make Some Noise
==================

A pin can deliver about 20 mA, and that is enough for an LED but not for a buzzer or a motor. In this project a transistor does the heavy lifting: the pin only gives a small signal, and the transistor switches the larger current of the buzzer.

In this lesson, you will learn to:

* Use an NPN transistor as an electronic switch
* Identify the emitter, the base and the collector of an S8050
* Drive an **active** buzzer with ``digitalWrite()``
* Build simple beep patterns with your own function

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

**Software Requirements**

Same as in the first project of this chapter: **Arduino IDE 2.x**, the **Arduino ESP32 Boards** package, the board **Arduino Nano ESP32**, Serial Monitor at **115200 baud**.

**Wiring**

The buzzer hangs between ``3V3`` and the collector of the transistor; the base is driven by ``D8`` through a 1 kohm resistor. With the **flat side of the S8050 facing you and its legs pointing down**, the left leg is the emitter, the middle leg is the base and the right leg is the collector.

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

.. The wiring diagram of this project is not drawn yet. When the picture is ready,
.. save it as /img/wiring/wiring_buzzer_transistor.png and replace this comment with:
..
.. image:: /img/wiring/wiring_buzzer_transistor.png
    :width: 100%
    :align: center

.. note::

    The buzzers of this kit are rated for 5 V, so they sound a little quiet on the 3.3 V rail.
    Because the transistor carries the current, you may connect the ``+`` leg of the buzzer to the
    **5V** pin of the expansion board header instead (the board must be powered over USB for that).
    The sound becomes noticeably louder.

2. Code
-------

#. Open ``08_make_some_noise.ino`` (**File > Open**, folder ``01_basic/08_make_some_noise``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud** to see which pattern is playing.

.. literalinclude:: ../_code/01_basic/08_make_some_noise/08_make_some_noise.ino
   :language: cpp
   :linenos:

**How It Works**

* An **active** buzzer contains its own oscillator. It only has to be switched on and off, so ``digitalWrite()`` is enough — there is no need to generate a frequency.
* A pin may deliver about 20 mA. A buzzer draws more than that and would overload the pin, so the transistor is placed between the buzzer and ``GND``. The pin only supplies the base current: ``(3.3 V - 0.7 V) / 1 kohm = 2.6 mA``.
* The transistor multiplies that small current. An S8050 has a current gain of roughly 100, so 2.6 mA at the base lets more than 100 mA flow from the collector to the emitter — plenty for a buzzer, a relay coil or a small motor.
* The transistor is used on the **low side**, between the load and ``GND``. The emitter therefore goes to ``GND``, the collector to the load, and the load's other leg to the supply. This is the most common way to switch a load with a microcontroller.
* ``beep(onTime, offTime)`` wraps one beep into a function. The patterns in ``loop()`` then read like sheet music: three short beeps, one long beep, and the S-O-S signal in the last block.

3. Experiment
-------------

**Make it yours.** One value at a time, then upload again.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``SHORT_BEEP`` ``100`` → ``30``
        - a click rather than a beep; the number is the on time
    *   - ``LONG_BEEP`` ``600`` → ``1500``
        - a long siren note, and the pattern feels slower
    *   - watch the Serial Monitor
        - each beep prints which one it played, so you can follow the pattern
    *   - swap ``SHORT_BEEP`` and ``LONG_BEEP``
        - the rhythm changes shape without changing the total length


.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Try this
        - What happens
    *   - Change ``SHORT_BEEP`` to ``20``
        - A very short click instead of a beep
    *   - Connect the buzzer's ``+`` leg to the ``5V`` pin
        - The same pattern, but clearly louder
    *   - Shorten the pauses in the S-O-S block
        - The signal becomes urgent, like a real alarm
    *   - Replace the active buzzer with the passive one and upload the sketch unchanged
        - Almost nothing can be heard or only a click: a passive buzzer needs a frequency, which is the topic of the next project
    *   - Remove the transistor and connect the buzzer directly to ``D8`` and ``GND``
        - It may still work, but the pin is now outside its specification — do this only for a moment and never in a finished project

**Challenge.** Compose a five-note melody with ``beep()`` and let it repeat once every ten seconds. Write the melody as a list of durations at the top of the sketch, so the tune can be changed without touching the code below it.

4. Troubleshooting
------------------

**No sound at all**

* **Cause:** The transistor is inserted the wrong way round, so the emitter and collector are exchanged and the base has no effect.
* **Solution:** Check the three legs against the table: flat side facing you, left leg (with the arrow) to ``GND``, middle leg through the resistor to ``D8``, right leg to the buzzer.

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

The next project makes real music with the **passive** buzzer: it has no oscillator of its own, so the board has to create the frequency — and the kit has three buttons waiting to become piano keys.
