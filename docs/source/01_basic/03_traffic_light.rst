.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _traffic_light:

03 Traffic Light
================

A traffic light is nothing but three LEDs that are never allowed to be on at the same time. Building it teaches you something that every smart device needs: a **sequence** — the idea that a project moves through a fixed order of states, one after the other.

In this lesson, you will learn to:

* Drive three LEDs from three pins
* Build a sequence of states with ``delay()``
* Write one function that every phase of the sequence calls
* Reuse that function instead of repeating the same five lines three times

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

Three LEDs are needed, one red, one yellow and one green, and **three** 220 ohm resistors,
one per LED.

**Software Requirements**

The one-time setup is described on :doc:`/get_start/first_run`: the Arduino IDE, the board
package, the board **Arduino Nano ESP32** and the Serial Monitor at **115200 baud**. This project
needs nothing beyond it, and no extra library.

**Wiring**

Each LED gets its own pin and its own resistor. The three chains are identical, only the colour
changes: pin, resistor, anode, cathode, and back to ``GND``.

.. list-table::
    :widths: 20 20 60
    :header-rows: 1

    *   - Pin
        - Through
        - To
    *   - ``D2``
        - 220 ohm resistor
        - red LED **anode** (the long leg)
    *   - ``D3``
        - 220 ohm resistor
        - yellow LED **anode** (the long leg)
    *   - ``D4``
        - 220 ohm resistor
        - green LED **anode** (the long leg)
    *   - all three cathodes
        - —
        - a ``GND`` socket of the expansion board

.. note::

    **The cathodes may share one row.** All three short legs go to ``GND``, and a breadboard row
    of five holes is connected inside, so all three can sit in the **same** row — that row is then
    the common ground, and one jumper wire from it to a ``GND`` socket is enough.

    **Keep the three chains apart.** Each resistor-anode pair needs rows of its own. If two chains
    land in the same row, the two pins are connected to each other.

    **Anode towards the resistor.** The long leg of an LED is the anode and sits on the resistor
    side, the short leg is the cathode and sits on the ``GND`` side. A reversed LED stays dark and
    nothing breaks.

.. image:: /img/wiring/wiring_traffic_light.png
    :width: 100%
    :align: center
    :alt: Breadboard with a red, a yellow and a green LED, each through its own 220 ohm resistor, wired to D2, D3, D4 and GND

2. Code
-------

#. Open ``03_traffic_light.ino`` (**File > Open**, folder ``01_basic/03_traffic_light``).
#. Check the board and the port in the **Tools** menu, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud**.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

.. literalinclude:: ../_code/01_basic/03_traffic_light/03_traffic_light.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 1.5 s, D2, D3 and D4 as outputs,
                           all LEDs off, print "Traffic Light"
   loop      ->  showPhase("Stop  - red",    D2, 3000 ms)
             ->  showPhase("Go    - green",  D4, 3000 ms)
             ->  showPhase("Wait  - yellow", D3, 1000 ms)
             ->  back to red, forever

**How It Works**

* Each LED has its own pin, and each pin is set to ``OUTPUT`` in ``setup()``. Three LEDs therefore
  need three pins and three resistors.
* ``showPhase()`` is **one function that serves every phase**. It takes three arguments — the name
  to print, the pin to switch on, and how long the phase lasts — and does the same four things for
  all of them: switch everything off, switch one LED on, print the name, wait.
* ``allLedsOff()`` is called at the **start of** ``showPhase()``, not by the phases themselves. That
  is what guarantees exactly one LED is lit: whatever the previous phase left behind is cleared
  first, so a phase never has to know what came before it.
* The print happens **before** the ``delay()``, which is why the line in the monitor belongs to the
  light you are looking at: the name appears as the phase begins.
* Writing your own function pays off when the sequence grows. A fourth phase is **one more line**
  in ``loop()`` — one more ``showPhase()`` call — instead of another five statements written out by
  hand. Nothing inside ``showPhase()`` has to change.
* ``delay()`` stops the board for the whole phase: while the red light is on, the sketch is asleep
  and cannot check anything. Real traffic lights keep watching the road while they wait. That idea —
  *wait, but keep looking at the world* — comes back when the course replaces ``delay()`` with
  ``millis()``.

**Expected result**

.. code-block:: text

   Traffic Light
   Stop  - red
   Go    - green
   Wait  - yellow
   Stop  - red

