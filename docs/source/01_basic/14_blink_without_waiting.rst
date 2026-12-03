.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _blink_without_waiting:

14 Blink Without Waiting
========================

Every sketch so far has done one thing at a time, because ``delay()`` stops the whole board. Press the
button while the traffic light waits, and nothing happens until the wait is over. This project removes
the waiting: the LED keeps its rhythm and the button answers at the same moment.

In this lesson, you will learn to:

* Explain what ``delay()`` really blocks
* Keep a timestamp and compare it with ``millis()`` instead of waiting
* Debounce a button with that timestamp, the way the push button project promised
* Run an output and an input in the same loop without either disturbing the other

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
    *   - :ref:`cpn_button`
        - \-

**Nothing new is needed**: this is the circuit of the push button project, with the same two parts in
the same places.

**Software Requirements**

The one-time setup is described on :doc:`/get_start/first_run`: the Arduino IDE, the board
package, the board **Arduino Nano ESP32** and the Serial Monitor at **115200 baud**. This project
needs nothing beyond it, and no extra library.

**Wiring**

Identical to the push button project: the LED chain on ``D2``, and the button between ``D5`` and
``GND``.

.. list-table::
    :widths: 26 26 48
    :header-rows: 1

    *   - From
        - To
        - Note
    *   - ``D2``
        - 220 ohm resistor, then LED anode
        - the chain from the earlier projects
    *   - LED cathode
        - a ``GND`` socket
        - the short leg
    *   - ``D5``
        - one leg of the push button
        - no resistor: ``INPUT_PULLUP`` is the pull-up
    *   - the other leg of the button
        - a ``GND`` socket
        - one leg from each side of the button

.. image:: /img/wiring/wiring_button_led.png
    :width: 100%
    :align: center
    :alt: Breadboard with a push button and an LED with its 220 ohm resistor, wired to D2, D5, 3V3 and GND

2. Code
-------

#. Open ``14_blink_without_waiting.ino`` (**File > Open**, folder ``01_basic/14_blink_without_waiting``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud** and press the button a few times, quickly.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

.. literalinclude:: ../_code/01_basic/14_blink_without_waiting/14_blink_without_waiting.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 1.5 s, D2 as output, D5 as input
                           with the internal pull-up, start the clocks, print the prompts
   loop      ->  now = millis()
             ->  heartbeat running, and the LED has been on/off long enough?
                     flip it, remember when, count the pulse
             ->  button level differs from the accepted one, and 50 ms have passed?
                     accept it; on a press, switch the heartbeat on or off
             ->  a second passed?  print the uptime and the number of pulses
             ->  and loop again immediately - nothing waits

**How It Works**

* ``delay(800)`` does not "pause the LED", it pauses **the sketch**. Nothing else runs during those
  800 ms: no button read, no serial output, no second LED. That is fine for one blinking light and
  hopeless for a device that has to react.
* ``millis()`` is the way out. It returns the number of milliseconds since the board started, and it
  keeps counting whatever the sketch is doing — even during a ``delay()``. So instead of *waiting*,
  the sketch compares: has enough time passed **since the last time it did this thing**?
* The pattern always has the same three parts: remember **when** something happened (``lastEdge``),
  compare ``now - lastEdge`` with the interval, and, when the interval has passed, do the thing and
  store the new time. ``loop()`` then runs thousands of times per second, and each pass costs almost
  nothing.
* ``unsigned long`` and subtraction matter here. ``millis()`` wraps around after about 49 days;
  writing ``now - lastEdge`` instead of comparing two absolute times keeps the comparison correct
  across that wrap.
* The button gets the same treatment, which is the debounce the push button project promised. A new
  level is accepted only if 50 ms have passed since the last accepted change, so the bouncing contact
  cannot toggle the heartbeat several times for one press.
* The LED still has to be switched **off** when the heartbeat stops. ``else if (ledOn)`` does that:
  without it the LED would freeze in whatever state it happened to be in.
* The report line once per second is the proof: it appears while the LED keeps its rhythm and while
  the button stays responsive. Nothing in this loop waits for anything.

