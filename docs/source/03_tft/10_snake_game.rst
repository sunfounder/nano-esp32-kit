.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _snake_game:

10 Snake Game
=============

*You will build a snake that grows: a grid of cells, an apple somewhere on it, and a joystick that
decides which way the head goes next.*

**What is new here.** The screen stops being a list of drawing calls and becomes a *view of a state*.
The game state is an array of cells; every frame is redrawn from that array, so the picture cannot
drift away from the game.

In this lesson, you will build:

* divide the panel into cells once, and think in cells instead of pixels
* keep the snake as an array of positions and move it by shifting
* stop the snake turning back on itself, by ignoring the axis it already travels on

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
    *   - :ref:`cpn_wires`
        - \-
    *   - :ref:`cpn_joystick`
        - \-

The joystick is the same module as the menu lesson, on the same five jumper wires, so a reader who
did that project has nothing to change.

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

The joystick from the menu lesson, unchanged: two analog axes and a button.

.. list-table::
    :widths: 26 26 48
    :header-rows: 1

    *   - Module pin
        - To
        - Note
    *   - ``VCC``
        - ``3V3``
        - the module works from 3.3 V
    *   - ``GND``
        - a ``GND`` socket
        - shared ground
    *   - ``VRx``
        - ``A4``
        - left and right
    *   - ``VRy``
        - ``A5``
        - up and down
    *   - ``SW``
        - ``D5``
        - restarts after the snake dies; the sketch switches the pull-up on

.. image:: /img/wiring/wiring_joystick.png
    :width: 100%
    :align: center
    :alt: Joystick module on five jumper wires to 3V3, GND, A4, A5 and D5

.. note::

    **Why the axes are on A4 and A5.** ``A0`` and ``A1`` carry the panel's data/command and clock
    lines, so the joystick cannot use them. That is the same reason the menu lesson put them here.

2. Code
-------

#. Open the sketch: **File > Open**, then ``03_tft/10_snake_game/10_snake_game.ino`` in the code you
   downloaded.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**; the game needs it only for the title it prints.

**Expected result**

.. code-block:: text

   Snake Game

.. figure:: img/snake_game.png
    :width: 100%
    :align: center

    A round at its start - green head, two white segments, red apple, score top left - and the GAME OVER panel that follows a wall or the snake's own body.

The panel shows a green head, two white segments behind it and a red apple somewhere on a black
field, with ``0  best 0`` in the top left corner: the score is the number of apples eaten, and the
snake grows by one cell each time. Steer with the stick; the walls and the snake's own body end the
round with a red ``GAME OVER`` panel, and a press on the stick starts again with the best score kept.

.. literalinclude:: ../_code/03_tft/10_snake_game/10_snake_game.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, panel in landscape,
                           D5 as an input with the pull-up, seed the random number, draw the board
   loop      ->  dead?  a press on the stick restarts the game and redraws
             ->  read the stick; the axis that leans further becomes the request
             ->  every 300 ms: take that request unless it reverses, move the head one cell,
                 check the walls and the body, grow if the apple was eaten, and paint
                 only the cells that changed
             ->  wait 10 ms

**A cell is 20 pixels, and the game is 16 by 12 of them.** Fixing the cell size once means the whole
game can be written in cells, and one helper converts a cell into a rectangle:

.. code-block:: cpp

   const int CELL = 20;
   const int COLS = 320 / CELL;      // 16
   const int ROWS = 240 / CELL;      // 12
   void drawCell(int x, int y, uint16_t colour) {
     ext.display.fillRect(x * CELL + 1, y * CELL + 1, CELL - 2, CELL - 2, colour);
   }

**Moving is a shift, not a move.** Every segment copies its neighbour, then the head is written into
the first slot. The tail's old position disappears on its own, which is exactly the behaviour a snake
needs:

.. code-block:: cpp

   for (int i = length - 1; i > 0; i--) snake[i] = snake[i - 1];
   snake[0] = head;

**A turn is a request, and the step decides whether to take it.** Writing ``dx`` and ``dy`` from
the loop lets a diagonal push flip the direction twice inside one 300 ms step - up on one pass,
sideways on the next - and the snake ends the step going the way the last pass happened to see.
So the loop only stores what the stick asks for. **The axis that leans further decides**: a
diagonal push is one direction - the one the stick is pushed towards most - and a stick near the
centre changes nothing, so a request that is waiting survives a pass through the middle.
``step()`` then takes the request once and drops it, whether or not it was legal, so a refused
turn cannot be applied several steps later:

.. code-block:: cpp

   int ax = analogRead(A4) - 2048;     // how far the stick leans, in counts from the centre
   int ay = analogRead(A5) - 2048;
   if (abs(ax) < DEAD && abs(ay) < DEAD) return;
   if (abs(ay) > abs(ax)) { reqDx = 0;  reqDy = (ay > 0) ? 1 : -1; }
   else                   { reqDx = (ax > 0) ? 1 : -1; reqDy = 0;  }

   // in step():
   if (reqDx != 0 || reqDy != 0) {
     if (reqDx + dx != 0 || reqDy + dy != 0) { dx = reqDx; dy = reqDy; }
     reqDx = 0;
     reqDy = 0;
   }

