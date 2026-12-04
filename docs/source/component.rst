.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _cpn_list:

Components
================================================================================

Below is the introduction to each component, which contains the operating principle of the component and the corresponding projects. The two boards of the kit come first, because everything else is connected to them.

.. _board_overview:

The board: Arduino Nano ESP32
-----------------------------

The **Arduino Nano ESP32** is the board that runs every sketch of this course. It is a Nano-shaped
carrier for an ESP32-S3 module (NORA-W106), so it has the familiar two rows of pins and a USB-C socket,
and underneath it has a dual-core 240 MHz processor with Wi-Fi and Bluetooth, 16 MB of flash and
8 MB of PSRAM.

What it carries that a sketch can use:

* a **yellow LED** on ``D13``, which is ``LED_BUILTIN`` and active high
* an **RGB LED** — three LEDs in one package, red ``D14`` / green ``D15`` / blue ``D16``, active low
* a **BOOT** button (``B1``) and a **RESET** button
* a **USB-C socket** that talks to the computer directly; no adapter is needed
* eight analog inputs ``A0``–``A7``, four of which stay usable while Wi-Fi is on

The pin names on the board (``D2``, ``A0``, ``B0`` …) are **Arduino pin numbers**, not GPIO numbers.
The board package maps them, and the course never writes raw GPIO numbers in a sketch.

Analog inputs
~~~~~~~~~~~~~

Eight pins can measure a voltage: ``A0`` to ``A7``. They are not all equally usable, and the reason is
worth knowing once, because it decides which pin a sensor may sit on.

The Arduino names are not GPIO numbers. On this board ``A0`` is GPIO 1, ``A1`` is GPIO 2, and so on up
to ``A7`` at GPIO 14. The chip has two analog units: **ADC1 covers GPIO 1-10, ADC2 covers GPIO
11-20**, and **ADC2 stops working while Wi-Fi is on**.

.. list-table::
    :widths: 20 15 20 45
    :header-rows: 1

    *   - Pin
        - Number
        - Real GPIO
        - Usable when Wi-Fi is on
    *   - ``A0``
        - 17
        - GPIO 1
        - yes - ADC1
    *   - ``A1``
        - 18
        - GPIO 2
        - yes - ADC1
    *   - ``A2``
        - 19
        - GPIO 3
        - yes - ADC1
    *   - ``A3``
        - 20
        - GPIO 4
        - yes - ADC1
    *   - ``A4``
        - 21
        - GPIO 11
        - **no** - ADC2, also I2C ``SDA``
    *   - ``A5``
        - 22
        - GPIO 12
        - **no** - ADC2, also I2C ``SCL``
    *   - ``A6``
        - 23
        - GPIO 13
        - **no** - ADC2
    *   - ``A7``
        - 24
        - GPIO 14
        - **no** - ADC2

Two consequences:

- the display module occupies ``A0`` and ``A1``, so a sensor moves to ``A4`` or ``A5`` when no Wi-Fi
  is involved;
- a sketch that both uses Wi-Fi and reads a sensor has only ``A2`` and ``A3`` available.

.. _expansion_board_overview:

The expansion board
-------------------

The **Nano ESP32 Camera Extension** carries the Nano and everything that needs a connector. The Nano
plugs into the two rows of female headers in the middle of the board, module side up; the board then
breaks every pin of the Nano out on two header rows and two screw terminals, and adds the three
modules of the kit:

* a **24-pin FFC camera connector** with the camera module
* a **2.4-inch ST7789 display** — a module that plugs onto the header row on the right-hand side,
  where ``3V3``, ``GND``, ``D13``, ``B0``, ``A0`` and ``A1`` sit together
* a **microSD slot**, wired as SDMMC in one-bit mode

Plus a 2-pin battery connector, a power switch, its own USB-C socket labelled **USB SERIAL**, a
**BOOT** button, a **RESET** button, and a **QWIIC** connector for I2C modules.

**What the modules occupy, and what is therefore not free:**

* display — ``D13``, ``B0``, ``A0``, ``A1``, with ``3V3`` and ``GND``
* microSD — ``A2`` (D0), ``A3`` (clock), ``A4`` (command)
* camera — fourteen pins: ``D2``/``D3`` (the camera's I2C), ``D4``/``D5``/``D6``/``D7``,
  ``D8``/``D9``/``D10``/``D11``/``D12`` and ``A5``/``A6``/``A7``
* QWIIC — ``D2``/``D3``, the same two pins as the camera's I2C
* the expansion board's own **BOOT** button — ``B1``, shared with the Nano's BOOT button

A sketch never configures any of this: the display, the camera and the card slot are driven by one
library, which holds the pin map and the panel settings of the board. See
:doc:`/get_start/libraries`.

**The power switch matters.** With it off the Nano still runs from USB and the camera still answers,
but the card and the display have no power. It also has to be **off while a sketch is uploaded**, and
switched on again afterwards, then RESET — the modules draw from the same 5 V rail as the USB link.

Parts in the kit
----------------

**Basic**

.. toctree::
    :maxdepth: 1

    ../_shared/component/cpn_breadboard
    ../_shared/component/cpn_resistor
    ../_shared/component/cpn_transistor
    ../_shared/component/cpn_wires

**Display**

.. toctree::
    :maxdepth: 1

    ../_shared/component/cpn_led
    ../_shared/component/cpn_rgb_led

**Sound**

.. toctree::
    :maxdepth: 1

    ../_shared/component/cpn_buzzer

**Driver**

.. toctree::
    :maxdepth: 1

    ../_shared/component/cpn_motor_dc
    ../_shared/component/cpn_ta6586
    ../_shared/component/cpn_pump
    ../_shared/component/cpn_servo_sg90

**Controller**

.. toctree::
    :maxdepth: 1

    ../_shared/component/cpn_button
    ../_shared/component/cpn_potentiometer
    ../_shared/component/cpn_tilt_switch
    ../_shared/component/cpn_joystick_module

**Sensor**

.. toctree::
    :maxdepth: 1

    ../_shared/component/cpn_ws2812_bar
    ../_shared/component/cpn_ws2812_module
    ../_shared/component/cpn_soil_moisture
    ../_shared/component/cpn_thermistor
    ../_shared/component/cpn_dht11_module
    ../_shared/component/cpn_pir_module
    ../_shared/component/cpn_ultrasonic_module
    ../_shared/component/cpn_10_axis_imu
    ../_shared/component/cpn_camera_module
