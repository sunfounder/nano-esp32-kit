.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _mini_piano:

09 Mini Piano
=============

Now the board sings. A **passive** buzzer has no oscillator of its own: it plays exactly the frequency you feed it, which means the board can play real notes. Three push buttons turn the kit into a small piano.

In this lesson, you will learn to:

* Tell a passive buzzer from an active one
* Generate a tone of a given frequency with ``tone()``
* Read three buttons and decide which note to play
* Start an action only when something changes, as in the toggle switch project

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
    *   - :ref:`cpn_wires`
        - \-
    *   - :ref:`cpn_resistor`
        - \-
    *   - :ref:`cpn_buzzer`
        - \-
    *   - :ref:`cpn_transistor`
        - \-
    *   - :ref:`cpn_button`
        - \-

**Software Requirements**

Same as in the first project of this chapter: **Arduino IDE 2.x**, the **Arduino ESP32 Boards** package, the board **Arduino Nano ESP32**, Serial Monitor at **115200 baud**.

**Wiring**

The passive buzzer is driven through the transistor exactly as in the previous project, and the three buttons are wired like the single button of the push button project: one leg to the pin, the other to ``GND``.

.. list-table::
    :widths: 30 30 40
    :header-rows: 1

    *   - Connection
        - Component
        - Note
    *   - ``3V3``
        - buzzer ``+`` leg
        - use the ``5V`` pin for a louder sound
    *   - buzzer ``-`` leg
        - S8050 **collector**
        - flat side facing you: right leg
    *   - S8050 **emitter**
        - ``GND``
        - left leg, marked with the arrow
    *   - ``D8``
        - 1 kohm resistor -> S8050 **base**
        - middle leg
    *   - ``3V3``
        - 10 kohm resistor x3, first leg of each
        - one pull-up for every button pin
    *   - 10 kohm resistor, second leg
        - ``D5``, ``D6``, ``D7``
        - same node as the button legs
    *   - ``D5``, ``D6``, ``D7``
        - one leg of each button
        - a 10 kohm pull-up to ``3V3`` for every button, the internal pull-up is on as well
    *   - other leg of each button
        - ``GND``
        - all three buttons share the same GND

.. The wiring diagram of this project is not drawn yet. When the picture is ready,
.. save it as /img/wiring/wiring_piano.png and replace this comment with:
..
.. image:: /img/wiring/wiring_piano.png
    :width: 100%
    :align: center

2. Code
-------

#. Open ``09_mini_piano.ino`` (**File > Open**, folder ``01_basic/09_mini_piano``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud** and hold one button after the other.

.. literalinclude:: ../_code/01_basic/09_mini_piano/09_mini_piano.ino
   :language: cpp
   :linenos:

**How It Works**

* The two buzzers of this kit look almost the same, but they behave differently. An **active** buzzer beeps as soon as it is powered; a **passive** buzzer is a small loudspeaker and needs an AC signal. ``tone(pin, frequency)`` creates that signal: it switches the pin on and off at the given frequency, and 523 times per second is the note C5.
* ``tone()`` keeps running in the background, so the sketch does not have to switch the pin itself. ``noTone(pin)`` stops the sound.
* The three buttons are read in a ``for`` loop. Instead of three separate variables, the sketch uses an array — ``BUTTON_PINS[3]`` — and a loop that walks through it. Adding a fourth key would mean adding one entry to each array and nothing else.
* The note is only sent when the pressed button **changes**, exactly like the edge detection of the toggle switch project. Calling ``tone()`` on every pass of ``loop()`` would restart the note thousands of times per second and make it click.
* ``currentNote`` is declared outside ``loop()`` because the sketch has to remember which note is playing right now. The value ``-1`` is used as "no button is pressed", a common trick for "nothing".

3. Experiment
-------------

**Make it yours.** One value at a time, then upload again.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - press the buttons in order
        - the notes play only when the pressed button changes - that is the whole sketch
    *   - hold one button down
        - one note, not a stutter: the level stays the same after the first frame
    *   - press two buttons at once
        - one wins, because the sketch picks the first match
    *   - watch the Serial Monitor
        - it names each note as it plays, so you can follow the tune


.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Try this
        - What happens
    *   - Change ``NOTE_FREQ`` to ``{ 262, 330, 392 }``
        - The same chord one octave lower
    *   - Use ``{ 523, 587, 659 }``
        - The first three notes of a scale, which sound like a melody when played in order
    *   - Remove the ``if (pressed != currentNote)`` condition
        - The notes start to stutter while a button is held
    *   - Add a fourth button on ``D9`` with the frequency ``1047``
        - A four-key piano, without changing any other line of the sketch
    *   - Press two buttons at the same time
        - Only the first one in the array is played, because the loop stops at the first pressed key

**Challenge.** Add a "record" button: while it is held, every note that is played is stored together with how long it lasted. Then play the recorded melody back once when a second button is pressed.

4. Troubleshooting
------------------

**Only a click is heard instead of a note**

* **Cause:** The **active** buzzer is still in the circuit. It has its own oscillator and cannot play a given frequency.
* **Solution:** Swap in the passive buzzer from the kit. The two are marked in the component list; the passive one has no ``+`` marking.

**The note stutters while the button is held**

* **Cause:** ``tone()`` is called again on every pass of ``loop()``.
* **Solution:** Keep the ``if (pressed != currentNote)`` block; it makes sure the note is started once and then left alone.

**A button plays the wrong note**

* **Cause:** The buttons are wired to the pins in a different order than the entries in ``BUTTON_PINS``.
* **Solution:** Either move the wires or reorder ``BUTTON_PINS`` and the two note arrays — the three arrays always have to be in the same order.

**Two buttons pressed together give a strange note**

* **Cause:** Both contacts close, so the sketch sees the first pressed key only — but a bouncing contact can briefly report the other key.
* **Solution:** This is normal behaviour of a simple keyboard. The ``delay(10)`` at the end of ``loop()`` makes it rare enough to be unnoticed.

5. Summary
----------

Your kit can play music. A passive buzzer plus ``tone()`` is the basis for every sound in this course, from a beep as feedback to a melody as an alarm.

* An active buzzer beeps by itself; a passive buzzer plays the frequency that ``tone()`` generates
* Notes are nothing but frequencies — 523 Hz is C5, and doubling a frequency raises the note by one octave
* Arrays plus a ``for`` loop keep three, four or eight keys manageable
* Starting a tone only when the pressed key changes avoids stuttering, the same edge detection you already used for the tilt switch

The next project goes back to light, but with a knob: you will read a real analogue value from a potentiometer and use it to dim an LED.
