.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _potentiometer_dimmer:

11 Potentiometer Dimmer
=======================

A button tells the board *yes* or *no*. A potentiometer tells it *how much* — it is the first
component in this course that produces a value instead of a state, and reading it opens the door to
every sensor you will use later.

In this lesson, you will learn to:

* Wire a potentiometer as a voltage divider
* Read a voltage with ``analogRead()``
* Understand the 12-bit resolution of the Nano ESP32 (0 to 4095)
* Convert one value range into another with ``map()``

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
    *   - :ref:`cpn_potentiometer`
        - \-

The LED chain of the earlier projects stays where it is; the potentiometer is the new part.

**Software Requirements**

The one-time setup is described on :doc:`/get_start/first_run`: the Arduino IDE, the board
package, the board **Arduino Nano ESP32** and the Serial Monitor at **115200 baud**. This project
needs nothing beyond it, and no extra library.

**Wiring**

The two outer legs of the potentiometer go to ``3V3`` and ``GND`` — they set the fixed voltage
across it. The middle leg, the **wiper**, is the one that moves with the knob, and it goes to
``A0``.

.. list-table::
    :widths: 22 26 52
    :header-rows: 1

    *   - From
        - To
        - Note
    *   - ``3V3``
        - potentiometer, one outer leg
        - either end works
    *   - ``GND``
        - potentiometer, other outer leg
        - the two outer legs carry the full 3.3 V
    *   - ``A0``
        - potentiometer, middle leg
        - the wiper — this is the voltage you read
    *   - ``D2``
        - 220 ohm resistor, then LED anode
        - the LED chain of the earlier projects, unchanged
    *   - LED cathode
        - a ``GND`` socket
        - the short leg

.. image:: /img/wiring/wiring_potentiometer_led.png
    :width: 100%
    :align: center
    :alt: Breadboard with a potentiometer on A0 and an LED with its resistor on D2, plus 3V3 and GND

.. note::

    **Which leg is which.** A potentiometer has three legs in a row. The two ends are the fixed
    resistor; the middle one is the wiper. Looking at the knob from the front, the ends are the left
    and right leg and the wiper is the one in between — but the two ends can be swapped, and then the
    knob simply works the other way round.

2. Code
-------

#. Open ``11_potentiometer_dimmer.ino`` (**File > Open**, folder ``01_basic/11_potentiometer_dimmer``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud** and turn the knob slowly from one end to the other.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

.. literalinclude:: ../_code/01_basic/11_potentiometer_dimmer/11_potentiometer_dimmer.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 1.5 s, D2 as output,
                           ADC set to 12 bits, print the prompt
   loop      ->  read A0                    0 ... 4095
             ->  map it to 0 ... 255
             ->  analogWrite(D2, duty)      the LED follows the knob
             ->  print both numbers
             ->  wait 100 ms, read again

**How It Works**

* A potentiometer is a resistor with a moving contact. Between the two outer legs there is always the
  full resistance, and the wiper picks a point along it. The result is a **voltage divider**: the
  wiper sits somewhere between 0 V and 3.3 V, depending on the position of the knob.
* The Nano ESP32 does not measure a voltage directly. An **ADC** (analogue to digital converter)
  compares the voltage on the pin with the 3.3 V reference and returns a number.
  ``analogReadResolution(12)`` selects 12 bits, so the result runs from ``0`` (0 V) to ``4095``
  (3.3 V) and every step is about 0.8 mV. Twelve bits is already the default of this core; the line
  is in the sketch so you can see where the number comes from.
* ``map(adcValue, 0, 4095, 0, 255)`` rescales the reading. ``analogWrite()`` expects 0 to 255, while
  the ADC returns 0 to 4095 — the same knob position has to be expressed in two different scales.
* ``analogWrite()`` writes a duty cycle, not a voltage: the pin still switches between 0 V and 3.3 V,
  just faster than your eye can follow. That is why the LED looks dimmer instead of measuring 1.6 V.
* The sketch uses **A0**. The analogue pins ``A0`` to ``A3`` belong to the ADC1 unit of the ESP32-S3
  and always work, while ``A4`` to ``A7`` belong to ADC2, which cannot be used while Wi-Fi is active.
  This is why the kit keeps analogue inputs on ``A0`` to ``A3``.
* ``delay(100)`` at the end of ``loop()`` is a compromise: fast enough for the eye to see the LED
  follow the knob, slow enough for the Serial Monitor to remain readable — about ten lines per
  second.