The first line comes from ``setup()`` and appears once, about 1.5 seconds after the board starts.
Then one line per phase: red for three seconds, green for three seconds, yellow for one second, and
the cycle repeats — one full round takes seven seconds.

The extra spaces in the phase names are not a typo. ``Stop``, ``Go`` and ``Wait`` are padded to the
same width so that the three names line up under each other in the monitor.

3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and watch the crossing.

.. list-table::
    :widths: 44 56
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``RED_TIME`` ``3000`` → ``6000``
        - red lasts twice as long, and the wait becomes noticeable
    *   - ``GREEN_TIME`` ``3000`` → ``800``
        - green flashes past, so the one second of yellow suddenly feels long
    *   - ``YELLOW_TIME`` ``1000`` → ``300``
        - the warning becomes a blink, and the crossing feels less safe
    *   - swap the last two ``showPhase()`` calls, so yellow comes before green
        - the LEDs still work and the order is wrong: a sequence no driver would expect
    *   - add a fourth red LED on ``D6`` with its own resistor, and one more ``showPhase()`` call
        - a fourth phase appears from a single added line — the function did not have to change
    *   - delete the ``delay()`` line inside ``showPhase()``
        - all three names scroll past instantly and only the last LED stays lit: the delays are what
          make the states visible

**Try it yourself.** No upload needed this time. Press **RESET** and count the seconds out loud as
the crossing runs, then read ``RED_TIME``, ``GREEN_TIME`` and ``YELLOW_TIME`` at the top of the
sketch: are those three numbers the whole timing of the project?

**Challenge.** Build a pedestrian crossing. The normal cycle runs, but a push button on ``D5`` may
request a red phase. Wire the button between ``D5`` and ``GND``, declare it with
``pinMode(D5, INPUT_PULLUP)`` — without the pull-up a pin that is wired to nothing reads a random
value — and read it at the start of every phase. When it was pressed, shorten the green time. The
next project takes push buttons apart properly; here it is enough that the crossing reacts.

4. Troubleshooting
------------------

**Only one or two LEDs light up**

* **Cause:** The dark LED is reversed, or one of its legs does not really touch the metal strip inside the breadboard.
* **Solution:** Check the direction of every LED (long leg towards the resistor) and follow each connection row by row. Build one LED first, test it, and only then add the next one.

**Two LEDs light up together, or the colours look mixed**

* **Cause:** Two of the three chains share a row of holes. Rows are connected inside the breadboard, so both pins are driving the same node.
* **Solution:** Move one of the two chains at least one row further apart. Each resistor-anode pair needs rows of its own; only the three cathodes may share the ``GND`` row.

**The LEDs light up in the wrong order**

* **Cause:** The wires of two LEDs are swapped on the board, or the pin numbers in the sketch do not match the wiring.
* **Solution:** Compare the colour of each LED with ``RED_LED``, ``YELLOW_LED`` and ``GREEN_LED`` in the sketch. If you changed the wiring on purpose, change the pin numbers in the sketch instead of moving the wires.

**The cycle is much faster or slower than expected**

* **Cause:** One of the three time constants was changed, or a ``delay()`` is missing so a phase is skipped.
* **Solution:** Look at ``RED_TIME``, ``GREEN_TIME`` and ``YELLOW_TIME`` at the top of the sketch; they are the only places that decide the timing.

**Nothing appears in the Serial Monitor**

* **Cause:** The monitor is set to another speed than 115200 baud, or it was closed when the board restarted.
* **Solution:** Set the speed to **115200** and press **RESET** on the board. Uploading closes the monitor, so open it again after every upload.

5. Summary
----------

You built a device with a state machine: three outputs, a fixed order and its own timing. This is the same structure that a washing machine, a coffee maker or a robot arm uses.

* Several outputs are driven by several pins, and every LED keeps its own resistor
* One function, ``showPhase()``, serves every phase — a new phase is one more call, not five more lines
* A sequence is built from states and durations, and ``delay()`` is the simplest way to time them
* ``delay()`` also stops everything else for that time, which is why the later projects replace it with ``millis()``
* The Serial Monitor shows which state the device is in, which is how you debug a device that runs too fast to watch

The next project takes the opposite direction: instead of only switching things on, the board will start **listening** to a push button.
