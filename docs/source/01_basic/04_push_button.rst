.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _push_button:

04 Push Button
==============

Until now the board only talked. In this project it starts to listen: a push button tells the board what *you* want, and the LED follows. This is the moment a circuit becomes an **input** device.

In this lesson, you will learn to:

* Wire a push button and read it with ``digitalRead()``
* Give an input pin a defined level with a pull-up resistor
* Explain why a released button reads ``HIGH`` and a pressed one ``LOW``
* Switch that job over to the pull-up inside the chip, and drop the resistor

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

Two resistors are used: a **220 ohm** one for the LED, and a **10 kohm** one as the pull-up for the
button.

**Software Requirements**

The one-time setup is described on :doc:`/get_start/first_run`: the Arduino IDE, the board
package, the board **Arduino Nano ESP32** and the Serial Monitor at **115200 baud**. This project
needs nothing beyond it, and no extra library.

**Wiring**

The LED stays where it was in the previous project. The button is new, and it comes with a resistor
that does not go into the LED chain at all — it goes from the button's pin to ``3V3``.

.. list-table::
    :widths: 26 26 48
    :header-rows: 1

    *   - From
        - To
        - Note
    *   - ``D2``
        - 220 ohm resistor, then LED **anode**
        - the LED chain of the previous project, unchanged
    *   - LED **cathode**
        - a ``GND`` socket
        - the short leg
    *   - ``D5``
        - one leg of the push button
        - a **signal** pin, not a supply pin
    *   - the other leg of the button
        - a ``GND`` socket
        - must be a leg on the **opposite side** of the button
    *   - ``3V3``
        - 10 kohm resistor
        - its other leg goes to ``D5``, the same node as the button leg
    *   - 10 kohm resistor, second leg
        - ``D5``
        - the pull-up: holds ``D5`` at 3.3 V while nothing is pressed

.. note::

    **How a four-leg button is wired inside.** A push button of this kit has four legs, and the two
    legs on the **same side** are connected to each other permanently. Pressing joins the two sides.
    So one leg must come from one side and the other leg from the other side — two legs from the same
    side are always connected, and the button would then look pressed all the time.

    **The button sits across the middle of the breadboard**, one side in the row above the trench and
    one side below it. That keeps the two sides on separate rows, which is exactly what is needed.

    **The 10 kohm resistor is the pull-up.** It connects ``D5`` to ``3V3``, so ``D5`` sits at 3.3 V
    when nothing pulls it anywhere. When the button is pressed, it connects ``D5`` straight to
    ``GND``, and the pin drops to 0 V.

.. image:: /img/wiring/wiring_button_led.png
    :width: 100%
    :align: center
    :alt: Breadboard with a push button and an LED with its 220 ohm resistor, wired to D2, D5, 3V3 and GND

2. Code
-------

#. Open ``04_push_button.ino`` (**File > Open**, folder ``01_basic/04_push_button``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud** and press the button a few times.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

.. literalinclude:: ../_code/01_basic/04_push_button/04_push_button.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 1.5 s, D2 as output and D5 as input,
                           print the prompt line
   loop      ->  read D5      LOW  = button pressed   ->  LED on
                              HIGH = button released  ->  LED off
             ->  if the reading is different from the last one: print one line
             ->  wait 10 ms, then read again

**How It Works**

* A push button is a switch: the legs on its two sides are connected only while you keep it pressed.
  Everything else in this project follows from that.
* **An input pin needs a defined level.** A pin that is connected to nothing does not read "nothing"
  — it floats, and picks up whatever electric field is nearby, so ``digitalRead()`` returns a random
  value. The pull-up is what removes that randomness: 10 kohm between ``D5`` and ``3V3`` holds the
  pin at a known 3.3 V.
* **Why 10 kohm?** The value has one job: hold the level, without wasting current. With the button
  pressed, the resistor carries ``3.3 V / 10 kohm = 0.33 mA`` — practically nothing. A much smaller
  value would waste current, a much larger one would be easy to disturb.
* **The chip can do this itself.** ``pinMode(pin, INPUT_PULLUP)`` switches on a resistor inside the
  chip, between the pin and 3.3 V, and then no external resistor is needed. This project uses
  ``INPUT`` — read only, no internal resistor — so that you can see the external one doing the work
  and can take it out to watch what happens. From the next project on, the course uses
  ``INPUT_PULLUP`` and every button and switch is wired without a resistor.
* Because of the pull-up, the pin reads ``HIGH`` while the button is released, and the button pulls
  it down to ``LOW`` when it is pressed. This is the opposite of what most beginners expect, which is
  why the sketch asks ``digitalRead(BUTTON_PIN) == LOW``.
* ``digitalWrite(LED_PIN, pressed ? HIGH : LOW)`` is the short form of an ``if``/``else``. The LED
  simply follows the button, which is called a **level** control — the switch does not remember
  anything.
