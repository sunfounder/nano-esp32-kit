.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _light_sensor:

11 Light Sensor
===============

Instead of turning a knob, you can let the light in the room set the value. A photoresistor changes its resistance with brightness, and with one fixed resistor next to it, that resistance becomes a voltage the board can read.

In this lesson, you will learn to:

* Build a voltage divider with a sensor and a fixed resistor
* Turn an ADC reading into a voltage and a percentage
* Recognise the difference between a sensor that only reacts to light and one that measures it
* Watch a value change continuously in the Serial Monitor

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
    *   - :ref:`cpn_photoresistor`
        - \-

**Software Requirements**

Same as in the first project of this chapter: **Arduino IDE 2.x**, the **Arduino ESP32 Boards** package, the board **Arduino Nano ESP32**, Serial Monitor at **115200 baud**.

**Wiring**

The photoresistor and the 10 kohm resistor form a voltage divider between ``3V3`` and ``GND``; the point where they meet goes to ``A0``.

.. list-table::
    :widths: 24 30 46
    :header-rows: 1

    *   - Nano ESP32
        - Component
        - Note
    *   - ``3V3``
        - photoresistor, first leg
        - either leg works, a photoresistor has no polarity
    *   - photoresistor, second leg
        - ``A0`` **and** the 10 kohm resistor
        - both in the same row of the breadboard
    *   - other leg of the 10 kohm resistor
        - ``GND``
        - the fixed leg of the divider

.. The wiring diagram of this project is not drawn yet. When the picture is ready,
.. save it as /img/wiring/wiring_photoresistor.png and replace this comment with:
..
.. image:: /img/wiring/wiring_photoresistor.png
    :width: 100%
    :align: center

2. Code
-------

#. Open ``11_light_sensor.ino`` (**File > Open**, folder ``01_basic/11_light_sensor``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud**, then cover the photoresistor with your hand.

.. literalinclude:: ../_code/01_basic/11_light_sensor/11_light_sensor.ino
   :language: cpp
   :linenos:

**How It Works**

* A photoresistor (also called an LDR, light dependent resistor) is made of a semiconductor whose resistance drops when light falls on it. The 5516 in this kit has about 5 to 10 kohm in bright light and more than 200 kohm in the dark.
* The board cannot read a resistance, only a voltage. The fixed 10 kohm resistor turns the changing resistance into a changing voltage: with two resistors in series, the voltage at the point between them follows the ratio of the two resistances.
* In this circuit the photoresistor is the **upper** leg. More light means less resistance in the upper leg, which means a **higher** voltage at ``A0`` and a **larger** number in the sketch.
* ``voltage = adcValue * REFERENCE_VOLTAGE / ADC_MAX`` converts the reading back into volts. The result is only as accurate as the 3.3 V reference of the board, which is why the sketch prints the raw value as well — the raw number is what you compare in your own projects.
* The percentage is calculated with ``map()``. It is not a calibrated lux value; it is a convenient scale from "dark" to "bright" for this specific circuit, which is exactly what a threshold switch needs later.

.. note::

   **Why ``A0`` and not another pin?** ``A0`` is GPIO 1, which belongs to the chip's first
   analog unit - the one that keeps working even with Wi-Fi on. The table of all eight analog
   pins, and the second unit they lose when the radio is active, is on the
   :doc:`Nano ESP32 page </get_start/nano_esp32>`.

3. Experiment
-------------

**Make it yours.** One value at a time, then upload again.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - cover the sensor with your hand
        - the percentage falls sharply; that number is the whole reading
    *   - shine a phone torch at it
        - it rises towards 100, then stops - the ADC cannot go higher
    *   - ``delay(300)`` → ``50``
        - six times the readings per second, and the value jumps around more
    *   - watch the percentage near a window
        - a slow drift: light changes with the room, not with the board


.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Try this
        - What happens
    *   - Shine the torch of your phone on the photoresistor
        - The reading climbs to its maximum, the LED of the torch is far brighter than the room
    *   - Swap the photoresistor and the 10 kohm resistor
        - The meaning of the value is inverted: more light now gives a smaller number
    *   - Replace the 10 kohm resistor with a 1 kohm resistor
        - The value becomes more sensitive in bright light and less useful in the dark
    *   - Replace it with a 100 kohm resistor
        - The other way round: sensitive in the dark, saturated in bright light
    *   - Print a line of ``#`` characters whose length follows the value
        - A bar graph in text, a simple way to see a trend at a glance

**Challenge.** Let the board decide when it is dark: if the reading falls below a value that you measured with your hand over the sensor, switch the LED on ``D2`` on. That is the automatic night light of the next chapter, built from parts you already know.

4. Troubleshooting
------------------

**The value never changes**

* **Cause:** The photoresistor and the fixed resistor are not connected to the same row, so ``A0`` is not part of the divider.
* **Solution:** Check that the second leg of the photoresistor, one leg of the 10 kohm resistor and the wire to ``A0`` all sit in the same row of the breadboard.

**The value is stuck at 0 or at 4095**

* **Cause:** One end of the divider is not connected: without the connection to ``3V3`` the pin is pulled to 0 V, without the connection to ``GND`` it floats to 3.3 V.
* **Solution:** Follow both ends of the divider: photoresistor to ``3V3``, resistor to ``GND``.

**The reading is noisy even though the light does not change**

* **Cause:** The ADC of the ESP32 always has a few counts of noise, and bright artificial light also flickers at 100 Hz.
* **Solution:** Average several readings, or accept the noise. For a threshold decision, add a little **hysteresis**: switch on below 1200 and off again only above 1400, so a flickering value cannot chatter.

**Covering the sensor changes the value only a little**

* **Cause:** Light still reaches the photoresistor from the side, or the room is very dim to begin with.
* **Solution:** Cover it completely with your hand or a small box and compare the value with the one in a bright room; the difference should be large.

5. Summary
----------

You built your first sensor. The pattern — sensor plus fixed resistor equals voltage — works for many of the components in this kit.

* A photoresistor changes its resistance with the light; the board can only measure voltage
* A fixed resistor next to the sensor forms a voltage divider and turns resistance into voltage
* The raw ADC value is the number to work with; volts and percentages are for humans
* Where the sensor sits in the divider decides the direction of the reading

The next sensor measures something you cannot see at all: temperature. It needs a little mathematics, because a thermistor does not change its resistance in a straight line.
