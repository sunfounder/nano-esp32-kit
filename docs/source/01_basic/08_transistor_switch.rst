.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _transistor_switch:

08 Transistor Switch
====================

Every project so far drew its current from a pin, and 20 mA was the ceiling. A motor, a relay or a
loud buzzer needs more than that. In this project a transistor takes over: the pin supplies a small
control current, and the transistor switches the much larger current of the load. This is how a
microcontroller controls something big.

In this lesson, you will learn to:

* Use an NPN transistor as an electronic switch
* Identify the emitter, the base and the collector of an S8050
* Calculate the base current through the 1 kohm resistor
* Separate the control side (the pin) from the load side (the supply)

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
    *   - :ref:`cpn_transistor`
        - \-

Two resistors: **220 ohm** for the LED, **1 kohm** for the base of the transistor. The transistor is
an **S8050**, an NPN type.

**Software Requirements**

The one-time setup is described on :doc:`/get_start/first_run`: the Arduino IDE, the board
package, the board **Arduino Nano ESP32** and the Serial Monitor at **115200 baud**. This project
needs nothing beyond it, and no extra library.

**Wiring**

The LED hangs between ``3V3`` and the collector, so it is **not** powered by the pin. The pin ``D6``
reaches the base through the 1 kohm resistor, and the button on ``D5`` decides whether it does.
With the **flat side of the S8050 facing you and its legs pointing down**, the left leg is the
emitter, the middle leg is the base and the right leg is the collector.

.. list-table::
    :widths: 30 30 40
    :header-rows: 1

    *   - Connection
        - Component
        - Note
    *   - ``3V3``
        - 220 ohm resistor -> LED anode
        - the load side of the circuit
    *   - LED cathode
        - S8050 **collector**
        - right leg with the flat side facing you
    *   - S8050 **emitter**
        - ``GND``
        - left leg, marked with the arrow
    *   - ``D6``
        - 1 kohm resistor -> S8050 **base**
        - middle leg
    *   - ``D5``
        - push button, first leg
        - one leg from each side of the button; no pull-up resistor
    *   - push button, second leg
        - ``GND``
        - the button closes the circuit to GND

.. image:: /img/wiring/wiring_transistor_switch.png
    :width: 100%
    :align: center
    :alt: Breadboard with a transistor, a push button, their resistors and an LED, wired to D5, D6, 3V3 and GND

The breadboard picture shows where the parts go; the schematic shows **why** the current takes that
path:

.. figure:: img/schematic_transistor_led.png
    :width: 76%
    :align: center
    :alt: Schematic of a low-side switch: 3V3 through a 220 ohm resistor and an LED to the collector of the S8050, emitter to GND, and D6 through a 1 kohm resistor to the base

    The LED is on the **load side**: its current comes from ``3V3`` through the LED into the
    collector. The pin is only on the **control side**: it opens and closes the transistor, and
    nothing else.

.. note::

    **Two transistors, one letter apart.** The kit contains five **S8050** and five **S8550**. They
    look identical — same black TO-92 body, same three legs — and only the printing on the flat face
    tells them apart:

    * **S8050 is an NPN**, and it is what every project of this course uses.
    * **S8550 is a PNP**, its mirror image. It is in the kit for experiments of your own; the course
      never uses it.

    The letter is also the direction of the arrow on the emitter: in an NPN it points **out** of the
    transistor, in a PNP it points **in**. In use, an NPN switches on when its base is pulled **up** —
    the pin supplies a small current — while a PNP switches on when its base is pulled **down**.

    **Why the course stays with the NPN.** A pin can only reach 3.3 V or 0 V. An NPN sits at the
    bottom of the circuit and is turned on by a positive base current, so the pin drives it directly.
    A PNP sits at the top, on the supply side, and is turned *off* by holding its base at the supply
    voltage — with a 5 V load and a 3.3 V pin that needs extra parts to work reliably. The NPN
    low-side switch is the simple, safe choice, and it is what this circuit is wired for.

    **If you push an S8550 into this circuit by mistake, nothing breaks.** The LED simply never lights,
    because a PNP in this wiring never switches on. Read the marking before you push the part in.

.. note::

    **The button has no resistor.** As in the toggle switch project, ``pinMode(D5, INPUT_PULLUP)``
    switches on the pull-up inside the chip, so the button only has to connect the pin to ``GND``.

2. Code
-------

#. Open ``08_transistor_switch.ino`` (**File > Open**, folder ``01_basic/08_transistor_switch``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud** and hold the button.

.. note::

    If the Nano sits on the expansion board, switch the expansion board **off** before the upload
    and **on** again afterwards, then press **RESET**. With it on, the modules draw from the same
    5 V rail as the USB link and the upload stops with ``LIBUSB_ERROR_PIPE``.

.. literalinclude:: ../_code/01_basic/08_transistor_switch/08_transistor_switch.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 1.5 s, D6 as output and low,
                           D5 as input with the internal pull-up, print the prompt
   loop      ->  read D5        LOW = button pressed
             ->  write HIGH on D6 while pressed, LOW otherwise
             ->  if that changed: print one line
             ->  wait 10 ms, read again

**How It Works**

* Look at where the current of the LED flows: from ``3V3``, through the resistor and the LED, into
  the collector, out of the emitter and to ``GND``. **None of it passes through the ESP32.** The pin
  only supplies the base.
