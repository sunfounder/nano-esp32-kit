.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _mini_piano:

10 Mini Piano
=============

Now the board sings. A **passive** buzzer has no oscillator of its own: it plays exactly the
frequency you feed it, which means the board can play real notes. Three push buttons turn the kit
into a small piano.

In this lesson, you will learn to:

* Tell a passive buzzer from an active one
* Generate a tone of a given frequency with ``tone()``
* Read three buttons and decide which note to play
* Start an action only when something changes, as in the toggle switch project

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
    *   - :ref:`cpn_button`
        - \-

Three buttons, one 1 kohm resistor for the base of the transistor, and the **passive** buzzer.

**Software Requirements**

The one-time setup is described on :doc:`/get_start/first_run`: the Arduino IDE, the board
package, the board **Arduino Nano ESP32** and the Serial Monitor at **115200 baud**. This project
needs nothing beyond it, and no extra library.

**Wiring**

The buzzer is driven through the transistor exactly as in the make-some-noise project; only the
buzzer type is different. The three buttons are wired like the single button of the push button
project: one leg to a pin, the other to ``GND``, and no resistors.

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
    *   - ``D5``, ``D6``, ``D7``
        - one leg of each button
        - one leg from each side of the button; no pull-up resistor
    *   - other leg of each button
        - ``GND``
        - all three buttons share the same GND

.. image:: /img/wiring/wiring_piano.png
    :width: 100%
    :align: center
    :alt: Breadboard with three buttons, their resistors and a buzzer, wired to D5, D6, D7, D8 and GND

.. note::

    **Which buzzer.** This project needs the **passive** one — the buzzer with the exposed circuit
    board on its back and no ``+`` marking. The sealed active buzzer of the make-some-noise project
    cannot play a frequency; see the note in that project.

2. Code
-------

#. Open ``10_mini_piano.ino`` (**File > Open**, folder ``01_basic/10_mini_piano``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud** and hold one button after the other.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

.. literalinclude:: ../_code/01_basic/10_mini_piano/10_mini_piano.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 1.5 s, D8 as output,
                           D5, D6 and D7 as inputs with the internal pull-up,
                           print the two prompt lines
   loop      ->  scan D5, D6, D7       the first key that reads LOW wins, else "no key"
             ->  different from the last key?
                     none   ->  noTone(D8)                    prints "Silence"
                     a key  ->  tone(D8, 523 / 659 / 784)     prints "Playing ..."
             ->  wait 10 ms, scan again

**How It Works**

* The two buzzers of this kit are almost the same size, so look at the **back**: the passive one has
  an exposed circuit board, the active one is sealed. The passive one also has no ``+`` marking,
  because it has no polarity. An **active** buzzer beeps as soon as it is powered; a **passive**
  buzzer is a small loudspeaker and needs an AC signal. ``tone(pin, frequency)`` creates that signal:
  it switches the pin on and off at the given frequency, and 523 times per second is the note C5.
* ``tone()`` keeps running in the background, so the sketch does not have to switch the pin itself.
  ``noTone(pin)`` stops the sound.
* The three buttons are read in a ``for`` loop. Instead of three separate variables the sketch uses
  arrays — ``BUTTON_PINS``, ``NOTE_FREQ``, ``NOTE_NAME`` — and a loop that walks through them with
  the index ``i``. A fourth key would be one more entry in each of the three arrays, and nothing
  else: the loops count ``NOTE_COUNT``, so no number is written out by hand.
* The note is only sent when the pressed button **changes**, exactly like the edge detection of the
  toggle switch project. Calling ``tone()`` on every pass of ``loop()`` would restart the note about
  a hundred times per second — that is what the ``delay(10)`` allows — and restarting a tone is what
  makes it click.
* ``currentNote`` is declared outside ``loop()`` because the sketch has to remember which note is
  playing right now. The value ``-1`` is used as "no button is pressed", a common trick for
  "nothing".
* When two buttons are held, the first one in the array wins, because the loop stops at the first
  match it finds.

**Expected result**

.. code-block:: text

   Mini Piano - hold a button to play a note
   Button 1 = C5, Button 2 = E5, Button 3 = G5
   Playing C5 (523 Hz)
   Silence
   Playing E5 (659 Hz)
   Silence
   Playing G5 (784 Hz)