* The sketch prints only when the reading is different from the previous pass. Printing on every
  pass would fill the monitor with hundreds of identical lines per second and hide the interesting
  moment.

**Expected result**

.. code-block:: text

   Push Button - press the button to light the LED
   Button pressed  -> LED on
   Button released -> LED off
   Button pressed  -> LED on

The prompt appears once, about 1.5 seconds after the board starts. After that there is one line per
change, and the LED on the breadboard is on exactly while the button is held down.

A mechanical push button typically bounces for a few milliseconds when it closes, and this sketch does
not filter that out, so you may occasionally see two lines from a single press. That is not a wiring
fault; the next projects show how to debounce a button properly.

3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and watch the LED and the monitor.

.. list-table::
    :widths: 44 56
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``delay(10)`` → ``200``
        - the button is read only five times a second, so a quick tap can be missed
    *   - ``delay(10)`` → ``0``
        - the same behaviour, and the board does nothing but poll the pin: the delay only sets how
          often the button is read
    *   - ``pinMode(BUTTON_PIN, INPUT)`` → ``INPUT_PULLUP``, and then **remove the 10 kohm resistor**
        - exactly the same behaviour: the chip's own pull-up has taken over — this is how the rest
          of the course wires a button
    *   - remove the 10 kohm resistor and keep ``INPUT``
        - the LED and the monitor behave at random: ``D5`` now floats, and your hand near the wire is
          enough to switch it
    *   - ``digitalRead(BUTTON_PIN) == LOW`` → ``== HIGH``
        - the logic is inverted: the LED is on while the button is released
    *   - delete the ``if`` block and print on every pass
        - the monitor fills with hundreds of identical lines per second and the change is invisible

**Try it yourself.** Remove the 10 kohm resistor, upload the sketch unchanged, and hold your hand
near the wire. Then put the resistor back and try again. The difference between a floating pin and a
defined one is the whole point of this project.

**Challenge.** Add a second button on ``D4`` and light the LED only when **both** buttons are held.
Combine the two readings with ``&&``, and print which of the two is still missing. Wire the second
button without a resistor and declare it with ``INPUT_PULLUP`` — the next project does it that way for
everything.

4. Troubleshooting
------------------

**The LED is on all the time and goes off when I press the button**

* **Cause:** The comparison is inverted, or the button is wired to ``3V3`` instead of ``GND``. With a pull-up, a pressed button reads ``LOW`` — an LED that is on while you press is a *different* logic, not a fault.
* **Solution:** Check which way the button goes: one leg on ``D5``, the other on ``GND``. If you prefer the other behaviour, swap the two branches of the ``? :`` instead of moving wires.

**The button does nothing at all**

* **Cause:** Both legs of the button are on the **same side**, so they are connected permanently and pressing changes nothing — or the second leg does not reach ``GND``.
* **Solution:** Take one leg from each side of the button and check with a jumper wire that the ``GND`` leg really reaches a ``GND`` socket. Then confirm in the sketch that ``BUTTON_PIN`` names the pin you used.

**The reading jumps, or one press prints several lines**

* **Cause:** The contacts bounce for a few milliseconds when the button closes, and this sketch reads the pin ten milliseconds apart without filtering.
* **Solution:** For a level control this is harmless — the LED only flickers for a few milliseconds. To get exactly one line per press, record ``millis()`` of the last accepted change and ignore changes that arrive sooner than about 50 ms. The later projects do that.

**The LED flickers by itself while nobody touches the button**

* **Cause:** The pull-up is missing, so ``D5`` floats. A floating input picks up noise.
* **Solution:** Check the 10 kohm resistor: one leg on ``D5``, the other on ``3V3``, and the same node as the button. Or use ``INPUT_PULLUP`` and remove the resistor entirely.

**The project works, but the Serial Monitor is full of text**

* **Cause:** The ``if`` statement that compares the reading with the previous one was removed.
* **Solution:** Keep the ``lastPressed`` variable and print inside the ``if`` block only.

5. Summary
----------

Your board can now listen. This one small change — an input that changes the behaviour of an output — is the basis of every interactive device you will build.

* An input pin must never be left floating; a pull-up resistor gives it a defined level
* A button to ``GND`` therefore reads ``LOW`` when it is pressed, and ``HIGH`` when it is released
* The pull-up can be a resistor you place, or the one inside the chip: ``INPUT`` reads the pin, ``INPUT_PULLUP`` reads it and switches the internal pull-up on
* ``digitalRead()`` returns the state of a pin, and ``? :`` turns that state into an output in one line
* Comparing the new reading with the previous one keeps a project and its log quiet

A button that controls an LED is already useful, but a button that *remembers* what happened — that is a switch. The tilt switch in the next project does exactly that, and it needs no resistor any more.
