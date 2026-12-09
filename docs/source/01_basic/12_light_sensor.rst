.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _light_sensor:

12 Light Sensor
===============

Instead of turning a knob, you can let the light in the room set the value. This project uses a
**phototransistor**: a transistor that makes its own base current out of light. With one resistor it
turns brightness into a voltage the board can read.

In this lesson, you will learn to:

* Wire a phototransistor — it has polarity, unlike a resistor
* Turn light into a voltage, and that voltage into a number
* Explain why the reading rises with light in this circuit
* Watch a value change continuously in the Serial Monitor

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
    *   - :ref:`cpn_phototransistor`
        - \-

One **5.1 kohm** resistor. The 10 kohm resistors of the other projects are not used here — the
value is chosen for this sensor.

**Software Requirements**

The one-time setup is described on :doc:`/get_start/first_run`: the Arduino IDE, the board
package, the board **Arduino Nano ESP32** and the Serial Monitor at **115200 baud**. This project
needs nothing beyond it, and no extra library.

**Wiring**

The phototransistor has **two legs and a polarity**: the **short** leg is the collector and goes to
``3V3``, the **long** leg is the emitter and goes down to ``A0``. From that same point a 5.1 kohm
resistor continues to ``GND``.

.. list-table::
    :widths: 30 26 44
    :header-rows: 1

    *   - From
        - To
        - Note
    *   - ``3V3``
        - phototransistor, **short** leg
        - the collector — the leg near the flat side of the case
    *   - phototransistor, **long** leg
        - ``A0`` **and** the 5.1 kohm resistor
        - the emitter; all three sit in the same row of holes
    *   - other leg of the 5.1 kohm resistor
        - a ``GND`` socket
        - this resistor turns the emitter current into a voltage

.. image:: /img/wiring/wiring_phototransistor.png
    :width: 100%
    :align: center
    :alt: Breadboard with a phototransistor feeding A0 and a 5.1 kohm resistor to GND, plus 3V3

.. note::

    **The legs are not interchangeable.** An LED or a resistor can be turned around without harm;
    a phototransistor cannot. Reversed, it simply blocks and the reading stays at zero no matter how
    bright the room is. **The mistake does not damage it**: 3.3 V is far below the reverse breakdown
    voltage of its junction, so nothing happens inside except that no current flows. Turn it around
    and the readings come back. If the value does not move, check the polarity before you look for
    anything else.

    **How to see the polarity.** Hold the transistor with the legs towards you: the flat spot on the
    plastic rim is on the collector side, and the shorter leg is the collector. The longer leg is the
    emitter.

2. Code
-------

#. Open ``12_light_sensor.ino`` (**File > Open**, folder ``01_basic/12_light_sensor``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud**, then cover the sensor with your hand.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

.. literalinclude:: ../_code/01_basic/12_light_sensor/12_light_sensor.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 1.5 s, ADC set to 12 bits,
                           print the prompt
   loop      ->  read A0                     0 ... 4095
             ->  turn it into volts and into 0 ... 100 %
             ->  print all three
             ->  wait 300 ms, read again

**How It Works**

* A phototransistor is an ordinary NPN transistor with one difference: light creates its base
  current. No base wire is needed, and the transistor's own gain multiplies that tiny photocurrent,
  which is why a package this small still reacts to light you would not call bright.
* It is wired as an **emitter follower**: the collector sits at 3.3 V, and the emitter feeds the
  5.1 kohm resistor to ``GND``. More light means more current, more current means a larger voltage
  across that resistor — and that voltage is what ``A0`` measures. The reading therefore **rises with
  light**, which is the same direction as the potentiometer: turn something up, the number goes up.
* The 5.1 kohm resistor is the converter from current to voltage, exactly as a fixed resistor is in
  the thermistor project. Its value decides the sensitivity: a larger resistor gives a bigger
  voltage per microamp, and saturates in brighter light.
* ``voltage = adcValue * REFERENCE_VOLTAGE / ADC_MAX`` converts the reading back into volts. The
  result is only as accurate as the 3.3 V reference of the board, which is why the sketch prints the
  raw value as well — the raw number is what you compare in your own projects.
* The percentage is calculated with ``map()``. It is not a calibrated lux value; it is a convenient
  scale for this specific circuit, which is exactly what a threshold switch needs later.
* In bright light the transistor is fully on and the reading stops **below** 4095: its
  collector-emitter voltage never quite reaches zero. How high it climbs depends on the part, so do
  not expect the percentage to reach 100.

