.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _tft_panel:

The 2.4-inch panel
==================

The screen of the kit. It is not a part the reader wires: it is a module with its own ribbon, it
plugs onto the expansion board, and the board support library brings it up. A sketch then draws on
it with ``ext.display``.

.. figure:: /img/panel_mounting.jpg
    :width: 100%
    :align: center

    The panel on the board. The highlighted ribbon is the panel's own, and it gives the
    orientation: it faces the corner with the USB-C socket.

What it is
----------

.. list-table::
    :widths: 22 78
    :header-rows: 1

    *   - Part
        - Detail
    *   - panel
        - 2.4-inch IPS, 240 x 320 pixels
    *   - controller
        - ST7789, driven over SPI on a bus of its own
    *   - module
        - 41.1 x 57.6 x 1.6 mm, with the ribbon bonded along one edge
    *   - backlight
        - on whenever the board has power; there is no backlight pin to switch
    *   - reset
        - the board resets the panel through its own RC network, so no MCU pin is used

Pins it takes
-------------

The module plugs onto the 14-pin row where these four signals sit together, plus ``3V3`` and
``GND``. Nothing else on the board may use them once the display chapter starts:

.. list-table::
    :widths: 18 18 24 40
    :header-rows: 1

    *   - Silkscreen
        - Arduino pin
        - Library name
        - What it carries
    *   - ``D13``
        - 13
        - ``TFT_CS``
        - chip select
    *   - ``B0``
        - 14
        - ``TFT_MOSI``
        - data out to the panel
    *   - ``A0``
        - 17
        - ``TFT_DC``
        - data or command
    *   - ``A1``
        - 18
        - ``TFT_SCLK``
        - SPI clock
    *   - \-
        - \-
        - \-
        - reset, through the board's RC network

Orientation
-----------

The library brings the panel up with the orientation and the colour order of the panel the kit
ships, so a sketch does not have to know either. A layout that needs 320 x 240 asks for it
explicitly, with ``ext.display.begin(1)``.

The first lesson's three colour screens and four corner labels exist to prove both at a glance:
if red, green and blue look right, the colour order is right; if ``TL`` sits at the top left, the
orientation is right. Do not call ``setRotation()`` afterwards - the setup has already run.

Its connector
-------------

The module's ribbon comes out on a 14-pin FFC, 0.5 mm pitch. Each pin, and where the board sends
it:

.. list-table::
    :widths: 10 16 30 44
    :header-rows: 1

    *   - Pin
        - Signal
        - What it is
        - Where it goes
    *   - 1
        - NC
        - not used
        - left open
    *   - 2
        - ``GND``
        - ground
        - the common ground
    *   - 3
        - ``LED-``
        - backlight cathode
        - to ground through the board's MOSFET, so the light stays on
    *   - 4
        - ``LED+``
        - backlight anode, 3.0-3.4 V
        - ``3V3``
    *   - 5
        - ``GND``
        - ground
        - the common ground
    *   - 6
        - ``/RESET``
        - panel reset, active low
        - the board's RC network - no MCU pin
    *   - 7
        - ``A0``
        - data or command
        - ``A0``
    *   - 8
        - ``SDA``
        - SPI data in
        - ``B0``
    *   - 9
        - ``SCK``
        - SPI clock
        - ``A1``
    *   - 10
        - ``VCC``
        - panel supply, 2.8-3.3 V
        - ``3V3``
    *   - 11
        - ``IOVCC``
        - IO supply, 1.8-3.3 V
        - ``3V3``
    *   - 12
        - ``CS``
        - chip select, active low
        - ``D13``
    *   - 13
        - ``GND``
        - ground
        - the common ground
    *   - 14
        - NC
        - not used
        - left open

A sketch never configures any of this: the pin map and the panel settings live in the board
support library, and :doc:`/get_start/libraries` is where a reader installs it.
