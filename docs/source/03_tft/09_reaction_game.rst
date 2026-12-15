.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _reaction_game:

09 Reaction Game
================

*You will build a one-button reaction game on the panel: a target appears at an unpredictable
moment, and the screen tells you how fast you were.*

**What is new here.** Every lesson so far ran one job in ``loop()``; a game has to know *where it is*
before it can decide what an input means. One state variable plus a ``switch`` is enough for that,
and ``millis()`` turns the two presses into a measured time.

In this lesson, you will build:

* describe what the screen is doing with one state variable and a ``switch``
* measure a reaction with two ``millis()`` readings and keep the best one
* wait for an unpredictable time, so the game cannot be anticipated

1. Setup
--------

**What You Need**

.. list-table::
    :widths: 30 20
    :header-rows: 1

    *   - COMPONENT
        - PURCHASE LINK

    *   - Arduino Nano ESP32 + Nano ESP32 Camera Extension Board
        - \-
    *   - the 2.4-inch TFT panel, already mounted on that board
        - \-
    *   - :ref:`cpn_breadboard`
        - \-
    *   - :ref:`cpn_wires`
        - \-
    *   - :ref:`cpn_button`
        - \-

One **push button** and nothing else: the sketch switches the chip's internal pull-up on, so there
is no resistor on the board for this one.

**Software Requirements**

Install **SunFounder Nano ESP32 Extension** from **Tools > Manage Libraries**. It brings the
graphics library the panel needs with it, and this lesson needs nothing else.
:doc:`/get_start/libraries` lists every library the course uses.

The rest of the one-time setup, the board package and the pin numbering, is on
:doc:`/get_start/first_run`.

**Pins the panel occupies**

The panel is part of the expansion board, so nothing is wired to it. It keeps these four pins, which
are therefore not available to anything else in this chapter:

.. list-table::
    :widths: 26 26 48
    :header-rows: 1

    *   - Silkscreen
        - Arduino pin
        - Role
    *   - ``D13``
        - 13
        - chip select
    *   - ``A0``
        - 17
        - data / command
    *   - ``A1``
        - 18
        - SPI clock
    *   - ``B0``
        - 14
        - SPI data out

**Wiring**

One button on the breadboard, across the centre channel so its two legs land in separate rows:

.. list-table::
    :widths: 26 26 48
    :header-rows: 1

    *   - From
        - To
        - Note
    *   - one button leg
        - ``D5``
        - the sketch reads it with ``INPUT_PULLUP``
    *   - the other button leg
        - a ``GND`` socket
        - pressing connects D5 to ground, so the pin reads ``LOW``

.. image:: /img/wiring/wiring_reaction_game.png
    :width: 100%
    :align: center
    :alt: Push button on the breadboard: one leg to D5, the other to GND

.. note::

    **Why there is no resistor.** ``pinMode(PIN_BUTTON, INPUT_PULLUP)`` connects a resistor inside
    the chip between the pin and 3.3 V, so the pin sits high while nothing presses it. The earlier
    button project placed that resistor by hand to show what it does; from here on the chip does it.

2. Code
-------

#. Open the sketch: **File > Open**, then ``03_tft/09_reaction_game/09_reaction_game.ino`` in the
   code you downloaded.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**. The panel should flash red once, then ask you to
   press.

**Expected result**

.. code-block:: text

   Reaction Game
   panel after init: 320 x 240
   screen should be red now
   reaction 284 ms
   reaction 251 ms

.. figure:: img/reaction_game.png
    :width: 100%
    :align: center

    The four states the sketch switches between: waiting, the unpredictable wait, the target, and the result with the best time underneath.

The panel flashes red once, then shows a blue title bar reading ``Reaction Game`` and ``press to
start``. Press: ``wait...`` appears in yellow for a random second or two, then ``NOW!`` in green.
Press again and the screen shows your time in milliseconds, ``best`` underneath once there is one, and
``press to play again`` in the footer. Times depend on the person and on the button, so the numbers
above are illustrative.