The first two lines come from ``setup()``. After that there is one line per change: the note starts,
the monitor names it, and when you let go it says ``Silence``. Holding a key down prints nothing
more — the note simply keeps playing, which is exactly the point of the sketch.

3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and listen.

.. list-table::
    :widths: 44 56
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``NOTE_FREQ`` ``{ 523, 659, 784 }`` → ``{ 262, 330, 392 }``
        - the same chord one octave lower: halving every frequency halves the notes
    *   - ``NOTE_FREQ`` → ``{ 523, 587, 659 }``
        - C5, D5 and E5 — press the keys in order and you have the start of a scale
    *   - raise ``NOTE_COUNT`` to ``4``, and add ``D9`` to ``BUTTON_PINS``, ``1047`` to
          ``NOTE_FREQ`` and ``"C6"`` to ``NOTE_NAME``
        - a four-key piano, from four edits — the loops pick the new key up by themselves
    *   - delete the ``if (pressed != currentNote)`` line
        - the notes stutter and click while a key is held: the tone is restarted constantly
    *   - swap two entries of ``BUTTON_PINS``
        - the first two keys trade their notes, because the arrays no longer line up
    *   - hold two keys at once
        - one note only, and it is the one from the key that comes first in the array

**Try it yourself.** No upload needed. Press the keys slowly and listen for the moment the tone
stops: it ends when the monitor prints ``Silence``, not when your finger leaves the button — the
sketch notices on its next scan, up to ten milliseconds later. Then hold a key and count: no new
lines appear, no matter how long you hold it.

**Challenge.** Add a "record" button: while it is held, every note that is played is stored together
with how long it lasted. Then play the recorded melody back once when a second button is pressed.
You already know how to measure a duration and how to keep a value between passes of ``loop()``.

4. Troubleshooting
------------------

**Only a click is heard instead of a note**

* **Cause:** The **active** buzzer is still in the circuit. It has its own oscillator and cannot play a given frequency.
* **Solution:** Swap in the passive buzzer from the kit — the one with the exposed circuit board on its back and no ``+`` marking.

**The note stutters while the button is held**

* **Cause:** ``tone()`` is called again on every pass of ``loop()``.
* **Solution:** Keep the ``if (pressed != currentNote)`` block; it makes sure the note is started once and then left alone.

**A button plays the wrong note**

* **Cause:** The buttons are wired to the pins in a different order than the entries in ``BUTTON_PINS``.
* **Solution:** Either move the wires or reorder ``BUTTON_PINS`` and the two note arrays — the three arrays always have to be in the same order.

**The fourth key does nothing after I added it**

* **Cause:** ``NOTE_COUNT`` is still ``3``, so the loops never look at the fourth entry.
* **Solution:** Raise ``NOTE_COUNT`` to ``4``. It is the only number that says how many keys exist.

**Two buttons pressed together give a strange note**

* **Cause:** Both contacts close, so the sketch sees the first pressed key only — but a bouncing contact can briefly report the other key.
* **Solution:** This is normal behaviour of a simple keyboard. The ``delay(10)`` at the end of ``loop()`` makes it rare enough to be unnoticed.

**No sound at all, and nothing in the monitor either**

* **Cause:** The transistor is in the wrong way round, so the buzzer gets no current — the same three legs as in the make-some-noise project.
* **Solution:** Check the S8050: flat side facing you, left leg (with the arrow) to ``GND``, middle leg through the 1 kohm resistor to ``D8``, right leg to the buzzer.

5. Summary
----------

Your kit can play music. A passive buzzer plus ``tone()`` is the basis for every sound in this course, from a beep as feedback to a melody as an alarm.

* An active buzzer beeps by itself; a passive buzzer plays the frequency that ``tone()`` generates
* Notes are nothing but frequencies — 523 Hz is C5, and doubling a frequency raises the note by one octave
* Three parallel arrays plus a ``for`` loop keep three, four or eight keys manageable; the count lives in one constant
* Starting a tone only when the pressed key changes avoids stuttering, the same edge detection you already used for the tilt switch

The next project goes back to light, but with a knob: you will read a real analogue value from a
potentiometer and use it to dim an LED.
