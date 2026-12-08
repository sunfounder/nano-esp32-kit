.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _board_overview:

The Arduino Nano ESP32
======================

This is the board that runs every sketch of the course. It is Nano-shaped - two rows of pins and a
USB-C socket - and under the shield it carries an ESP32-S3: a dual-core 240 MHz processor with
Wi-Fi and Bluetooth, 16 MB of flash and 8 MB of PSRAM. Everything else in the kit is built around
it.

.. figure:: /img/nano_esp32_top.jpg
    :width: 100%
    :align: center

    The board from above. The names printed next to the pins are the ones a sketch writes, and the
    shielded can on the right is the ESP32-S3 module.

What is on the board
--------------------

* a **yellow LED** on ``D13``, which is ``LED_BUILTIN`` and active high
* an **RGB LED** - red ``D14``, green ``D15``, blue ``D16``, active low. Those three names live
  inside the board package: the LEDs are on the module, not on the pin rows
* a **BOOT** button (``B1``) and a **RESET** button
* a **USB-C socket** that talks to the computer directly, so no adapter is needed
* eight pins that can measure a voltage, ``A0`` to ``A7``

Pin names
---------

A sketch asks for ``D2`` or ``A0`` - the name printed next to that pin on the board. It never
writes the chip's GPIO number; the board package translates one into the other. That is also why a
sketch found on the internet may use different names for the same pins.

Analog inputs
-------------

Eight pins can measure a voltage. What decides whether you may use one is the radio:

.. list-table::
    :widths: 24 30 46
    :header-rows: 1

    *   - Pin
        - Works while Wi-Fi is on
        - Why
    *   - ``A0``-``A3``
        - yes
        - the first analog unit
    *   - ``A4``-``A7``
        - **no**
        - the second analog unit, and Wi-Fi uses it

A sketch that reads a sensor *and* talks to Wi-Fi therefore has only ``A2`` and ``A3`` left, because
the display takes ``A0`` and ``A1``. A sketch with no Wi-Fi can use any of the eight.

What the expansion board does with these pins is on :doc:`/expansion_board`; the screen has its own
page, :doc:`/tft_panel`.

More about the board
--------------------

Arduino's own page has the datasheet, the pinout and the schematic:
`Arduino Nano ESP32 <https://docs.arduino.cc/hardware/nano-esp32>`_.
