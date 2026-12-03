.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _thermistor:

13 Thermistor
=============

The light sensor changed its value in a friendly, almost straight line. Temperature is less polite: a
thermistor changes its resistance in a curve, so the board cannot simply map the reading onto
degrees. A little mathematics turns the curve back into a temperature.

In this lesson, you will learn to:

* Read a 10 kohm NTC thermistor in a voltage divider
* Calculate the resistance of the thermistor from the ADC value
* Convert a resistance into a temperature with the Beta equation
* Explain why a sensor sometimes needs a calibration constant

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
    *   - :ref:`cpn_thermistor`
        - \-

One **10 kohm** resistor, the same value as the thermistor itself. That is no accident: two equal
resistors make the divider give half the supply at 25 °C, which is the most accurate part of the ADC.

**Software Requirements**

The one-time setup is described on :doc:`/get_start/first_run`: the Arduino IDE, the board
package, the board **Arduino Nano ESP32** and the Serial Monitor at **115200 baud**. This project
needs nothing beyond it, and no extra library.

**Wiring**

The fixed 10 kohm resistor goes on top, the thermistor below it, and the point between them to
``A0``. A thermistor has no polarity, so either leg can be used.

.. list-table::
    :widths: 30 26 44
    :header-rows: 1

    *   - From
        - To
        - Note
    *   - ``3V3``
        - 10 kohm resistor, first leg
        - the fixed leg on top
    *   - other leg of the 10 kohm resistor
        - ``A0`` **and** the thermistor
        - all three sit in the same row of holes
    *   - other leg of the thermistor
        - a ``GND`` socket
        - no polarity: either leg works

.. image:: /img/wiring/wiring_thermistor.png
    :width: 100%
    :align: center
    :alt: Breadboard with a thermistor and its resistor forming a divider on A0, plus 3V3 and GND

.. note::

    **Which part is which.** The thermistor of this kit is a small black bead on two legs, marked
    **103** — that is 10 followed by three zeros, so 10 kohm at 25 °C. It looks like a resistor and
    is not one: its resistance drops as it gets warmer.

    **Order matters here.** The thermistor must be the **lower** leg for the formula in the sketch to
    be right. Swapped, the circuit still works but the numbers are nonsense; that is the first entry
    in the troubleshooting section.

2. Code
-------

#. Open ``13_thermistor.ino`` (**File > Open**, folder ``01_basic/13_thermistor``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud** and squeeze the thermistor between your fingers.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

.. literalinclude:: ../_code/01_basic/13_thermistor/13_thermistor.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 1.5 s, ADC set to 12 bits,
                           print the two prompt lines
   loop      ->  read A0                     0 ... 4095
             ->  keep the value away from 0 and 4095 (the next step divides)
             ->  solve the divider for the thermistor's resistance
             ->  Beta equation: resistance -> kelvin -> degrees Celsius
             ->  print ADC, resistance, °C and °F
             ->  wait 500 ms, read again

**How It Works**

* An **NTC** thermistor (negative temperature coefficient) has less resistance when it is warm. The
  103 type in this kit has 10 kohm at 25 °C, which is what the constant ``NOMINAL_RESISTANCE`` says.
* The thermistor is the **lower** leg of the divider, so a warmer thermistor gives a **smaller**
  voltage at ``A0`` and a **smaller** number in the sketch: the divider turns a falling resistance
  into a falling voltage. The formula in the code assumes exactly this arrangement.
* ``resistance = SERIES_RESISTOR * adcValue / (4095 - adcValue)`` is the voltage divider solved for
  the unknown resistance. With the fixed 10 kohm on top and the thermistor at the bottom, the ratio
  of the two resistances is the same as the ratio of the two voltages.
* The two lines ``if (adcValue < 1)`` and ``if (adcValue > ADC_MAX - 1)`` protect the calculation. At
  the extremes one of the terms becomes zero: at the top the denominator would be zero, at the bottom
  the logarithm would be taken of zero. A good habit for every calculation that follows a sensor.
* The **Beta equation** then converts resistance into temperature. ``B_COEFFICIENT`` describes how
  steeply the material changes its resistance; 3950 is a common value, 3435 is the other one you
  will meet. Because manufacturers differ, the result is a good estimate, not a calibrated
  measurement.
* The maths looks long but it is three steps: the ratio ``R / R25``, its logarithm divided by B, and
  then the reciprocal of a sum that is already in kelvin. ``- 273.15`` only converts the result to
  degrees Celsius at the very end.