**Collision and growth are two short loops.** A wall is a bounds check, the body is a loop over the
array, and growth is one extra cell when the head lands on the apple - after which the apple is
placed again, on a cell the snake does not occupy. **The last cell of the loop is the tail, and the
tail is not a wall**: it moves away in the same step the head advances, so a tight turn around your
own tail is legal and the loop stops at ``length - 1``:

.. code-block:: cpp

   for (int i = 0; i < length - 1; i++) {        // the tail moves away in this same step
     if (snake[i].x == head.x && snake[i].y == head.y) { gameOver(); return; }
   }

**Only the cells that changed are painted.** Filling the whole panel black every 300 ms is what
made the screen flash, and almost none of it changed: the tail left one cell, the old head became a
body cell, and one new cell is green. Painting those three is the whole update:

.. code-block:: cpp

   if (!ate) drawCell(snake[length - 1].x, snake[length - 1].y, ST77XX_BLACK);
   // ... the shift ...
   if (length > 1) drawCell(snake[1].x, snake[1].y, ST77XX_WHITE);
   drawCell(head.x, head.y, ST77XX_GREEN);

``drawBoard()`` is still there, and it still fills the screen: it runs once when a round starts,
where a full repaint is exactly what is wanted.

**The speed is a clock, not a delay.** ``STEP_MS`` compares against ``millis()`` so the stick is read
ten times more often than the snake moves. The game feels responsive while the snake keeps its own
pace:

.. code-block:: cpp

   if (millis() - lastStep >= STEP_MS) {
     lastStep = millis();
     step();
   }



3. Experiment
-------------

**Vary one thing at a time.** Keep the panel in view; the score in the corner is what most of these
changes move:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``STEP_MS`` ``300`` → ``500``
        - the snake moves about half as fast, which makes a long snake manageable and a short one boring
    *   - ``CELL`` ``20`` → ``10``
        - the grid becomes 32 by 24 cells with the same code, and the snake is suddenly tiny
    *   - ``length = 3`` in ``resetGame`` → ``6``
        - a longer snake from the first frame, and much less room to turn
    *   - ``drawCell(snake[i].x, snake[i].y, ... )`` head colour ``ST77XX_GREEN`` → ``ST77XX_RED``
        - the head stops standing out from the apple, and the game is harder to play
    *   - ``delay(10)`` at the end of ``loop`` → ``delay(100)``
        - the stick feels sticky: the snake can leave the screen between two reads
    *   - ``DEAD`` ``400`` → ``1500``
        - the stick has to lean much further before a turn registers, and a light nudge does nothing

**Try it yourself.** No upload needed. Push the stick towards the tail - nothing happens, and the
snake keeps going: the step dropped a request it would not take, so there is nothing waiting to
be applied two steps later. Then push diagonally, mostly sideways with a little up: the snake
turns sideways, because that is the axis the stick leans on further.

**Further exercise.** Make the snake speed up every fifth apple by lowering ``STEP_MS`` when the
score crosses a multiple of five. It is a change to the state and one line in the step, not to the
drawing - which is the point of keeping the picture derived from the state.

4. Troubleshooting
------------------

**The snake does not respond to the joystick.**

* **Cause:** the stick is pushed in the direction the snake already travels, which the sketch ignores.
* **Solution:** push perpendicular to the current direction: to turn down from horizontal, push down.

**The snake dies immediately at start.**

* **Cause:** the starting three cells are not in a line, so the head is inside the body.
* **Solution:** keep them in a line, as ``resetGame`` does, and start moving away from the tail.

**The joystick does nothing at all.**

* **Cause:** ``VRx`` and ``VRy`` are on ``A0`` and ``A1``, which belong to the panel.
* **Solution:** move them to ``A4`` and ``A5``.

**The score says 0 after eating an apple.**

* **Cause:** the apple was placed on a cell the snake already occupied, so the head never reached it.
* **Solution:** ``placeApple`` loops until it finds a free cell; check it is being called after the growth.

5. Summary
----------

You can now run a game whose state drives its own picture:

* a game state can be an array of positions, and the drawing follows the state
* a grid turns pixels into cells, and cells into arithmetic you can reason about
* movement is a shift, collision is a loop, and both are short
* a turn is a request: the step applies it once, and the tail is not a wall
* a picture that repaints only what changed does not flash
* refusing an illegal input is simpler than checking for it afterwards

One screen is left to build. The next lesson hands the panel to a widget toolkit and assembles a
control panel out of ready-made parts, so a screen costs a few declarations instead of a few hundred
drawing calls.
