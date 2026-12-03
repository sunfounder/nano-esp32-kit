.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _toggle_switch:

05 Toggle Switch
================

A push button only does something while you hold it. A real light switch is different: you touch it
once and it *remembers*. In this project the tilt switch takes that role, and the sketch learns the
trick that makes it work — watching for the **moment** a signal changes instead of looking at the
signal itself.

In this lesson, you will learn to:

* Use a tilt switch as a digital input, without any resistor
* Detect a change of state — a falling edge — instead of a level
* Store a state in a variable that survives from one pass of ``loop()`` to the next
* Debounce a mechanical switch with a short pause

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
    *   - :ref:`cpn_led`
        - \-
    *   - :ref:`cpn_tilt_switch`
        - \-

One 220 ohm resistor for the LED. The switch needs none: the pull-up lives inside the chip.

**Software Requirements**

The one-time setup is described on :doc:`/get_start/first_run`: the Arduino IDE, the board
package, the board **Arduino Nano ESP32** and the Serial Monitor at **115200 baud**. This project
needs nothing beyond it, and no extra library.

**Wiring**

The LED stays where it was in the previous projects. The only new part is the tilt switch, and it
has no plus and no minus, so its two legs can go either way round.

.. list-table::
    :widths: 26 26 48
    :header-rows: 1

    *   - From
        - To
        - Note
    *   - ``D2``
        - 220 ohm resistor, then LED **anode**
        - the LED chain of the previous projects
    *   - LED **cathode**
        - a ``GND`` socket
        - the short leg
    *   - ``D5``
        - one leg of the tilt switch
        - a **signal** pin
    *   - the other leg of the tilt switch
        - a ``GND`` socket
        - no resistor: ``INPUT_PULLUP`` is the pull-up

.. note::

    **Inside the tilt switch.** A small metal ball sits in a little cylinder, and two contacts sit
    near one end. Upright, the ball rests at the lowest point, away from those contacts, and the
    switch is open; tip it past a certain angle and the ball rolls onto the contacts, bridges them
    and closes the circuit. It is not a precise part: the angle where it switches is roughly fixed,
    but not sharp, which is why the ball can chatter around it.

    **The switch works either way up.** Because it looks the same in both positions, it can be
    mounted inverted — and then it is closed when it stands upright and open when tilted. If your
    LED toggles when the board comes **back upright** instead of when it is tilted, turn the switch
    around. Nothing in the sketch changes.

    **Why no resistor this time.** The push button project used a 10 kohm resistor to hold the pin
    at 3.3 V. The chip can do that itself, and this project lets it: ``pinMode(D5, INPUT_PULLUP)``
    switches the internal pull-up on. From here on, every switch and button of the course is wired
    this way.

.. image:: /img/wiring/wiring_tilt_switch_led.png
    :width: 100%
    :align: center
    :alt: Breadboard with a tilt switch and an LED with its 220 ohm resistor, wired to D2, D5 and GND

2. Code
-------

#. Open ``05_toggle_switch.ino`` (**File > Open**, folder ``01_basic/05_toggle_switch``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud** and tilt the switch back and forth.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

.. literalinclude:: ../_code/01_basic/05_toggle_switch/05_toggle_switch.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 1.5 s, D2 as output, D5 as input
                           with the internal pull-up, remember how the switch lies now,
                           print the prompt
   loop      ->  read D5       LOW = tilted, HIGH = upright
             ->  went from HIGH to LOW?  flip ledState, write it to the LED,
                                         print one line, ignore the next 50 ms
             ->  remember this reading, wait 10 ms, read again

**How It Works**

* Inside the tilt switch a small metal ball rolls onto the two contacts when the switch is tipped
  past a certain angle, which closes the circuit. It is a digital input just like the push button,
  and the pull-up is used in the same way: the pin is held at 3.3 V by the pull-up inside the chip
  (``INPUT_PULLUP``), so ``LOW`` means tilted.
* ``ledState`` is declared **outside** ``loop()``. If it were declared inside, it would be created
  from scratch on every pass and the LED would forget what it was doing. A variable above
  ``setup()`` keeps its value for as long as the board runs.
* The ``if`` statement needs two conditions: the current reading is ``LOW`` **and** the previous
  reading was ``HIGH``. Only that combination means *the switch has just been tilted*. A single
  ``if (reading == LOW)`` would flip the LED about a hundred times per second for as long as the
  switch stayed tilted.
* Inside the ``if`` block the sketch flips the stored state with ``ledState = !ledState`` and writes
  it to the LED. That is what makes this project a switch instead of a button.
* ``lastReading = reading`` at the end of every pass is what makes the comparison work on the next
  pass. Forgetting that line is the most common mistake in edge detection: the sketch then reacts to
  the same edge again and again.
* The ``delay(50)`` inside the ``if`` block is the debounce. The ball hits the contacts and bounces
  for a few milliseconds, so the pin may report several transitions for one tilt; ignoring the next
  50 ms turns them into one.
