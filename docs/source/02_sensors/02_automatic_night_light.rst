.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _automatic_night_light:

02 Automatic Night Light
========================

*You will make an LED come on by itself as the room gets dark, and stop it from switching on and
off again and again while the light sits right at the threshold - which is exactly what happens
at dusk.*

In this lesson, you will build:

* read the light sensor of chapter 1 and turn the number into an on/off decision
* keep that decision stable with two thresholds instead of one
* average a few ADC samples so a jittery reading cannot flip the lamp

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
    *   - Phototransistor
        - \-

The same **phototransistor** as in the light sensor project, with one **5.1 kohm** resistor. One LED
and its 220 ohm resistor complete the circuit.

**Software Requirements**

No library is needed: the sketch uses ``analogRead()`` and ``digitalWrite()`` only.

**Wiring**

The phototransistor is an **emitter follower**: short leg (collector) to ``3V3``, long leg (emitter) to
``A0`` and on through the 5.1 kohm resistor to ``GND``. The LED goes to ``D2`` with its own 220 ohm
resistor.

.. list-table::
    :widths: 30 26 44
    :header-rows: 1

    *   - From
        - To
        - Note
    *   - ``3V3``
        - phototransistor, **short** leg
        - the collector
    *   - phototransistor, **long** leg
        - ``A0`` **and** the 5.1 kohm resistor
        - the emitter; all three sit in the same row of holes
    *   - other leg of the 5.1 kohm resistor
        - a ``GND`` socket
        - it turns the light-driven current into a voltage
    *   - ``D2``
        - 220 ohm resistor, then LED anode
        - the LED chain of the earlier projects
    *   - LED cathode
        - a ``GND`` socket
        - the short leg

.. note::

    **The part has a polarity.** Reversed, the phototransistor blocks and the reading sits at 0 in
    every light — it is not damaged, it simply reports darkness forever. Short leg to ``3V3``.

2. Code
-------

#. Open ``02_automatic_night_light.ino`` (**File > Open**, folder ``02_sensors/02_automatic_night_light``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud**, then cover the sensor with your hand.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, D2 as output,
                           print the two threshold lines
   loop      ->  average four readings of A0        0 ... 4095, brighter is larger
             ->  below DARK_LEVEL and the LED is off?      switch it on
             ->  above DARK_LEVEL + HYSTERESIS and on?     switch it off
             ->  print the reading and the LED state, wait 200 ms

**The input side is unchanged.** The phototransistor converts light into a voltage and the ADC turns
that voltage into a number, exactly as in the light sensor project. The direction is worth remembering
when you tune the thresholds: **brighter is a larger number**, so darkness is the small end of the
scale.

**One threshold switches, two thresholds behave.** With a single value, a lamp near a shadow flickers:
the reading crosses the threshold, the LED comes on, the light of the LED itself or a passing cloud
pushes it back. Two thresholds, a little further apart, give the decision a **dead band** — the LED
keeps its state until the reading has travelled a real distance:

.. code-block:: cpp

   if (!ledOn && light < DARK_LEVEL) {
     ledOn = true;
   } else if (ledOn && light > DARK_LEVEL + HYSTERESIS) {
     ledOn = false;
   }

The gap between the two is called **hysteresis**. It costs nothing, it needs no extra part, and it is
the difference between a demo and a device. The same idea appears in the smart fan project later in
this chapter, and in the joystick's dead zone.

**The reading is averaged, as before.** A threshold sits exactly where the ADC jitter is worst, so the
dimmer project's averaging comes back — four readings instead of eight, because the decision only needs
the number to be steady, not to be fast. It is worth pulling into a function of its own, so that
``loop()`` reads like the decision it is:

.. code-block:: cpp

   int readLight() {
     uint32_t sum = 0;
     for (uint8_t i = 0; i < SAMPLES; i++) {
       sum += analogRead(LIGHT_PIN);
       delay(2);
     }
     return sum / SAMPLES;
   }

**Nothing else is new.** ``ledOn`` lives outside ``loop()`` for the same reason ``ledState`` did in the
toggle switch and ``alarmOn`` did in the alarm: a device has to remember what it is doing. The
thresholds only decide when that state changes.

