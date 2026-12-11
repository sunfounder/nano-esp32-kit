.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
09 Reaction Game
================

*You will press a button the instant a green "NOW" appears, and the panel will tell you how
many milliseconds you took, and your best so far.*

**What is new here.** Every timing so far was fixed by ``delay``. This lesson measures a
person: the panel asks a question, and ``millis()`` records how long the answer took.

In this lesson, you will build:

* a four state game: waiting, ready, go, result
* an unpredictable wait, so the player cannot guess the moment
* a reaction time in milliseconds, with the best kept until the board resets

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the 2.4 inch TFT panel that plugs into it
* one push button

**Three steps to see it**

#. Install **SunFounder Nano ESP32 Extension** from *Tools → Manage Libraries*. It brings
   the graphics library the panel needs with it.
#. Board: **Arduino Nano ESP32**, and **Tools → Pin Numbering → By Arduino pin**.
#. Button: one leg to ``D5``, the other to ``GND``. The sketch uses the internal pull-up.

.. image:: /img/wiring/wiring_reaction_game.png
    :width: 100%
    :align: center
    :alt: Push button on the breadboard: one leg to D5, the other to GND

Then switch the expansion board **off**, upload, switch it **on**, and press **RESET**.

You should see ``press to start`` in the middle of the screen.

2. Code
-------

Open the sketch of this lesson, ``03_tft/09_reaction_game/09_reaction_game.ino``,
and upload it.

**One thing to notice.** Four states describe everything the game can be doing, and every
input is handled per state. That is the whole structure:

.. code:: cpp

   enum State { WAITING, READY, GO, RESULT };
   State state = WAITING;

**The wait must be unpredictable.** A fixed delay turns the game into a rhythm exercise:

.. code:: cpp

   delay(random(1000, 3500));
   goAt = millis();

.. note::

   **Going deeper — only if you are curious.** The measurement is two numbers: ``millis()``
   when the target appeared, and ``millis()`` at the press. ``centreText`` measures the string
   with ``getTextBounds`` before placing it, which is why every screen is centred rather than
   nearly centred.

.. literalinclude:: ../_code/03_tft/09_reaction_game/09_reaction_game.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - play five rounds
        - times cluster around 250 to 400 ms, and "best" only goes down
    *   - ``random(1000, 3500)`` → ``random(2000, 6000)``
        - the game gets much harder to anticipate
    *   - ``ST77XX_GREEN`` (the NOW screen) → ``ST77XX_RED``
        - the same screen in another colour, and it feels more urgent
    *   - ``delay(20)`` at the end of ``loop`` → ``delay(200)``
        - the button feels sticky: presses can be missed between reads

**Then try a challenge.** Add a false-start rule: pressing during "wait..." shows ``too early``
and returns to waiting. One more branch in the READY state, and the game becomes honest.

4. Troubleshooting
------------------

**The time is always around zero.**
 * *Cause:* the press was already held down when the target appeared.
 * *Solution:* release before the round; the sketch requires an edge, not a level.

**The screen shows two states at once.**
 * *Cause:* the previous screen was not cleared.
 * *Solution:* ``showState`` starts with ``fillScreen``; keep that call.

**The button does nothing.**
 * *Cause:* the pin is not ``D5``, or it is wired to 3V3 instead of GND.
 * *Solution:* one leg to ``D5``, the other to ``GND``.

5. Summary
----------

You can now measure a human and show the result:

* a state variable plus a ``switch`` is enough structure for a game
* ``millis()`` differences measure real time, including reaction time
* an unpredictable wait is what makes a reaction game a game

Next the screen becomes a grid: a snake that grows, an apple that moves, and a wall that ends
the round.
