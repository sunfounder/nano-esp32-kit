.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _rgb_color_mixer:

07 RGB Color Mixer
==================

Three LEDs in one package, one pin for each colour: with an RGB LED you can mix light the way a
painter mixes paint, except that light mixes additively — red and green make yellow, and all three
together make white.

In this lesson, you will learn to:

* Wire a four-leg RGB LED and tell its legs apart
* Control three PWM channels at the same time
* Mix the primary colours into secondary colours
* Write your own function with parameters that keeps the code readable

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
    *   - :ref:`cpn_rgb_led`
        - \-

The LED of this kit is a **common cathode** type, and it needs **three** 220 ohm resistors — one per
colour, never one for all three.

**Software Requirements**

The one-time setup is described on :doc:`/get_start/first_run`: the Arduino IDE, the board
package, the board **Arduino Nano ESP32** and the Serial Monitor at **115200 baud**. This project
needs nothing beyond it, and no extra library.

**Wiring**

The longest leg is the shared one and goes to ``GND``. The other three legs go to ``D3``, ``D5`` and
``D6``, each through its own resistor.

.. list-table::
    :widths: 26 26 48
    :header-rows: 1

    *   - From
        - To
        - Note
    *   - ``D3``
        - 220 ohm resistor, then the **red** leg
        - the leg next to the shared one
    *   - ``D5``
        - 220 ohm resistor, then the **green** leg
        - the middle leg
    *   - ``D6``
        - 220 ohm resistor, then the **blue** leg
        - the leg at the far end
    *   - shared leg
        - a ``GND`` socket
        - the **longest** leg of the four

.. note::

    **Telling the legs apart.** Hold the LED with its legs towards you and look for the small flat
    cut in the plastic rim. The leg nearest that cut is **red**; then come the shared (longest) leg,
    green and blue.

    **If the colours come out wrong** — red showing as green, for example — the three wires are in
    the wrong order. Move the wires, not the code: the sketch is right, the LED is just wired
    differently.

    **If your LED is a common anode type**, the shared leg goes to ``3V3`` instead of ``GND`` and
    the pins have to sink the current, so every value must be inverted. Set ``COMMON_ANODE`` to
    ``true`` in the sketch and it does that for you. The LED of this kit is the common cathode type,
    so leave it at ``false``.

.. image:: /img/wiring/wiring_rgb_led.png
    :width: 100%
    :align: center
    :alt: Breadboard with an RGB LED and three 220 ohm resistors, wired to D3, D5, D6 and GND

2. Code
-------

#. Open ``07_rgb_color_mixer.ino`` (**File > Open**, folder ``01_basic/07_rgb_color_mixer``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud** — the name of each colour is printed while it is
   shown.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

.. literalinclude:: ../_code/01_basic/07_rgb_color_mixer/07_rgb_color_mixer.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 1.5 s, D3, D5 and D6 as outputs,
                           all three colours off, print "RGB Color Mixer"
   loop      ->  showColor():  write the three values, print the name, wait 0.9 s
             ->  red, green, blue
             ->  yellow, cyan, magenta, white, orange
             ->  rainbow: 64 steps, red down and green up, 20 ms per step
             ->  back to red

**How It Works**

* An RGB LED is three LEDs that share one leg. Three pins therefore drive three colours, and each
  colour has its own 220 ohm resistor so that the three currents cannot influence each other.
* Because the shared leg is connected to ``GND``, this is a **common cathode** LED: current flows
  from the pin, through the colour, to ``GND``. A high value switches a colour on.
* ``setColor(red, green, blue)`` is the heart of the sketch. It takes three values between ``0`` and
  ``255`` and writes them with ``analogWrite()``, so every colour can be dimmed on its own. Three
  channels in one call is what makes this a *mixer* rather than three separate projects.
* ``showColor()`` adds the name and the pause: it sets the colour, prints the name and waits 0.9 s.
  The print comes **after** the switch, so the line in the monitor belongs to the colour you are
  looking at.
* ``invertValue()`` is there for the **common anode** LED: its shared leg sits at 3.3 V and the pins
  have to sink the current, so every value is turned into ``255 - value``. One constant,
  ``COMMON_ANODE``, switches between the two types — and it describes **the LED**, not the code, so
  it has to match the part in your hand.
* The colours are not magic numbers. ``255, 255, 0`` means "red and green at full brightness, blue
  off", and red plus green looks yellow to the eye. All three at the same value gives white — as
  neutral as the three LEDs allow.