.. literalinclude:: ../_code/02_sensors/02_automatic_night_light/02_automatic_night_light.ino
   :language: cpp
   :linenos:

**Expected result**

.. code-block:: text

   Automatic Night Light - cover the sensor to switch the LED on
   threshold: LED on below 1500, off above 1700
   light = 3120  LED off
   light = 3095  LED off
   light = 640  LED on
   light = 655  LED on
   light = 2880  LED off

The two prompt lines come from ``setup()`` and print the thresholds the sketch is using. After that one
line every 200 ms: the averaged reading, then the LED state. In a lit room the number is high and the
LED is off; cover the sensor and it falls below 1500 and the LED comes on. The values are
illustrative — the numbers that mean "dark" depend on your room, so measure them (see the experiment)
and set ``DARK_LEVEL`` between the two.

3. Experiment
-------------

**Vary one thing at a time.** Change one value, upload again, and watch the monitor and the LED.

.. list-table::
    :widths: 44 56
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - cup your hand over the sensor
        - the number falls below 1500 and the LED comes on: the whole idea in one move
    *   - shine a phone torch at it
        - the number climbs well above 1700 and the LED goes off again
    *   - ``DARK_LEVEL`` ``1500`` → ``800``
        - the room has to be much darker before the lamp lights
    *   - ``HYSTERESIS`` ``200`` → ``0``
        - the LED chatters at the threshold — the dead band was doing real work
    *   - ``HYSTERESIS`` ``200`` → ``1500``
        - the LED comes on and then refuses to go off until the room is very bright
    *   - ``SAMPLES`` ``4`` → ``1``
        - the printed number jumps by tens of counts and the LED flickers near the threshold
    *   - turn the phototransistor around
        - the reading stays near 0 in every light: this part has a polarity

**Try it yourself.** No upload needed. Read the number in three places — a bright windowsill, normal
room light, and under a box — and write the three down. Then set ``DARK_LEVEL`` a little above the
dark value and ``HYSTERESIS`` to about a tenth of the difference between dark and bright. That is a
calibrated night light, and it is what a real product does in a dark corner of a factory.

**Challenge.** Make the lamp fade instead of switching: replace the ``digitalWrite()`` with
``analogWrite()`` and ramp the value from 0 to 255 over about a second, starting from the moment the
threshold is crossed. You already know both halves — PWM from chapter 1, and a state that remembers
where the ramp is.

4. Troubleshooting
------------------

**The lamp never switches, although the numbers change**

* **Cause:** The thresholds are on the wrong side of the readings, or ``light`` never reaches them because the emitter leg is not connected.
* **Solution:** Print the raw values in light and in shadow first. In this circuit brighter is a **larger** number, so ``DARK_LEVEL`` belongs near the small end.

**The lamp switches on and off at almost the same brightness**

* **Cause:** ``HYSTERESIS`` is 0, or the two thresholds ended up equal.
* **Solution:** Keep them a few hundred counts apart. ``DARK_LEVEL + HYSTERESIS`` is the value at which the lamp goes off again.

**The reading sits near 0 in every light**

* **Cause:** The phototransistor is in the wrong way round, so it blocks instead of conducting.
* **Solution:** Short leg to ``3V3``, long leg to ``A0``. Nothing is damaged; turn it around and the numbers come back.

**The readings jump by hundreds between samples**

* **Cause:** The ADC is noisy: a long wire, or a breadboard row that only holds by friction.
* **Solution:** Keep the averaging loop, keep the wires short, and stay away from the motor and pump lessons while you measure light.

5. Summary
----------

* The phototransistor turns light into a current, the resistor turns that current into a voltage, and the ADC turns the voltage into a number
* Brighter is a larger number in this circuit, which decides which side the thresholds belong on
* One threshold makes a switch; two thresholds with a dead band make a device that behaves
* Hysteresis costs nothing and removes the flicker a single threshold always has
* Averaging a few ADC samples is cheaper than adding parts

Next you apply the same threshold thinking to a sensor that reports *motion* rather than light — and to
the problem of a trigger that repeats too often.