* ``lastReading`` is read once in ``setup()`` instead of being set to ``HIGH``. That way a board
  that happens to lie tilted when it is switched on treats that as the resting state, and the LED
  does not switch on by itself after every reset.

**Expected result**

.. code-block:: text

   Toggle Switch - tilt the switch to toggle the LED
   Tilt detected -> LED on
   Tilt detected -> LED off
   Tilt detected -> LED on

The prompt appears once, about 1.5 seconds after the board starts. After that there is one pair of
lines per tilt, and the LED keeps whatever state the last tilt gave it — it does not go out when the
board is put back upright.

3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and watch the LED and the monitor.

.. list-table::
    :widths: 44 56
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``delay(50)`` → ``400``
        - two quick tilts in a row: the second one is missed, because the board is not
          looking for 400 ms
    *   - ``delay(50)`` → ``0``
        - the LED sometimes flips twice for one tilt: the bounce of the ball is no
          longer filtered
    *   - delete the line ``lastReading = reading;``
        - the sketch becomes useless: it either never sees a change, or reacts many
          times to one tilt
    *   - change the condition to ``reading == HIGH && lastReading == LOW``
        - the LED now flips when the switch is tilted **back**, on the other edge
    *   - hold the board tilted while you press **RESET**
        - nothing happens at start-up: ``setup()`` reads the resting state first, so a
          tilted board is not counted as a tilt
    *   - add a second LED on ``D3`` and light the two alternately
        - a two-state device, like the changeover switch of a lamp

**Try it yourself.** No upload needed. Tilt the switch and leave the board upside down: the LED keeps
its state, but the monitor prints nothing, because nothing is changing. Then turn the board round
slowly and watch at which moment the LED flips — that is the falling edge.

**Challenge.** Turn the tilt switch into a "shake counter": every tilt counts up, and the Serial
Monitor prints the number. When the count reaches ten, let the LED blink twice and reset the counter.
Watch out: an ``int`` that counts has to live above ``setup()``, just like ``ledState``.

4. Troubleshooting
------------------

**The LED toggles when the board comes back upright, not when it is tilted**

* **Cause:** The switch is mounted the other way up. The part works in both positions: with the contacts at the bottom the ball closes them while the board stands upright, and then tilting opens the circuit.
* **Solution:** Turn the switch around in the breadboard. The sketch keeps its meaning — ``LOW`` is always "the switch is closed" — so nothing in the code has to change.

**The LED flips twice for one tilt**

* **Cause:** The metal ball bounces on the contacts, so the pin sees several fast transitions in a row.
* **Solution:** Keep the short ``delay(50)`` after accepting an edge. It ignores everything that happens in the next 50 ms, which is enough for a mechanical switch.

**The LED changes once by itself right after every reset**

* **Cause:** ``lastReading`` is fixed to ``HIGH`` at the start. A board that lies tilted at power-up then looks like a fresh edge on the first pass.
* **Solution:** Read the pin once in ``setup()`` after ``pinMode()`` — ``lastReading = digitalRead(TILT_PIN);`` — as this sketch does. The resting state is whatever the switch does when the board starts, not "upright".

**The LED never changes**

* **Cause:** ``lastReading`` is updated too early, or it never is, so the sketch compares the reading with itself.
* **Solution:** Update ``lastReading`` at the end of ``loop()``, after the ``if`` block.

**The switch reacts even without being touched**

* **Cause:** The second leg of the switch is loose, or the switch is connected to 3.3 V instead of ``GND``.
* **Solution:** Check both legs against the wiring table. With the internal pull-up on the pin, the switch only has to connect the pin to ``GND``.

**Nothing is printed, but the LED still works**

* **Cause:** The Serial Monitor is at another speed than 115200 baud, or it was closed during the upload.
* **Solution:** Set the speed to **115200** and press **RESET**. The monitor has to be open before a tilt happens if you want to see that line.

**The counter or the state seems to jump around**

* **Cause:** A variable that has to be remembered was declared inside ``loop()`` instead of outside it.
* **Solution:** Declare every value that has to survive until the next pass above ``setup()`` — the same place where the pin numbers are declared.

5. Summary
----------

You have built your first state machine that you control with your hand. The sketch does not follow the switch any more; it remembers what the switch did.

* A tilt switch is a digital input and is wired exactly like a push button — but with no resistor, because the pull-up is inside the chip
* A **falling edge** (``HIGH`` to ``LOW``) is detected by comparing the current reading with the previous one
* Variables declared outside ``loop()`` keep their value between passes — that is how a project remembers things
* A short pause after an edge suppresses the contact bounce of mechanical switches
* Whatever the input does at start-up is the resting state, so read it once in ``setup()`` instead of assuming a value

So far every LED has been either on or off. The next project gives the board a dimmer, so that "on" becomes a value from completely dark to fully bright.
