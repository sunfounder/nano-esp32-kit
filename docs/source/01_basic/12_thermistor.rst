.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _thermistor:

12 Thermistor
=============

The light sensor changed its value in a friendly, almost straight line. Temperature is less polite: a thermistor changes its resistance in a curve, so the board cannot simply map the reading onto degrees. A little mathematics turns the curve back into a temperature.

In this lesson, you will learn to:

* Read a 10 kohm NTC thermistor in a voltage divider
* Calculate the resistance of the thermistor from the ADC value
* Convert a resistance into a temperature with the Beta equation
* Explain why a sensor sometimes needs a calibration constant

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
    *   - :ref:`cpn_thermistor`
        - \-

**Software Requirements**

Same as in the first project of this chapter: **Arduino IDE 2.x**, the **Arduino ESP32 Boards** package, the board **Arduino Nano ESP32**, Serial Monitor at **115200 baud**.

**Wiring**

The fixed 10 kohm resistor takes the place of the light sensor in the divider, and the thermistor becomes the lower leg. The point between them goes to ``A0``.

.. list-table::
    :widths: 24 30 46
    :header-rows: 1

    *   - Nano ESP32
        - Component
        - Note
    *   - ``3V3``
        - 10 kohm resistor, first leg
        - the fixed leg on top
    *   - other leg of the 10 kohm resistor
        - ``A0`` **and** the thermistor
        - both in the same row of the breadboard
    *   - other leg of the thermistor
        - ``GND``
        - a thermistor has no polarity, either leg works

.. The wiring diagram of this project is not drawn yet. When the picture is ready,
.. save it as /img/wiring/wiring_thermistor.png and replace this comment with:
..
.. image:: /img/wiring/wiring_thermistor.png
    :width: 100%
    :align: center

2. Code
-------

#. Open ``12_thermistor.ino`` (**File > Open**, folder ``01_basic/12_thermistor``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud** and squeeze the thermistor between your fingers.

.. literalinclude:: ../_code/01_basic/12_thermistor/12_thermistor.ino
   :language: cpp
   :linenos:

**How It Works**

* An **NTC** thermistor (negative temperature coefficient) has less resistance when it is warm. The 103 type in this kit has 10 kohm at 25 °C, which is what the constant ``NOMINAL_RESISTANCE`` says.
* The thermistor is the **lower** leg of the divider here, so the voltage at ``A0`` rises when the thermistor gets warmer. The current circuit is the mirror image of the light sensor, and that is deliberate: higher temperature now gives a higher value, which is easier to read.
* ``resistance = SERIES_RESISTOR * adcValue / (4095 - adcValue)`` is the voltage divider solved for the unknown resistance. With the fixed 10 kohm on top and the thermistor at the bottom, the ratio of the two resistors is the same as the ratio of the two voltages.
* The line ``if (adcValue < 1)`` protects the calculation. At the two extreme positions one of the terms would become zero and the division would fail — a good habit for every calculation that follows a sensor.
* The **Beta equation** then converts resistance into temperature. ``B_COEFFICIENT`` describes how steeply the material changes its resistance; 3950 is a typical value for this type of thermistor. Because different manufacturers use slightly different values, the result is a good estimate, not a calibrated measurement.

3. Experiment
-------------

**Make it yours.** One value at a time, then upload again.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - pinch the thermistor between two fingers
        - the temperature climbs: body heat is enough to see it
    *   - blow on it
        - it falls quickly - moving air cools it faster than the room
    *   - ``NOMINAL_RESISTANCE`` ``10000`` → ``22000``
        - the reading shifts, because the maths assumes a 10 k part
    *   - check the room with a real thermometer
        - they should agree within a degree or two; if not, the series resistor value is wrong


.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Try this
        - What happens
    *   - Hold the thermistor between two fingers for a minute
        - The temperature climbs towards 30 °C, the value of your skin
    *   - Put it in a glass of cold water
        - The reading follows the water down
    *   - Change ``B_COEFFICIENT`` from ``3950`` to ``3435``
        - The temperature shifts by a few degrees — this is the calibration constant of the sensor
    *   - Swap the thermistor and the fixed resistor
        - The relation inverts: warmer now means a lower value
    *   - Print only the Fahrenheit value
        - The same measurement, converted with ``C * 9 / 5 + 32``

**Challenge.** Build a fever alarm: keep the highest temperature of the last minute in a variable and let the LED on ``D2`` light up when it passes 38 °C. Print how much the temperature has risen since the sketch started.

4. Troubleshooting
------------------

**The temperature is far too high or far too low**

* **Cause:** The thermistor and the fixed resistor are swapped, so the sketch calculates the resistance of the wrong component.
* **Solution:** In this project the fixed 10 kohm resistor is the **upper** leg. Check both ends of the divider against the wiring table.

**The value jumps by several degrees from one reading to the next**

* **Cause:** ADC noise. A jump of one count in the ADC becomes a visible jump in the calculated temperature, especially in the cold range where the curve is steep.
* **Solution:** Average eight readings before the calculation, exactly as the PWM Control project does for the potentiometer. The temperature then moves smoothly.

**The reading stays at about 25 °C whatever I do**

* **Cause:** The thermistor is not really in the circuit — the wire to ``A0`` sits in an empty row, so the pin only sees the fixed resistor.
* **Solution:** Check that the second leg of the fixed resistor, one leg of the thermistor and the wire to ``A0`` are in the same row.

**The temperature is a few degrees off compared with a real thermometer**

* **Cause:** The Beta coefficient and the nominal resistance of a low-cost thermistor are approximate, and the 3.3 V of the board is not perfectly accurate either.
* **Solution:** Adjust ``B_COEFFICIENT`` until the reading matches a reference thermometer at room temperature, or note the offset in your sketch. For a course project, being within one or two degrees is entirely fine.

5. Summary
----------

You have turned a curved sensor into a real physical value. This is what separates a reading from a measurement.

* An NTC thermistor has less resistance when it is warmer, and it changes in a curve rather than a line
* The voltage divider formula can be rearranged to calculate the resistance of the sensor
* The Beta equation converts that resistance into a temperature in degrees Celsius
* Always protect a division against the extreme values of a sensor, otherwise the calculation fails at exactly the moment something interesting happens

Light and temperature are measured. The next project uses a transistor again — this time not for a buzzer, but to switch a load that a pin could never drive on its own.
