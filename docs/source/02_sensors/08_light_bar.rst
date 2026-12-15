.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _light_bar:

08 Light Bar
============

*You will turn the light reading of the light sensor into a bar of eight LEDs — one data wire, eight
colours at once.*

Everything so far drove **one** output: one LED, one buzzer, one motor. This part is different in
kind. It is a **chain of eight RGB LEDs**, and no pixel is just a lamp: each one has a small controller
built in, so it remembers its own colour and passes the rest of the message on.

That raises the question this lesson answers. Eight LEDs, each with its own colour and brightness —
**how many signal wires do you think that takes?** Eight? Three for colour and one more for
brightness? The answer is one, and the rest of this page is about how that is possible and what it
costs.

In this lesson, you will build:

* drive eight addressable LEDs from one pin
* turn a sensor reading into a number of lit pixels
* give each pixel its own colour
* keep the bar's brightness and current under control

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
    *   - :ref:`cpn_ws2812_bar`
        - \-
    *   - :ref:`cpn_phototransistor`
        - \-

The **WS2812 bar with eight pixels** comes with three wires already soldered, labelled ``5V``,
``DIN`` and ``GND`` on the board. The light sensor is the same phototransistor and 5.1 kohm resistor
as in the light sensor project of chapter 1.

**Software Requirements**

Install **Adafruit NeoPixel** from **Tools > Manage Libraries**. :doc:`/get_start/libraries` lists
every library the course uses.

**Wiring**

.. list-table::
    :widths: 30 26 44
    :header-rows: 1

    *   - From
        - To
        - Note
    *   - ``5V``
        - bar ``5V`` wire
        - the strip's own supply; the wire is labelled ``5V`` on the bar
    *   - a ``GND`` socket
        - bar ``GND`` wire
        - shared ground — the bar has no other reference
    *   - ``D7``
        - bar ``DIN`` wire
        - the one wire that carries all eight colours
    *   - ``3V3``
        - phototransistor, **short** leg
        - the collector
    *   - phototransistor, **long** leg
        - ``A0`` **and** the 5.1 kohm resistor
        - the emitter; all three in the same row
    *   - other leg of the 5.1 kohm resistor
        - a ``GND`` socket
        - turns the light-driven current into a voltage

.. image:: /img/wiring/wiring_light_bar.png
    :width: 100%
    :align: center
    :alt: Breadboard with a phototransistor feeding A0 and a 5.1 kohm resistor to GND, and the eight-pixel bar's 5V, GND and DIN wires on 5V, GND and D7

.. note::

    **Why the bar runs at 5 V while the data is 3.3 V.** A pixel decides what counts as a high
    bit by comparing the data line with its own supply, and the number in the WS2812 datasheet is
    70 % of it: 3.5 V at 5 V. The board's output is 3.3 V, a little under that number, and the
    pixels in this kit accept it - the bar lights and the eight colours arrive in the right order.
    The margin is thin, so keep the ``DIN`` jumper short, and a bar that flickers on a longer wire
    wants the 330 ohm series resistor. Powering the bar from ``3V3`` instead lifts the margin, at
    the cost of brightness.

    **Only one of the three wires carries data.** That one wire is enough because the pixels are
    chained: the message goes into the first pixel, and each one passes the rest of it on after
    lighting itself. A longer bar is the same single wire with more pixels on it — and a break in the
    middle leaves everything behind it dark.

    **What limits the length is current.** Every pixel adds its own draw, so eight of them at full
    brightness already ask for about half an amp. The sketch runs at a brightness of 80, which keeps
    this bar near 150 mA — fine on USB. A considerably longer bar needs its own supply instead of the
    board's 5 V rail.

2. Code
-------

#. Open ``08_light_bar.ino`` (**File > Open**, folder ``02_sensors/08_light_bar``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud**, then cover the sensor with your hand.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

**Expected result**

.. code-block:: text

   Light Bar - cover the sensor to empty the bar
   light 3120  lit 6/8
   light 3095  lit 6/8
   light  640  lit 1/8
   light  140  lit 0/8

The prompt comes from ``setup()``. After that one line about seven times per second: the averaged
reading and how many pixels it produces. In a lit room most of the bar is on and the top pixels are
orange-red; cover the sensor and it empties from the top down. The numbers are illustrative — measure
your own two calibration points and put them into ``DARK_LEVEL`` and ``BRIGHT_LEVEL``.

.. literalinclude:: ../_code/02_sensors/08_light_bar/08_light_bar.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, start the bar,
                           brightness 80, all pixels off, print the prompt
   loop      ->  average four readings of A0
             ->  map the reading onto 0 ... 8 lit pixels
             ->  clear the bar, colour the first "lit" pixels along a green-to-red ramp
             ->  show() sends the whole picture
             ->  print the reading and the count, wait 150 ms

**One wire, eight pixels.** The library keeps a small buffer in memory — one colour per pixel — and
``show()`` sends it out in one burst:

.. code-block:: cpp

   Adafruit_NeoPixel strip(PIXELS, STRIP_PIN, NEO_GRB + NEO_KHZ800);

   strip.begin();
   strip.setBrightness(80);
   strip.setPixelColor(0, strip.Color(red, green, 0));
   strip.show();

Nothing lights up until ``show()`` runs. That is a feature: you can build the whole picture first and
send it once, so the bar never shows a half-drawn bar.

**A reading becomes a count.** ``map()`` from the potentiometer dimmer returns a brightness; here it
returns *how many pixels* are lit, which is the same idea used on something that counts:

.. code-block:: cpp

   int lit = map(constrain(light, DARK_LEVEL, BRIGHT_LEVEL),
                 DARK_LEVEL, BRIGHT_LEVEL, 0, PIXELS);

``constrain()`` keeps the reading inside the two calibration points, so the ends of the bar do not
disappear. Without it, a very dark room would give a negative count and a very bright one more than
eight — both would be silently clipped by the loop instead of by you.

**Colour by position, not by pixel.** The ramp is computed from the loop index, so the bottom of the
bar is always green and the top always red, whatever the length:

.. code-block:: cpp

   uint8_t step = 255 / PIXELS;
   uint8_t red   = i * step;
   uint8_t green = 255 - i * step;

**Brightness is a limit, not a preference.** ``setBrightness()`` scales every colour on the way out. It
sets the current the bar draws and it also changes how the colours look: at very low values the dim
colours round to nothing and the ramp collapses to a few visible steps.



3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and watch the bar.

.. list-table::
    :widths: 44 56
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``setBrightness(80)`` → ``10``
        - a much dimmer bar, and fewer visible colour steps: the ramp is being rounded away
    *   - ``setBrightness(80)`` → ``255``
        - the bar is bright and washes out toward white; eight pixels at full white ask more than a USB port gives, so watch for a reset
    *   - ``NEO_GRB`` → ``NEO_RGB``
        - the colours swap: green and red trade places, because the bar's byte order is no longer what the library sends
    *   - ``PIXELS`` ``8`` → ``4``
        - only the first four pixels light, and the ramp is steeper — the rest of the bar stays dark
    *   - ``DARK_LEVEL`` ``300`` → ``1200``
        - the bar empties earlier: the lowest pixel now needs more light than before
    *   - remove ``constrain()``
        - the bar still stops at the ends, but the printed count goes negative or past eight: the clamp has moved from your code into the loop

**Try it yourself.** No upload needed. Hold the sensor at one brightness and watch the printed count:
the reading wanders by tens of counts while the count stays put. That is the same rounding that makes
a bar coarse — eight pixels is a display with eight states, not a measuring instrument.

**Challenge.** Turn the bar into a **level meter that fills from both ends**: the middle pixel is the
lowest reading, the outer pixels the highest, so the bar grows outward from the centre. It is the same
``lit`` count and a different index mapping — four lines at most.

4. Troubleshooting
------------------

**Nothing lights up, and the monitor shows a plausible reading**

* **Cause:** ``DIN`` is on the wrong pin, ``strip.show()`` never runs, or ``strip.begin()`` was left out.
* **Solution:** Check the data wire against ``STRIP_PIN`` and the three wires against the table. ``begin()`` has to run before anything else, and ``show()`` is the only call that reaches the bar.

**The whole bar flashes random colours**

* **Cause:** The data wire is loose or too long, and the first pixel is receiving noise.
* **Solution:** Press the wire in firmly and keep it short. A 330 ohm resistor in series with ``DIN`` and a 100 nF capacitor across ``5V`` and ``GND`` clean up a marginal signal — the two parts are in the kit for exactly this.

**The colours are wrong: red looks green**

* **Cause:** The bar's internal byte order does not match ``NEO_GRB``.
* **Solution:** Change the third argument to ``NEO_RGB``. The physical bar has not changed; only the order of the three bytes in the message.

**The bar only lights the first pixel, whatever the reading**

* **Cause:** ``PIXELS`` is smaller than the bar, or the bar was built for fewer pixels than it has.
* **Solution:** Count the pixels and set ``PIXELS`` to that number. Everything beyond it is simply left dark.

**The board resets when the bar is bright**

* **Cause:** Eight pixels at full white ask for close to half an amp, and that comes out of the same USB supply the board runs from: the port gives about 500 mA in total.
* **Solution:** Lower ``setBrightness()``. The sketch already runs at 80, so a bar that still resets is a longer one, and a longer bar needs its own supply next to the pixels.

5. Summary
----------

* An addressable bar is a chain: one data pin, one buffer of colours, one ``show()``
* Each pixel keeps its own colour, so a position can carry meaning
* ``map()`` plus ``constrain()`` turns a sensor reading into a count that cannot run off the end
* Brightness sets the current; the number of lit pixels does too
* Add the two spare parts — a 330 ohm series resistor and a 100 nF capacitor — before you blame the code for flicker

Next you move something instead of lighting something: a servo turns a number into an angle, and the
temperature becomes a dial you can read across the room.