* The sketch reads the knob **eight times** and averages the results. One ADC sample jitters by a
  few counts on its last digits, and that jitter would reach the LED as a faint flicker; averaging
  cancels it while the real value stays. Eight samples with 2 ms between them cost about 16 ms,
  which is invisible here.

**Expected result**

.. code-block:: text

   Potentiometer Dimmer - turn the knob to change the brightness
   ADC: 0      PWM: 0
   ADC: 512    PWM: 31
   ADC: 2048   PWM: 127
   ADC: 4095   PWM: 255

The prompt appears once, about 1.5 seconds after the board starts. After that two numbers about ten
times per second, both following the knob, and the LED brightens and dims with them. The exact
numbers are illustrative: at the two ends you will see something very close to 0 and 4095, in the
middle about half of that.

3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and watch the LED.

.. list-table::
    :widths: 44 56
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``PWM_MAX`` ``255`` → ``80``
        - the whole turn now ends at about a third of the brightness: the LED never gets bright,
          because the largest value the sketch can write has become 80
    *   - turn the knob to the middle and read the monitor
        - about 2048 and about 127 — half of the range, twice
    *   - unplug the potentiometer's ``GND`` leg
        - the readings jump around at random: the wiper is no longer part of a divider
    *   - swap the two outer legs
        - the knob works the other way round: turning clockwise now dims the LED
    *   - change ``LED_PIN`` from ``D2`` to ``D3`` and move the wire
        - exactly the same behaviour on another pin
    *   - replace ``map(adcValue, 0, 4095, 0, 255)`` with ``adcValue / 16``
        - almost the same numbers, because 4096 / 16 is 256: this is what ``map()`` does, written out
          by hand

**Try it yourself.** No upload needed. Set ``SAMPLES`` to ``1`` and watch the last digits of the
ADC value: they flicker by a few counts all the time, because an ADC is never perfectly still —
and with one sample the LED inherits that flicker. Set it back to ``8`` and it settles.

**Challenge.** Use the potentiometer as a time control: let the LED blink, and let the knob set the
interval between 50 ms and 1000 ms. ``map()`` turns the reading into a delay, and the Serial Monitor
prints the interval in milliseconds.

4. Troubleshooting
------------------

**The LED flickers instead of following the knob smoothly**

* **Cause:** The ADC reading is never perfectly still; the last digits jump by a few counts, and the duty cycle repeats that jitter.
* **Solution:** Average a few readings before you use them — the ``SAMPLES`` loop in this sketch does exactly that. Eight readings are enough for a knob and still fast enough to follow your hand.

**The LED is always on, or always off**

* **Cause:** The wiper is connected to ``3V3`` or ``GND`` instead of ``A0``, or the two outer legs are not connected to the rails at all.
* **Solution:** Compare your wiring with the table: the outer legs carry the fixed voltage, only the middle leg goes to the pin.

**The readings jump to 4095 when I touch the wires**

* **Cause:** Your body carries a small charge and the wiper input is very sensitive. A wire that is only loosely pushed in picks that up.
* **Solution:** Press the legs firmly into the breadboard and keep your fingers away from the wiper connection while you turn the knob.

**The value changes in the wrong direction**

* **Cause:** The two outer legs are swapped, so turning clockwise reduces the voltage instead of raising it.
* **Solution:** Swap the two outer legs, or invert the value in the sketch with ``4095 - adcValue``.

**The monitor shows a number that never changes**

* **Cause:** The wiper is not connected to ``A0`` at all, so the pin reads an unchanging floating level; or the sketch reads a different pin than the one you wired.
* **Solution:** Check that the middle leg reaches ``A0`` and that ``POT_PIN`` in the sketch names the same pin.

5. Summary
----------

You can now read the world instead of only switching it. This is the difference between a lamp and a
device that reacts to its environment.

* A potentiometer is a voltage divider: the wiper delivers a voltage between 0 V and 3.3 V
* ``analogRead()`` turns that voltage into a number; with 12 bits it is 0 to 4095, about 0.8 mV per step
* ``map()`` moves a value from one range to another — from the ADC scale to the PWM scale here
* ``analogWrite()`` still writes a duty cycle, so a dimmer LED is a fast switch, not a lower voltage
* Use ``A0`` to ``A3`` for analogue inputs; ``A4`` to ``A7`` fail as soon as Wi-Fi is switched on

The next project replaces your hand on the knob with light: the same reading technique, but the
voltage now comes from a phototransistor.