* The rainbow at the end is a single ``for`` loop: red fades down while green fades up, and blue is
  held at ``128``. Changing one channel at a time is enough to walk around the colour wheel.

**Expected result**

.. code-block:: text

   RGB Color Mixer
   Red
   Green
   Blue
   Yellow  (red + green)
   Cyan    (green + blue)
   Magenta (red + blue)
   White   (all three)
   Orange  (dimmed)
   Rainbow

The first line comes from ``setup()``. Then one name every 0.9 seconds, each with the matching colour
on the LED, and finally the rainbow: about 1.3 seconds of colour sliding from red through green
before the sketch starts over with red.

The spaces inside the names are padding — ``Yellow``, ``Cyan`` and ``Magenta`` are padded so the
parentheses line up under each other.

3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and watch the LED.

.. list-table::
    :widths: 44 56
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - the three values in one ``showColor()`` call
        - a different colour; every colour is just three numbers from 0 to 255
    *   - all three values to ``255``
        - white; and ``0, 0, 0`` is off, while ``1, 1, 1`` looks exactly like off
    *   - ``COMMON_ANODE`` ``false`` → ``true``, with the LED unchanged
        - every colour comes out inverted, because the flag now describes an LED you do not have
    *   - swap the red and the green wire
        - "yellow" turns green-ish and "red" shows green: the code is still right, the wiring is not
    *   - ``delay(900)`` → ``200``
        - the show runs faster; the names scroll past while the colours flash by
    *   - ``analogWrite()`` → ``digitalWrite()`` in ``setColor()``
        - only bright or dark is left: 255 counts as on, everything else as off, so the mixes and
          the rainbow disappear

**Try it yourself.** No upload needed for the first half: watch which of the eight names looks least
like its name. Most RGB LEDs give a slightly pink or green white, because the three colours are not
equally bright. Then fix it in ``loop()``: ``setColor(255, 210, 200)`` instead of ``255, 255, 255``
is a good start, and you can tune the two numbers until the white looks neutral.

**Challenge.** Build a colour thermometer: read the thermistor of the kit on ``A0`` — the divider from
the thermistor project of chapter 1 — and set the colour of the LED from blue (cold) to red (warm).
Map the reading onto the three channels; ``setColor()`` does the rest.

4. Troubleshooting
------------------

**Only one or two colours appear**

* **Cause:** One leg of the RGB LED is not really in the breadboard, or its resistor misses the row of that leg.
* **Solution:** Slide the LED out and in again, press every resistor firmly into place, and test one colour at a time with ``setColor(255, 0, 0)``, ``setColor(0, 255, 0)``, ``setColor(0, 0, 255)``.

**The colours are in the wrong order**

* **Cause:** The three wires are on the wrong legs. The legs sit in the order red, shared, green, blue — with the shared leg the longest.
* **Solution:** Move the wires. The sketch names the colours it is showing, so the monitor tells you which one you are looking at.

**The LED is bright even when all three values are 0**

* **Cause:** The shared leg is connected to ``3V3``, so the LED is a common anode type and the sketch has to invert the values.
* **Solution:** Set ``COMMON_ANODE`` to ``true`` in the sketch, or move the shared leg to ``GND``.

**White looks pinkish or greenish**

* **Cause:** The three colours of an RGB LED never have exactly the same brightness, so equal values do not give a perfect white.
* **Solution:** Fine-tune by hand: reduce the strongest channel until the white looks neutral, for example ``setColor(255, 210, 200)``.

**The colours are mixed but nothing fades**

* **Cause:** ``digitalWrite()`` was used instead of ``analogWrite()``, so each channel is either fully on or fully off.
* **Solution:** Keep ``analogWrite()`` in ``setColor()``; only then can the channels be dimmed and mixed smoothly.

5. Summary
----------

You can now produce thousands of colours with three pins. Every colour you see on a screen is made
the same way: three channels, mixed by the eye.

* An RGB LED is three LEDs with one shared leg, and every colour needs its own resistor
* Common cathode means the shared leg goes to ``GND`` and a high value switches the colour on; for a
  common anode LED it goes to ``3V3`` and every value is inverted
* Light mixes additively: red plus green is yellow, everything together is white
* Functions with parameters — ``setColor()``, ``showColor()`` — keep a colourful sketch readable
* Three dimmable channels were needed here and the board has eight, so there is room for more

Two later projects use exactly this technique: the potentiometer dimmer of this chapter and the fan
controller of the sensor chapter both drive their output with ``analogWrite()``.

Light already works well. The next project leaves light behind and makes some noise, with a buzzer
that is switched by a transistor.
