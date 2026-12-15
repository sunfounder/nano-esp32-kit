.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _joystick_menu:

08 Joystick Menu
================

*You will build a menu on the panel and move through it with the joystick, one step per push, with
an action for each entry.*

**What is new here.** The joystick was a reading and the panel was a picture; a menu is the two of
them agreeing on something. Three things have to work together: a list, a highlight, and one push
that means one step - not fifty.

In this lesson, you will build:

* draw a list of labels and a highlight that marks one of them
* wrap the highlight at both ends with one ``%`` instead of two ``if`` branches
* run one action per push, by comparing with the previous state of the stick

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

The joystick module does not go on the breadboard: it has its own five-pin header, and five jumper
wires take it straight to the expansion board. Nothing else is needed - the LED this menu blinks is
the one already on the Nano.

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

The module's five pins go to the expansion board's header. Both axes are analog inputs and the button
is a plain switch, so the whole module is five jumper wires and no components:

.. list-table::
    :widths: 26 26 48
    :header-rows: 1

    *   - Module pin
        - To
        - Note
    *   - ``VCC``
        - ``3V3``
        - the module works from 3.3 V, which keeps the readings inside the ADC's range
    *   - ``GND``
        - a ``GND`` socket
        - shared ground
    *   - ``VRx``
        - ``A4``
        - the horizontal axis
    *   - ``VRy``
        - ``A5``
        - the vertical axis
    *   - ``SW``
        - ``D5``
        - the button; the sketch switches the pull-up on

.. image:: /img/wiring/wiring_joystick.png
    :width: 100%
    :align: center
    :alt: Joystick module on five jumper wires to 3V3, GND, A4, A5 and D5

.. note::

    **Why the axes are on A4 and A5.** ``A0`` and ``A1`` carry the panel's data/command and clock
    lines, so the joystick cannot use them here. ``A4`` and ``A5`` are ordinary analog inputs in this
    sketch, and the chapter's earlier lessons left them free.

2. Code
-------

#. Open the sketch: **File > Open**, then ``03_tft/08_joystick_menu/08_joystick_menu.ino`` in the
   code you downloaded.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**, then push the stick up and down.

**Expected result**

.. code-block:: text

   Joystick Menu
   selected 1
   selected 2
   selected 0

.. figure:: img/joystick_menu.png
    :width: 100%
    :align: center

    The menu with its first entry highlighted, and the screen a press on Blink LED shows; the menu is drawn from the sketch's own coordinates.

The panel shows a blue title bar reading ``Menu``, three entries - ``Blink LED``, ``Free RAM``
and ``About`` - with the first one in a dark blue band and a ``>`` beside it, and the footer
``up/down to move, press to choose``. Push down twice and
the highlight wraps from ``About`` back to ``Blink LED``. Press on ``Blink LED`` and the screen
changes to the action, the Nano's own LED blinks three times, and the footer asks you to press
again. The middle entry prints the free heap in bytes, a value the board knows without any network.

.. literalinclude:: ../_code/03_tft/08_joystick_menu/08_joystick_menu.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, panel in landscape,
                           D5 as an input with the pull-up, draw the menu
   loop      ->  read A4 and A5, read the button on D5
             ->  work out the direction, or "centre" if the stick is inside the dead zone
             ->  if the direction changed to up or down, move the highlight and redraw
             ->  a press opens the action screen, the next press returns to the menu
             ->  wait 60 ms

**The menu is a list plus one number.** ``ITEMS`` holds the labels and ``selected`` holds the index of
the highlight. Moving it is arithmetic, and the ``%`` makes the ends meet, so there is no special case
for the first or the last entry:

.. code-block:: cpp

   selected = (selected + 1) % ITEM_COUNT;                 // down, wrapping to the first
   selected = (selected + ITEM_COUNT - 1) % ITEM_COUNT;    // up, wrapping to the last

**One step per push, not per loop.** A held stick reports the same direction fifty times a second, so
the sketch remembers the previous direction and only acts when it changed. The `!inAction` in front
keeps the stick from redrawing the menu while an action screen is open:

.. code-block:: cpp

   if (!inAction && dir != lastDir && (strcmp(dir, "up") == 0 || strcmp(dir, "down") == 0)) {
     if (dir[0] == 'u') selected = (selected + ITEM_COUNT - 1) % ITEM_COUNT;
     else               selected = (selected + 1) % ITEM_COUNT;
     drawMenu();
   }
   lastDir = dir;

**A dead zone is what makes "centre" a direction.** The stick never rests at exactly 2048, and it
passes through the middle as you move it. A band around the centre turns those readings into
``"centre"``, which is a real value and not the absence of one:

.. code-block:: cpp

   const char *dir = "centre";
   if (y < CENTRE - DEAD_ZONE)      dir = "up";
   else if (y > CENTRE + DEAD_ZONE) dir = "down";

**The action is a screen of its own.** ``runAction`` clears the panel, prints the chosen label and a
result, and the footer says how to get back. **It stays up until the next press** - a press opens it,
the press after that returns to the menu - which is why one flag says which of the two screens the
reader is looking at. The button comparison uses its own previous state for the same reason the
direction does; without it, one press would run the action again on every pass:

.. code-block:: cpp

   if (pressed && !lastPressed) {
     if (inAction) { drawMenu(); inAction = false; }        // the action screen stays up
     else          { runAction(); inAction = true; }        // until the next press
   }
   lastPressed = pressed;



3. Experiment
-------------

**Vary one thing at a time.** Upload after each change; the Serial Monitor prints the new index every
time it moves:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``DEAD_ZONE`` ``400`` → ``1500``
        - the stick has to travel much further before a step registers, and diagonal pushes stop working altogether
    *   - ``DEAD_ZONE`` → ``50``
        - the highlight starts to jump two or three rows per push: the stick crosses the centre as you move it
    *   - add a fourth label to ``ITEMS`` and set ``ITEM_COUNT`` to ``4``
        - a fourth row appears, and the wrap still works from the last entry back to the first
    *   - ``ext.display.color565(0, 0, 128)`` → ``ST77XX_DARKGREEN``
        - the highlight band changes colour; nothing else moves
    *   - ``delay(60)`` → ``5``
        - the menu feels faster but skips pushes, because one pass no longer samples the stick often enough

**Try it yourself.** No upload needed. Hold the stick down and keep holding: the highlight moves one
row and stops, because ``dir`` has not changed since the last pass. Let go, return to centre, then
push again - that release is what arms the next step.

**Further exercise.** Add a submenu: choose ``Settings`` and show a second list with ``Brightness``
and ``Back``. The state you need is one more variable that says which list is on the screen, and one
more branch in the button handler. That is how every real menu is built.

4. Troubleshooting
------------------

**The highlight jumps two or three rows per push.**

* **Cause:** the dead zone is too small, so the stick passes through the centre and back as you move it.
* **Solution:** raise ``DEAD_ZONE``; 400 is a starting point and 1500 is the other extreme.

**Pressing does nothing.**

* **Cause:** ``SW`` is not on ``D5``, or the module's switch has no pull-up.
* **Solution:** the sketch sets ``INPUT_PULLUP``; check the jumper and print the button state on the monitor.

**The menu is drawn but the stick does nothing.**

* **Cause:** ``VRx`` and ``VRy`` are on ``A0`` and ``A1``, which the panel owns.
* **Solution:** move them to ``A4`` and ``A5``, as the wiring table says.

**The action screen stays on the panel.**

* **Cause:** the sketch only returns to the menu when the button is pressed again.
* **Solution:** that is the design; press once more, or add a timeout with ``millis()``.

5. Summary
----------

You can now build a menu on the panel:

* a menu is a list plus an index, and moving the highlight is arithmetic
* one step per push needs the previous direction, not just the current one
* a dead zone turns "no direction" into a value the code can compare
* an action screen is another drawing call, with a footer that says how to get back

Next the menu is gone and the screen becomes a game: a target appears at a random moment and you race
it.
