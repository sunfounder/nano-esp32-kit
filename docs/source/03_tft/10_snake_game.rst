.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
10 Snake Game
=============

*You will steer a snake around a grid with the joystick, eat apples to grow, and see the round
end when you run into a wall or into yourself.*

**What is new here.** Every drawing so far was placed by hand. A game is different: the picture
follows a state that changes on its own, and the state is an **array of positions**. Once that
array exists, the drawing is the easy part.

In this lesson, you will build:

* a grid of 16 by 12 cells, and a snake stored as a list of cells
* an apple placed at random, and growth when it is eaten
* collision checks against the walls and against the snake itself

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the 2.4 inch TFT panel that plugs into it
* joystick module

**Three steps to see it**

#. Install **SunFounder Nano ESP32 Extension** from *Tools → Manage Libraries*. It brings
   the graphics library the panel needs with it.
#. Board: **Arduino Nano ESP32**, and **Tools → Pin Numbering → By Arduino pin**.
#. Joystick: ``VRx`` to ``A4``, ``VRy`` to ``A5``, ``SW`` to ``D5``, ``VCC`` to ``3V3``,
   ``GND`` to ``GND``.

.. image:: /img/wiring/wiring_joystick.png
    :width: 100%
    :align: center
    :alt: Joystick module on five jumper wires to 3V3, GND, A4, A5 and D5

Then switch the expansion board **off**, upload, switch it **on**, and press **RESET**.

You should see a short snake, a red apple, and a score in the corner.

2. Code
-------

Open the sketch of this lesson, ``03_tft/10_snake_game/10_snake_game.ino``,
and upload it.

**One thing to notice.** A cell is 20 pixels, so the panel is 16 by 12 cells, and the snake is a
list of cells. **Moving is a shift, not a move** - every segment copies its neighbour, then the
head is written:

.. code:: cpp

   for (int i = length - 1; i > 0; i--) snake[i] = snake[i - 1];
   snake[0] = head;

.. note::

   **Going deeper — only if you are curious.** Reverse is forbidden by ignoring the axis the
   snake already travels on, ``if (x < 2048 - DEAD && dx == 0)``, which prevents the instant
   self-collision you would otherwise get from pushing backwards. Collision is a loop over the
   body after the head moves; growth happens only when the head lands on the apple, and the
   apple is then placed on a free cell.

.. literalinclude:: ../_code/03_tft/10_snake_game/10_snake_game.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - play until you lose, then press the stick
        - a new round starts, and "best" stays on screen
    *   - ``STEP_MS`` ``220`` → ``400``
        - the snake moves half as fast, which makes a long snake manageable
    *   - ``CELL`` ``20`` → ``10``
        - the grid doubles to 32 by 24 cells, with the same code
    *   - ``length = 3`` at the start → ``6``
        - a longer snake from the first frame, and less room to turn

**Then try a challenge.** Make the snake speed up every fifth apple, or add a second apple.
Each is a small change to the state, not to the drawing - which is the lesson.

4. Troubleshooting
------------------

**The snake does not respond to the joystick.**
 * *Cause:* the stick is pushed in the direction the snake already travels, which is ignored.
 * *Solution:* push perpendicular to the current direction.

**The snake dies immediately at start.**
 * *Cause:* the initial three cells point into each other.
 * *Solution:* keep them in a line and start moving away from the tail, as the sketch does.

**The joystick does nothing at all.**
 * *Cause:* ``VRx``/``VRy`` are on ``A0``/``A1``, which belong to the panel.
 * *Solution:* move them to ``A4`` and ``A5``.

5. Summary
----------

You can now run a game whose state drives its own picture:

* a game state can be an array of positions; the drawing follows the state
* a grid turns pixels into cells, and cells into arithmetic you can reason about
* movement is a shift, collision is a loop, and both are short

Next the last screen of the chapter asks nothing of you: a dashboard that reports the board
itself.
