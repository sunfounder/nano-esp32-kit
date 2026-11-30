.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _rgb_color_mixer:

07 RGB Color Mixer
==================

Three LEDs in one package, one pin for each colour: with an RGB LED you can mix light the way a painter mixes paint, except that light mixes additively — red and green make yellow, and all three together make white.

In this lesson, you will learn to:

* Identify the four legs of a common cathode RGB LED
* Control three PWM channels at the same time
* Mix the primary colours into secondary colours
* Write your own function with parameters that makes the code readable

1. Setup
--------

**What You Need**

**What You Need**

.. list-table::
    :widths: 30 20
    :header-rows: 1

    *   - COMPONENT
        - PURCHASE LINK

    *   - Arduino Nano ESP32
        - \-
    *   - Nano ESP32 Expansion Board
        - \-
    *   - :ref:`cpn_breadboard`
        - \-
    *   - :ref:`cpn_wires`
        - \-
    *   - :ref:`cpn_resistor`
        - \-
    *   - :ref:`cpn_rgb_led`
        - \-

**Software Requirements**

Same as in the first project of this chapter: **Arduino IDE 2.x**, the **Arduino ESP32 Boards** package, the board **Arduino Nano ESP32**, Serial Monitor at **115200 baud**.

**Wiring**

The RGB LED has one common leg — the **longest** leg — which goes to ``GND``. The three remaining legs go to ``D3``, ``D5`` and ``D6``, each through its own 220 ohm resistor.

.. list-table::
    :widths: 24 30 46
    :header-rows: 1

    *   - Nano ESP32
        - Component
        - Note
    *   - ``D3``
        - 220 ohm resistor -> red leg
        - the leg next to the common leg
    *   - ``D5``
        - 220 ohm resistor -> green leg
        - middle leg
    *   - ``D6``
        - 220 ohm resistor -> blue leg
        - the leg at the other end
    *   - ``GND``
        - common leg
        - the **longest** leg of the RGB LED

.. The wiring diagram of this project is not drawn yet. When the picture is ready,
.. save it as /img/wiring/wiring_rgb_led.png and replace this comment with:
..
.. image:: /img/wiring/wiring_rgb_led.png
    :width: 100%
    :align: center

.. note::

    If the colours of your LED are wrong — for example red and green swapped — the LED is
    probably wired in a different order. Simply swap the three wires and check the result again.
    For a **common anode** RGB LED the common leg goes to ``3V3`` instead of ``GND`` and the
    sketch has to invert every value; the sketch contains a switch for that case.

2. Code
-------

#. Open ``07_rgb_color_mixer.ino`` (**File > Open**, folder ``01_basic/07_rgb_color_mixer``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud** — the name of each colour is printed while it is shown.

.. literalinclude:: ../_code/01_basic/07_rgb_color_mixer/07_rgb_color_mixer.ino
   :language: cpp
   :linenos:

**How It Works**

* An RGB LED is three LEDs that share one leg. Three pins therefore drive three colours, and each colour has its own 220 ohm resistor so that the three currents cannot influence each other.
* Because the common leg is connected to ``GND``, this is a **common cathode** LED: current flows from the pin, through the colour, to ``GND``. A ``HIGH`` value switches a colour on.
* ``setColor(red, green, blue)`` is the heart of the sketch. It takes three values between ``0`` and ``255`` and writes them with ``analogWrite()``, so every colour can be dimmed individually.
* ``invertValue()`` keeps the sketch usable for a **common anode** LED as well: there the common leg sits at 3.3 V and the pins have to sink the current, so every value is turned into ``255 - value``. One constant, ``COMMON_ANODE``, switches between the two types.
* The colours are not magic numbers. ``255, 255, 0`` means "red and green at full brightness, blue off", and red plus green light looks yellow to the eye. Setting all three channels to the same value gives white — but only if the values are equal.

3. Experiment
-------------

**Make it yours.** One value at a time, then upload again.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - change the three values in ``loop``
        - a different colour; every colour is three numbers 0 to 255
    *   - set red 255, green 255, blue 255
        - white - all three LEDs on
    *   - set all three to 0
        - off, then try 1, 1, 1: the smallest step is not visible
    *   - ``COMMON_ANODE`` ``false`` → ``true``
        - the colours invert, because the LED type changed


.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Try this
        - What happens
    *   - Call ``showColor("Dim red", 60, 0, 0)`` at the end of ``loop()``
        - A dark red, because only a quarter of the red channel is used
    *   - Set all three channels to ``128``
        - A grey-white at half brightness
    *   - Set ``COMMON_ANODE`` to ``true`` and upload again
        - With a common cathode LED every colour is now inverted — the quickest way to see what the flag does
    *   - Swap the red and the green wire
        - The mixed colours change; for example "yellow" now looks like something else
    *   - Change the fade at the end to start from ``setColor(0, 0, 0)``
        - The rainbow starts from darkness and grows into colour

**Challenge.** Build a colour thermometer: read the thermistor of the kit on ``A0`` and set the colour of the LED from blue (cold) to red (warm). Use ``showColor()`` as a guide and map the sensor value onto the three channels.

4. Troubleshooting
------------------

**Only one or two colours appear**

* **Cause:** One leg of the RGB LED is not really in the breadboard, or its resistor misses the row of that leg.
* **Solution:** Slide the LED out and in again, press every resistor firmly into place, and test one colour at a time with ``setColor()``.

**The LED is bright even when all three values are 0**

* **Cause:** The common leg is connected to ``3V3``, so the LED is a common anode type and the sketch has to invert the values.
* **Solution:** Set ``COMMON_ANODE`` to ``true`` in the sketch, or move the common leg to ``GND``.

**White looks pinkish or greenish**

* **Cause:** The three colours of an RGB LED never have exactly the same brightness, so equal values do not give a perfect white.
* **Solution:** Fine-tune by hand: reduce the strongest channel until the white looks neutral, for example ``setColor(255, 210, 200)``.

**The colours are mixed but nothing fades**

* **Cause:** ``digitalWrite()`` was used instead of ``analogWrite()``, so each channel is either fully on or fully off.
* **Solution:** Keep ``analogWrite()`` in ``setColor()``; only then can the channels be dimmed and mixed smoothly.

5. Summary
----------

You can now produce thousands of colours with three pins. Mixing PWM channels is the same technique that drives the WS2812 strip and the TFT backlight later in this course.

* An RGB LED is three LEDs with one shared leg, and every colour needs its own resistor
* Common cathode means the common leg goes to ``GND``; for common anode connect it to ``3V3`` and invert the values
* Light mixes additively: red plus green is yellow, everything together is white
* Functions with parameters — ``setColor()``, ``showColor()`` — keep a colourful sketch readable

Light already works well. The next project leaves light behind and makes some noise, with a buzzer that is switched by a transistor.