.. literalinclude:: ../_code/03_tft/09_reaction_game/09_reaction_game.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, panel in landscape,
                           flash the screen red to prove it answers, D5 as an input with the pull-up
   loop      ->  read the button, and work out whether this pass saw a new press
             ->  WAITING : a press starts a round: show "wait...", wait a random time, then "NOW!"
             ->  GO      : a press stops the clock, keeps the best time, shows the result
             ->  RESULT  : a press goes back to the start
             ->  wait 20 ms

**Four states describe everything the game can be doing.** Every input is handled per state, and that
is the whole structure of the sketch:

.. code-block:: cpp

   enum State { WAITING, READY, GO, RESULT };
   State state = WAITING;

**A press is an edge, not a level.** Holding the button must not count as a press on every pass, so
the sketch compares with the previous reading and acts only on the change:

.. code-block:: cpp

   bool pressed = digitalRead(PIN_BUTTON) == LOW;
   static bool lastPressed = false;
   bool edge = pressed && !lastPressed;
   lastPressed = pressed;

**The wait must be unpredictable.** A fixed delay turns the game into a rhythm exercise, so the length
of the wait is random, and the clock starts *after* it:

.. code-block:: cpp

   state = READY;
   showState();
   delay(random(1000, 3500));     // unpredictable wait
   goAt = millis();
   state = GO;
   showState();

**The measurement is two numbers.** ``goAt`` is the ``millis()`` when the target appeared and the
press gives the second one; the difference is the reaction time. ``best`` starts at zero, which is
the "nothing recorded yet" value:

.. code-block:: cpp

   unsigned long ms = millis() - goAt;
   if (best == 0 || ms < best) best = ms;
   Serial.printf("reaction %lu ms\n", ms);

**Centred text is measured, not guessed.** ``centreText`` asks the library for the width of the string
before it places it, which is why every screen is centred rather than nearly centred:

.. code-block:: cpp

   ext.display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
   ext.display.setCursor((ext.display.width() - w) / 2, (ext.display.height() - h) / 2 - 20);



3. Experiment
-------------

**Vary one thing at a time.** Upload after each change and play a few rounds - one round proves
nothing:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - play five rounds
        - the times cluster somewhere between 200 and 400 ms, and ``best`` only ever goes down
    *   - ``random(1000, 3500)`` → ``random(2000, 6000)``
        - the game gets much harder to anticipate, and the times get worse before they get better
    *   - ``ST77XX_GREEN`` (the ``NOW!`` screen) → ``ST77XX_RED``
        - the same screen in another colour, and it reads as more urgent
    *   - ``delay(20)`` at the end of ``loop`` → ``delay(200)``
        - presses are missed between reads, so the time is right but the round feels unresponsive
    *   - ``best`` never reset, then press **RESET**
        - the best time starts again: it lives in a variable, not on the card

**Try it yourself.** No upload needed. Press and hold the button during ``wait...``. Nothing happens
until you release and press again, because the sketch acts on the change, not on the level - which is
also why holding the button through the whole round gives an honest time.

**Further exercise.** Add a false start: pressing during ``wait...`` shows ``too early`` and returns to
the start instead of starting the clock. That needs one more branch in the wait, and it makes the game
fair - the same way a real sprint starts on the gun, not on the waiting.

4. Troubleshooting
------------------

**The time is always around zero.**

* **Cause:** the button was already held down when the target appeared.
* **Solution:** release before the round; the sketch needs a new press, not a held one.

**The screen shows two states at once.**

* **Cause:** the previous screen was not cleared.
* **Solution:** ``showState`` starts with ``fillScreen``; keep that call when you edit the drawing.

**The panel stays black.**

* **Cause:** the panel did not answer at power-up; the monitor then prints ``panel after init: 0 x 0``.
* **Solution:** switch the expansion board on and press **RESET** - the panel needs power before the sketch starts.

**The button does nothing.**

* **Cause:** the legs are not on ``D5`` and ``GND``, or they sit in the same row of holes.
* **Solution:** across the centre channel: one leg to ``D5``, the other to a ``GND`` socket.

5. Summary
----------

You can now measure a person and show the result:

* a state variable plus a ``switch`` is enough structure for a game
* a press is an edge, and comparing with the previous reading is what makes it one
* ``millis()`` differences measure real time, including a reaction
* an unpredictable wait is what makes a reaction game a game

Next the button and the state machine stay, and the screen becomes a snake that grows every time it
eats.
