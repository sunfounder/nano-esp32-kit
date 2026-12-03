.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _transistor_switch:

13 Transistor Switch
====================

In the buzzer project the transistor appeared almost as a detail. Here it becomes the main character: the load is no longer powered by the pin at all, and the pin only decides *whether* the transistor conducts. This is how a microcontroller controls something big.

In this lesson, you will learn to:

* Use an NPN transistor as a switch on the low side of a load
* Calculate the base current through the 1 kohm resistor
* Separate the control side (the pin) from the load side (the supply)
* Explain why inductive loads such as motors need a protection diode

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
    *   - :ref:`cpn_led`
        - \-
    *   - :ref:`cpn_button`
        - \-
    *   - :ref:`cpn_transistor`
        - \-

**Software Requirements**

Same as in the first project of this chapter: **Arduino IDE 2.x**, the **Arduino ESP32 Boards** package, the board **Arduino Nano ESP32**, Serial Monitor at **115200 baud**.

**Wiring**

The button on ``D5`` decides, the pin ``D6`` drives the base, and the LED hangs between ``3V3`` and the collector of the transistor. With the **flat side of the S8050 facing you and its legs pointing down**, the left leg is the emitter, the middle leg is the base and the right leg is the collector.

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
    *   - ``3V3``
        - 10 kohm resistor, first leg
        - pull-up for the button pin
    *   - 10 kohm resistor, second leg
        - ``D5``
        - same node as the button leg
    *   - ``D5``
        - push button, first leg
        - 10 kohm pull-up to ``3V3``, the internal pull-up is on as well
    *   - push button, second leg
        - ``GND``
        - the button closes the circuit to GND

.. The wiring diagram of this project is not drawn yet. When the picture is ready,
.. save it as /img/wiring/wiring_transistor_switch.png and replace this comment with:
..
.. image:: /img/wiring/wiring_transistor_switch.png
    :width: 100%
    :align: center

2. Code
-------

#. Open ``13_transistor_switch.ino`` (**File > Open**, folder ``01_basic/13_transistor_switch``).
#. Check the board and the port, then click **Upload**.
#. Open the **Serial Monitor** at **115200 baud** and hold the button.

.. literalinclude:: ../_code/01_basic/13_transistor_switch/13_transistor_switch.ino
   :language: cpp
   :linenos:

**How It Works**

* Look at where the current of the LED flows: from ``3V3``, through the resistor and the LED, into the collector, out of the emitter and to ``GND``. **None of it passes through the ESP32.** The pin only supplies the base.
* The base current is set by the 1 kohm resistor: ``(3.3 V - 0.7 V) / 1 kohm = 2.6 mA``. The 0.7 V is the base-emitter voltage of a conducting silicon transistor.
* The transistor multiplies this current by its gain. With a gain of about 100, 2.6 mA at the base allows more than 100 mA to flow through the collector — about forty times what the pin could deliver on its own.
* ``digitalWrite(BASE_PIN, pressed ? HIGH : LOW)`` therefore does not light the LED; it decides whether the transistor is a closed or an open switch. The LED is only a stand-in for a bigger load.
* The button is still read as a level, as in the push button project, and the Serial Monitor reports only the moments in which the transistor changes state.

3. Experiment
-------------

**Make it yours.** One value at a time, then upload again.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - press and hold the button
        - the motor runs while you hold and stops when you let go: the transistor is a switch
    *   - watch the Serial Monitor
        - it prints the state of the pin, not the motor: the code only controls the pin
    *   - ``delay(10)`` → ``150``
        - a quick tap is missed while the sketch is busy
    *   - disconnect the motor, keep the button
        - the sketch prints the same thing - it cannot tell the motor is gone


.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Try this
        - What happens
    *   - Replace the 1 kohm base resistor with 10 kohm
        - The LED still lights, because even 0.26 mA of base current is amplified enough
    *   - Replace it with 100 ohm
        - Also works, but the pin now delivers more current than necessary — a waste, not a fault
    *   - Replace the LED with the DC motor of the kit
        - The transistor switches the motor, but read the note about the protection diode first
    *   - Replace the LED with the fan of the kit
        - The same circuit becomes a fan that follows a button
    *   - Disconnect the base resistor and touch the loose end with your finger
        - The transistor sometimes switches on from the tiny currents in your body — the base input is extremely sensitive
    *   - Put the LED between the emitter and ``GND`` instead of at the collector
        - It still lights, but the transistor now acts as an emitter follower; the LED is dimmer and the behaviour is different

**Challenge.** Replace the LED with the motor or the fan and control the speed instead of only switching it on and off. Write the value of a potentiometer on ``A0`` to the base pin with ``analogWrite()``.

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

**The LED lights weakly and the transistor becomes warm**

* **Cause:** The transistor is not fully switched on, for example because the base resistor is far too large or the base is connected to ``3V3`` directly.
* **Solution:** Use the 1 kohm resistor from the kit and connect the base only through it to the pin.

**The button does nothing at all**

* **Cause:** The button is wired across the trench of the breadboard, or its second leg is not on ``GND``.
* **Solution:** Place the button so that its legs straddle the trench and check with the wiring table that one leg really reaches ``GND``.

**The LED lights as soon as I touch the board**

* **Cause:** The base is a very high-impedance input and picks up any stray charge; a loose base wire acts like an antenna.
* **Solution:** Fix the base resistor in the breadboard so that the connection is firm, and keep the base wire short.

5. Summary
----------

You can now control a load with a component that is far stronger than the pin itself. Every relay, motor driver and power switch in this kit is built on this idea.

* The transistor sits on the low side: emitter to ``GND``, collector to the load, base through a resistor to the pin
* The pin delivers a few milliamps of base current and the transistor multiplies it by its gain
* The current of the load never passes through the ESP32, which is what makes this circuit so useful
* Inductive loads need a protection diode, or their voltage spike will destroy the transistor

Two projects are left in this chapter. The next one looks more closely at the PWM signal that dims an LED — what exactly it means to write a number between 0 and 255.