* The transistor is a valve for that current. With no base current it blocks — collector to emitter
  behaves like an open switch. With base current it conducts — the switch closes, and the LED lights.
* The base current is set by the 1 kohm resistor: ``(3.3 V - 0.7 V) / 1 kohm = 2.6 mA``. The 0.7 V
  is the base-emitter voltage of a conducting silicon transistor.
* The transistor multiplies that current by its gain. With a gain of about 100, 2.6 mA at the base
  lets up to about 260 mA flow through the collector — more than ten times what the pin could
  deliver on its own.
* ``digitalWrite(BASE_PIN, pressed ? HIGH : LOW)`` therefore does not light the LED; it decides
  whether the transistor is a closed or an open switch. The LED is only a stand-in for a bigger load.
* The button is read as a level, as in the push button project, and the Serial Monitor reports only
  the moments in which the transistor changes state.

**Expected result**

.. code-block:: text

   Transistor Switch - hold the button to switch the load on
   Transistor ON  -> load powered
   Transistor OFF -> load unpowered
   Transistor ON  -> load powered

The prompt appears once, about 1.5 seconds after the board starts. Then one line per press and
release, and the LED on the breadboard is lit exactly while the button is held.

3. Experiment
-------------

**Vary one thing at a time.** Change one thing, upload again, and watch the LED.

.. list-table::
    :widths: 44 56
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - press and hold the button
        - the LED is on while you hold it and off when you let go: the transistor is a switch
    *   - **unplug the 3V3 wire** while the button is held
        - the LED goes out immediately and the monitor keeps printing: the load side is a separate
          circuit, and the control side works without it
    *   - replace the 1 kohm base resistor with 10 kohm
        - the LED still lights: 0.26 mA of base current is still amplified enough
    *   - replace it with 100 ohm
        - it also lights, but the pin now delivers more current than necessary — a waste, not a fault
    *   - disconnect the base resistor and touch the loose end with your finger
        - the LED sometimes lights: the base is extremely sensitive and picks up the tiny currents in
          your body
    *   - put the LED between the emitter and ``GND`` instead of at the collector
        - it still lights, but dimmer: the transistor now works as an emitter follower, which is a
          different circuit

**Try it yourself.** No upload needed. Hold the button and pull the ``3V3`` wire out of the
breadboard. The LED dies instantly while the Serial Monitor goes on printing — you have just shown
that the load side and the control side of this circuit are two separate things. Push the wire back
in and the LED returns.

**Challenge.** Replace the LED with the motor or the fan of the kit and switch it with the same
circuit. Then control its **speed** instead of only on and off: the potentiometer project later in
this chapter shows how to read a knob on ``A0``, and ``analogWrite()`` on the base pin turns that
reading into a duty cycle. Read the warning below before you connect a motor.

.. warning::

    A motor is an inductive load. When the transistor switches it off, the coil produces a voltage
    spike of many times the supply voltage, and that spike destroys the transistor. Before you connect
    a motor, put a diode across its two terminals, with the cathode — the end marked with the ring —
    towards the supply. The TA6586 driver of this kit already contains that protection and is the
    better choice for motors in the sensor chapter.

4. Troubleshooting
------------------

**The LED is on and cannot be switched off**

* **Cause:** The transistor is inserted the wrong way round, so collector and emitter are exchanged, or the collector and emitter are shorted by a wire.
* **Solution:** Check the three legs once more: flat side facing you, left leg with the arrow to ``GND``, middle leg through the resistor to ``D6``, right leg to the LED.

**Nothing happens, and the transistor is marked S8550**

* **Cause:** A PNP transistor is in an NPN circuit. In this wiring it never switches on, so the LED never lights.
* **Solution:** Swap in an S8050. The two parts look the same; compare the printing on the flat face. The S8550 stays in the box for now.

**The LED lights weakly and the transistor becomes warm**

* **Cause:** The transistor is not fully switched on, for example because the base resistor is far too large or the base is connected to ``3V3`` directly.
* **Solution:** Use the 1 kohm resistor from the kit and connect the base only through it to the pin.

**The button does nothing at all**

* **Cause:** Both legs of the button are on the same side, so they are connected permanently — or its second leg is not on ``GND``.
* **Solution:** Take one leg from each side of the button and check with the wiring table that one leg really reaches ``GND``.

**The LED lights as soon as I touch the board**

* **Cause:** The base is a very high-impedance input and picks up any stray charge; a loose base wire acts like an antenna.
* **Solution:** Fix the base resistor in the breadboard so that the connection is firm, and keep the base wire short.

5. Summary
----------

You can now control a load with a component that is far stronger than the pin itself. Every relay,
motor driver and power switch in this kit is built on this idea.

* The transistor sits on the low side: emitter to ``GND``, collector to the load, base through a resistor to the pin
* The pin delivers a few milliamps of base current and the transistor multiplies it by its gain
* The current of the load never passes through the ESP32, which is what makes this circuit so useful
* Only an **NPN** works in this wiring; the PNP in the kit is the mirror image and would never switch on here
* Inductive loads need a protection diode, or their voltage spike will destroy the transistor

The next project puts exactly this switch to work on a load you can hear instead of see: a buzzer.
