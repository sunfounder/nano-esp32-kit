.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
08 Joystick Menu
================

*You will move through a three item menu with the joystick, see the highlight follow your
thumb, and run the action of the item you confirm.*

**What is new here.** Not the joystick - you met that in chapter 1. What is new is the
**menu**: a list, one highlighted entry, and a rule that turns a direction into a move and a
press into a choice.

In this lesson, you will build:

* a list of three items drawn as rows, with one row highlighted
* one step per push, instead of running through the list while the stick is held
* an action screen for each item, and a way back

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
#. Joystick: ``VCC`` to ``3V3``, ``GND`` to ``GND``, ``VRx`` to ``A4``, ``VRy`` to ``A5``,
   ``SW`` to ``D5``.

.. image:: /img/wiring/wiring_joystick.png
    :width: 100%
    :align: center
    :alt: Joystick module on five jumper wires to 3V3, GND, A4, A5 and D5

Then switch the expansion board **off**, upload, switch it **on**, and press **RESET**.

You should get a title bar and three rows, with the first one highlighted in yellow.

2. Code
-------

Open the sketch of this lesson, ``03_tft/08_joystick_menu/08_joystick_menu.ino``,
and upload it.

**One thing to notice.** A menu is an array plus one number. ``ITEMS`` holds the labels,
``selected`` holds the highlight, and the arithmetic that moves it wraps at both ends with a
single ``%``:

.. code:: cpp

   selected = (selected + 1) % ITEM_COUNT;                 // down
   selected = (selected + ITEM_COUNT - 1) % ITEM_COUNT;    // up

**One step per push, not per loop.** A held stick reports the same direction fifty times a
second; comparing with the previous direction means one step per push:

.. code:: cpp

   if (dir != lastDir && (dir[0] == 'u' || dir[0] == 'd')) { /* move */ }
   lastDir = dir;

.. note::

   **Going deeper — only if you are curious.** The menu repaints a whole row rather than the few
   pixels that changed, and that is a consequence of the first display lesson: the panel keeps
   whatever was painted on it. Redrawing only the highlight would leave the old frame of the row
   around it, so the cheapest correct thing is to paint the row again. It costs almost nothing, and
   there is never a stale edge to chase. The press is handled the same way as the direction, with
   its own previous state, which is why one press does not run the action repeatedly.

.. literalinclude:: ../_code/03_tft/08_joystick_menu/08_joystick_menu.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - push up and down
        - the highlight moves one row per push and wraps from the last to the first
    *   - ``DEAD_ZONE`` ``400`` → ``1500``
        - the stick has to travel much further before a step registers
    *   - add a fourth label to ``ITEMS`` and set ``ITEM_COUNT`` to ``4``
        - a fourth row appears, and the wrap still works
    *   - ``ext.display.color565(0, 0, 128)`` (the highlight) → ``ST77XX_DARKGREEN``
        - the highlight changes colour, nothing else moves

**Then try a challenge.** Add a submenu: choose "Settings" and show a second list with
"Brightness" and "Back". The state you need is one more variable that says which list is on
screen - exactly how real menus are built.

4. Troubleshooting
------------------

**The highlight jumps two or three rows per push.**
 * *Cause:* the dead zone is too small, so the stick passes through centre and back as you move.
 * *Solution:* raise ``DEAD_ZONE``.

**Pressing does nothing.**
 * *Cause:* ``SW`` is not on ``D5``, or the module's switch has no pull-up.
 * *Solution:* the sketch sets the pull-up; check the wire and print ``digitalRead(D5)``.

**The joystick is dead but the menu is drawn.**
 * *Cause:* ``VRx``/``VRy`` are on ``A0``/``A1``, which the panel owns.
 * *Solution:* move them to ``A4`` and ``A5``.

5. Summary
----------

You can now build a menu on the panel:

* a menu is a list plus an index; moving the highlight is arithmetic
* one step per push needs the previous direction, not just the current one
* an action screen is another drawing call, with its own way back

Next the menu is gone and the screen becomes a game: a target appears at a random moment and
you race it.