**Expected result**

.. code-block:: text

   Blink Without Waiting
   Press the button to start or stop the heartbeat.
   1 s  1 beats  running
   2 s  2 beats  running
   heartbeat off
   3 s  2 beats  stopped
   heartbeat on
   4 s  3 beats  running

The two prompt lines come from ``setup()``. After that one line per second with the uptime and the
number of pulses, plus a ``heartbeat on`` or ``heartbeat off`` line whenever you press the button. The
LED pulses briefly once per second, and it stops immediately — not "after the current wait" — because
nothing is waiting.

3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and watch the monitor and the LED.

.. list-table::
    :widths: 44 56
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - press the button five times as fast as you can
        - every press counts: none is lost, because the loop is never busy
    *   - ``ON_MS`` ``200`` → ``50``
        - a short tick instead of a heartbeat, and the rhythm stays exact
    *   - ``OFF_MS`` ``800`` → ``2000``
        - a slower heartbeat, and the button still answers at once
    *   - ``DEBOUNCE_MS`` ``50`` → ``1``
        - one press now toggles the heartbeat two or three times: the contact bounce gets through
    *   - wait for the LED instead of comparing: put ``delay(800)`` in the heartbeat branch
        - the button becomes sluggish and presses are lost — this is the problem the project solves
    *   - delete the ``else if (ledOn)`` branch
        - stopping the heartbeat leaves the LED frozen in whatever state it was in

**Try it yourself.** No upload needed. Hold the button down and watch: ``heartbeat on`` or
``heartbeat off`` appears once, not repeatedly, because only a **change** of level is accepted. Now
press and release as fast as you can ten times — all ten appear, and the pulse counter in the report
line proves the loop kept running between them.

**Challenge.** Add a second, independent output: let a buzzer beep every three seconds while the
heartbeat runs, with its own timestamp. Two outputs and one input, all on separate schedules, with no
``delay()`` anywhere.

4. Troubleshooting
------------------

**The button still feels slow, or presses are lost**

* **Cause:** A ``delay()`` is still somewhere in the loop, or the interval is being waited out with ``while`` instead of compared.
* **Solution:** Search the sketch for ``delay`` — in this project there is none inside ``loop()``. Every timing decision compares ``millis()`` with a stored timestamp.

**One press toggles the heartbeat several times**

* **Cause:** The debounce window is too short, or the ``DEBOUNCE_MS`` check was removed.
* **Solution:** Keep the 50 ms rule. A mechanical contact bounces for a few milliseconds, so any window between 20 and 100 ms works.

**The heartbeat drifts, or the first pulse is late**

* **Cause:** The timestamps are left at 0, so the first interval is measured from power-on rather than from the first pulse.
* **Solution:** Set the timestamps in ``setup()`` after ``pinMode()``, as this sketch does — or start them with ``millis()`` when the output is switched on.

**The LED stays on when the heartbeat is stopped**

* **Cause:** The ``else if (ledOn)`` branch was deleted, so the last state is simply frozen.
* **Solution:** Keep it. Stopping a timed output always means actively driving it to its idle state.

**The sketch stops after about 49 days**

* **Cause:** Not this sketch: ``now - lastEdge`` is correct even across the ``millis()`` wrap. A comparison written as ``if (millis() > lastEdge + interval)`` is what breaks.
* **Solution:** Always subtract timestamps, never add them to the current value.

5. Summary
----------

You have removed the last ``delay()`` from a project. From here on, a sketch can watch several things
at once, and that is the difference between a toy and a device.

* ``delay()`` blocks the whole sketch; ``millis()`` keeps counting while the loop does other work
* Store a timestamp, compare ``now - last`` with the interval, and act when it has passed
* Subtracting two ``unsigned long`` timestamps survives the wrap after about 49 days
* The same timestamp pattern debounces a button without any blocking wait
* An output that is switched off has to be driven to its idle state explicitly

One project is left in this chapter, and it brings several things together: a sensor, an output, a
state, and now a timing that no longer blocks.