.. note::

   **Why A0 and not another pin?** ``A0`` is GPIO 1, which belongs to the chip's first
   analog unit - the one that keeps working even with Wi-Fi on. The table of all eight analog
   pins, and the second unit they lose when the radio is active, is in
   :ref:`the board section <board_overview>` of the components.

**Expected result**

.. code-block:: text

   Light Sensor
   Cover the sensor and watch the readings change.
   ADC: 1520   Voltage: 1.22 V   Light: 37 %
   ADC: 1604   Voltage: 1.29 V   Light: 39 %
   ADC: 3880   Voltage: 3.12 V   Light: 94 %
   ADC: 1210   Voltage: 0.97 V   Light: 29 %

The two prompt lines come from ``setup()``. After that three or four readings per second, and the
numbers follow the light: they climb when you point the sensor at a lamp and fall when you cover it.
The values are illustrative — a dim room, a bright room and a hand over the sensor look different in
every room.

3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and watch the numbers.

.. list-table::
    :widths: 44 56
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - cover the sensor with your hand
        - the reading falls sharply, down towards 0
    *   - shine a phone torch at it
        - it climbs towards the top of the range and stops there — the transistor is fully on
    *   - ``delay(300)`` → ``50``
        - six times the readings per second, and the value jumps around more
    *   - the 5.1 kohm resistor → ``10 kohm``
        - the same light gives a larger number: more resistance, more volts per microamp
    *   - the 5.1 kohm resistor → ``1 kohm``
        - smaller numbers, and bright light saturates sooner
    *   - turn the phototransistor around
        - the reading stays at 0 in every light: this part has a polarity

**Try it yourself.** No upload needed. Read the ``Voltage:`` column in a dark corner, under a desk
lamp and through a window, and write the three numbers down. They are your three reference points,
and they are what a night light would have to tell apart.

**Challenge.** Let the board decide when it is dark: if the reading falls below a value you measured
with your hand over the sensor, switch the LED on ``D2`` on — the LED chain from the earlier projects
is still on the breadboard, or can be put there. Add a little hysteresis (switch on below 1200, off
again above 1400) so a flickering value cannot chatter.

4. Troubleshooting
------------------

**The value never changes, and sits at 0**

* **Cause:** The phototransistor is in the wrong way round. Reversed it blocks, so no current reaches the resistor.
* **Solution:** Put the **short** leg to ``3V3`` and the **long** leg to ``A0``. Check it against the wiring table before anything else.

**The value sits near the top of the range and barely moves**

* **Cause:** The emitter is connected straight to ``3V3`` — the resistor is bypassed, or the 5.1 kohm resistor sits in the wrong row.
* **Solution:** Follow the path: emitter to ``A0`` **and** to one leg of the 5.1 kohm resistor, its other leg to ``GND``. All three parts have to share that one row.

**The reading is noisy even though the light does not change**

* **Cause:** The ADC of the ESP32 always has a few counts of noise, and bright artificial light also flickers at 100 Hz.
* **Solution:** Average several readings, or accept the noise. For a threshold decision, add a little **hysteresis**: switch on below 1200 and off again only above 1400, so a flickering value cannot chatter.

**Covering the sensor changes the value only a little**

* **Cause:** Light still reaches the sensor from the side, or the room is very dim to begin with.
* **Solution:** Cover it completely with your hand or a small box and compare the value with the one in a bright room; the difference should be large.

**Only about 90 % can be reached in bright light**

* **Cause:** This is not a fault. The transistor is fully on, but its collector-emitter voltage never reaches zero, so the emitter stops a little below ``3V3``.
* **Solution:** Nothing to fix. If you need the full scale, map the useful range instead: ``map(adcValue, 0, 3800, 0, 100)`` is a better percentage for this sensor.

5. Summary
----------

You built your second sensor, and this one is an active part: a transistor that makes its own base
current out of light.

* A phototransistor is an NPN transistor whose base current comes from light, and its gain makes it very sensitive
* It has a polarity: short leg (collector) to ``3V3``, long leg (emitter) to ``A0``
* A fixed resistor from the emitter to ``GND`` turns the current into a voltage the ADC can read
* The raw ADC value is the number to work with; volts and percentages are for humans
* In bright light the reading saturates a little below the maximum, because the transistor cannot pull its emitter all the way to ``3V3``

The next sensor measures something you cannot see at all: temperature. It needs a little mathematics,
because a thermistor does not change its resistance in a straight line.
