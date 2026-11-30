.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

The Nano ESP32 Board
====================

*To be written — board overview, onboard LEDs, pinout, USB-C features.*

Analog Inputs
-------------

Eight pins can measure a voltage: ``A0`` to ``A7``. They are not all equally usable, and the
reason is worth knowing once, because it decides which pin a sensor may sit on.

The Arduino names are not GPIO numbers. On this board ``A0`` is GPIO 1, ``A1`` is GPIO 2, and
so on up to ``A7`` at GPIO 14. The chip has two analog units: **ADC1 covers GPIO 1-10, ADC2
covers GPIO 11-20**, and **ADC2 stops working while Wi-Fi is on**.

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

Two consequences for the lessons:

- the display module occupies ``A0`` and ``A1``, so from the display chapter on a sensor moves
  to ``A4`` or ``A5`` when no Wi-Fi is involved;
- a sketch that both uses Wi-Fi and reads a sensor has only ``A2`` and ``A3`` available.

The full pin table, with the source file it comes from, is in the repository's
``hardware/README.md``.