* ``fahrenheit = temperature * 9 / 5 + 32`` is printed next to the Celsius value so you can see how
  one measurement can be shown in two scales.

**Expected result**

.. code-block:: text

   Thermistor
   Squeeze the thermistor between your fingers to see the value rise.
   ADC: 2048   Resistance: 10000 ohm   Temperature: 25.0 C / 77.0 F
   ADC: 1980   Resistance: 9363 ohm   Temperature: 26.3 C / 79.3 F
   ADC: 1855   Resistance: 8285 ohm   Temperature: 28.2 C / 82.8 F

The two prompt lines come from ``setup()``. After that two readings per second, and both the ADC value
and the temperature move: warming the thermistor lowers the ADC value and raises the temperature. The
numbers are illustrative — at 25 °C a perfect 10 kohm thermistor would read about 2048, and your room
is probably a little warmer or colder than that.

3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and watch the numbers.

.. list-table::
    :widths: 44 56
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - pinch the thermistor between two fingers
        - the temperature climbs towards about 30 °C: body heat is enough to see it
    *   - blow on it
        - it falls quickly — moving air cools it faster than the still room
    *   - ``B_COEFFICIENT`` ``3950`` → ``3435``
        - the temperature shifts by a couple of degrees: this is the calibration constant of the part
    *   - ``NOMINAL_RESISTANCE`` ``10000`` → ``22000``
        - the reading shifts, because the maths now assumes a 22 kohm part
    *   - swap the thermistor and the fixed resistor
        - warmer now gives a higher ADC value, but the formula expects the opposite — the
          temperature becomes nonsense
    *   - put it in a glass of cold water
        - the ADC value rises and the temperature falls, down towards the water's temperature

**Try it yourself.** No upload needed. Compare the printed temperature with a real thermometer in the
same room, and write down the difference. Then hold the thermistor between your fingers for a minute
and watch how slowly it comes back to room temperature afterwards: a small bead has very little mass,
but heat still takes seconds.

**Challenge.** Build a fever alarm: keep the highest temperature of the last minute in a variable and
let the LED on ``D2`` light up when it passes 38 °C. Print how much the temperature has risen since
the sketch started.

4. Troubleshooting
------------------

**The temperature is far too high or far too low**

* **Cause:** The thermistor and the fixed resistor are swapped, so the sketch calculates the resistance of the wrong component.
* **Solution:** In this project the fixed 10 kohm resistor is the **upper** leg and the thermistor is at ``GND``. Check both ends of the divider against the wiring table.

**The value jumps by several degrees from one reading to the next**

* **Cause:** ADC noise. A jump of one count becomes a visible jump in the calculated temperature, especially in the cold range where the curve is steep.
* **Solution:** Average eight readings before the calculation, exactly as the potentiometer dimmer project does for its knob. The temperature then moves smoothly.

**The reading stays at about 25 °C whatever I do**

* **Cause:** The thermistor is not really in the circuit — the wire to ``A0`` sits in an empty row, so the pin only sees the fixed resistor and the division returns the same value every time.
* **Solution:** Check that the second leg of the fixed resistor, one leg of the thermistor and the wire to ``A0`` are in the same row.

**The temperature is a few degrees off compared with a real thermometer**

* **Cause:** The Beta coefficient and the nominal resistance are values for the *type* of thermistor, not for your individual part, and each part sits a little either side of them. The 3.3 V reference of the board has its own small tolerance as well.
* **Solution:** Adjust ``B_COEFFICIENT`` until the reading matches a reference thermometer at room temperature, or note the offset in your sketch. For a course project, being within one or two degrees is entirely fine.

**The temperature reads below −20 °C or above 100 °C**

* **Cause:** The wire from ``A0`` is loose, so the pin floats; or the thermistor's leg does not reach ``GND``, so the divider is open.
* **Solution:** Press all three parts into the same row and check that the lower leg really reaches ``GND``.

5. Summary
----------

You have turned a curved sensor into a real physical value. This is what separates a reading from a
measurement.

* An NTC thermistor has less resistance when it is warmer, and it changes in a curve rather than a line
* The voltage divider formula can be rearranged to calculate the resistance of the sensor
* The Beta equation converts that resistance into a temperature in degrees Celsius
* Always protect a division against the extreme values of a sensor, otherwise the calculation fails at exactly the moment something interesting happens
* A curve needs a constant: ``B_COEFFICIENT`` is the one number that makes the result match your part

The next project goes back to the PWM signal that dims an LED: what exactly it means to write a number
between 0 and 255, and why the LED does not flicker.
