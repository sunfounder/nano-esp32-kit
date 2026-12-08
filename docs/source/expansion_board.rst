.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _expansion_board:

The expansion board
===================

The Nano ESP32 does the computing; this board gives it a screen, a camera, a card slot and a power
supply. It also breaks every pin of the Nano out twice - on header rows for jumper wires and on
screw terminals for something that should stay put - so a lesson can plug a part in without a
breadboard.

.. figure:: /img/expansion_board_photo.jpg
    :width: 100%
    :align: center

    The board from above, with the Nano in the middle and the camera plugged in at the top. The two
    green blocks are the screw terminals; the four black rows around the Nano are the header rows.

What is on it
~~~~~~~~~~~~~

.. list-table::
    :widths: 18 82
    :header-rows: 1

    *   - Part
        - What the kit puts there
    *   - display
        - a 2.4-inch IPS panel, 240 x 320, ST7789 controller, on the panel's own SPI bus
    *   - camera
        - a 2 MP module on a 24-pin FFC, plugged into the board
    *   - card slot
        - microSD, wired as SDMMC in one-bit mode
    *   - QWIIC
        - one 4-pin I2C socket (SH1.0); it shares ``D2``/``D3`` with the camera
    *   - battery
        - one 3.7 V cell on a PH2.0 connector, charged from USB-C
    *   - headers
        - four 14-pin rows and two 14-pin screw terminals
    *   - buttons
        - **BOOT** and **RESET**, both also on the Nano itself
    *   - USB
        - one USB-C socket for power and charging; the sketch goes in through the
          Nano's own socket
    *   - size
        - 72.1 x 64.1 x 1.6 mm, four M3 mounting holes

Putting it together
~~~~~~~~~~~~~~~~~~~

#. The Nano goes into the two rows in the middle of the board, USB-C towards the outside edge.
#. The display board goes onto its 14-pin row. The ribbon on its left edge faces the USB-C corner.
#. The camera's FFC goes into the 24-pin socket with the gold contacts facing down, and the
   connector's flap is pressed flat afterwards.
#. The battery plugs into the PH2.0 connector; the red wire goes to the marked side.
#. The card goes in label up. Format it **FAT32**, 32 GB or less; the board mounts it at
   ``/sdcard``.

Two power sources
~~~~~~~~~~~~~~~~~

**One cable is enough.** The Nano's own USB-C cable powers the board and its modules as well, so
a lesson runs on that one cable. A 3.7 V cell on the PH2.0 connector keeps the board going once
the cable comes out, and the board's own USB-C socket charges the cell while it is plugged in.

Careful with the two sockets. The **expansion board's** socket is labelled **USB SERIAL** and
is the power input; a sketch is uploaded through the **Nano's own USB-C socket**, on the small
blue board. The IDE only ever sees the Nano, so the data cable goes there.
:doc:`/get_start/first_run` goes through the port choice.

The **power switch** decides what the modules get:

- switched **off**, the Nano still runs from USB, but the display and the card have no power;
- it has to be **off while a sketch is uploaded** - the modules draw from the same 5 V rail as the
  USB link, and the transfer stops halfway through;
- the order that works: switch off, upload, switch on, then press RESET. The page that walks
  through it is :doc:`/get_start/first_run`.

Pins
~~~~

.. figure:: /img/panel_mounting.jpg
    :width: 100%
    :align: center

    The same board with the panel mounted. The highlighted ribbon is the panel's own, and it gives
    the orientation: it faces the corner with the USB-C socket.

One row per pin. A cell names the signal that module uses - the same names the board support
library defines, so a sketch and this table agree. A dash means that module does not use the pin,
so a row of dashes is a pin you can wire a new part to. The **Wi-Fi** column marks the pins the
radio takes away.

.. list-table::
    :widths: 10 14 13 22 12 29
    :header-rows: 1

    *   - Pin
        - display
        - microSD
        - camera
        - Wi-Fi
        - also
    *   - ``D0``
        - \-
        - \-
        - \-
        - \-
        - \-
    *   - ``D1``
        - \-
        - \-
        - \-
        - \-
        - \-
    *   - ``D2``
        - \-
        - \-
        - SIOD
        - \-
        - QWIIC ``SDA`` - the same pin
    *   - ``D3``
        - \-
        - \-
        - SIOC
        - \-
        - QWIIC ``SCL`` - the same pin
    *   - ``D4``
        - \-
        - \-
        - VSYNC
        - \-
        - \-
    *   - ``D5``
        - \-
        - \-
        - HREF
        - \-
        - \-
    *   - ``D6``
        - \-
        - \-
        - ``CAM_D7``
        - \-
        - \-
    *   - ``D7``
        - \-
        - \-
        - XCLK
        - \-
        - \-
    *   - ``D8``
        - \-
        - \-
        - ``CAM_D6``
        - \-
        - \-
    *   - ``D9``
        - \-
        - \-
        - ``CAM_D5``
        - \-
        - \-
    *   - ``D10``
        - \-
        - \-
        - PCLK
        - \-
        - \-
    *   - ``D11``
        - \-
        - \-
        - ``CAM_D4``
        - \-
        - \-
    *   - ``D12``
        - \-
        - \-
        - ``CAM_D0``
        - \-
        - \-
    *   - ``D13``
        - ``TFT_CS``
        - \-
        - \-
        - \-
        - the yellow LED, ``LED_BUILTIN``
    *   - ``A0``
        - ``TFT_DC``
        - \-
        - \-
        - \-
        - \-
    *   - ``A1``
        - ``TFT_SCLK``
        - \-
        - \-
        - \-
        - \-
    *   - ``A2``
        - \-
        - ``SD_D0``
        - \-
        - \-
        - \-
    *   - ``A3``
        - \-
        - ``SD_CLK``
        - \-
        - \-
        - \-
    *   - ``A4``
        - \-
        - ``SD_CMD``
        - \-
        - **no** (analog)
        - \-
    *   - ``A5``
        - \-
        - \-
        - ``CAM_D2``
        - **no** (analog)
        - \-
    *   - ``A6``
        - \-
        - \-
        - ``CAM_D1``
        - **no** (analog)
        - \-
    *   - ``A7``
        - \-
        - \-
        - ``CAM_D3``
        - **no** (analog)
        - \-
    *   - ``B0``
        - ``TFT_MOSI``
        - \-
        - \-
        - \-
        - \-
    *   - ``B1``
        - \-
        - \-
        - \-
        - \-
        - the BOOT button, shared with the Nano's
    *   - ``3V3``
        - \-
        - \-
        - \-
        - \-
        - the 3.3 V rail, shared by every module and sensor
    *   - ``5V``
        - \-
        - \-
        - \-
        - \-
        - the 5 V rail, for a buzzer or a motor driver
    *   - ``GND``
        - \-
        - \-
        - \-
        - \-
        - common ground

The mark is about analog reads only. The same pins still work as digital ones, which is how the
card and the camera keep running with Wi-Fi on.

A pin is only driven while its module is set up. The card and the camera hold their pins as digital
signals, so while that module runs the pin is gone for everything - an ``analogRead()`` on the
camera's ``A5`` would only see its data line. ``A0`` and ``A1`` are the exception: the display owns
them from the display chapter on, because every sketch in it sets the panel up.

Which analog pins are left
~~~~~~~~~~~~~~~~~~~~~~~~~~

The two rules above are independent, so what is available depends
on what the sketch sets up. A cell names the module that holds the pin, or what the pin is still
good for; rows without Wi-Fi assume the radio is off.

.. list-table::
    :widths: 26 24 20 30
    :header-rows: 1

    *   - In use
        - ``A2`` / ``A3``
        - ``A4``
        - ``A5``-``A7``
    *   - nothing, no Wi-Fi
        - analog or digital
        - analog or digital
        - analog or digital
    *   - the card
        - the card
        - the card
        - analog or digital
    *   - the camera
        - analog or digital
        - analog or digital
        - the camera
    *   - the card and the camera
        - the card
        - the card
        - the camera
    *   - Wi-Fi
        - analog or digital
        - digital only
        - digital only
    *   - Wi-Fi and the camera
        - analog or digital
        - digital only
        - the camera
    *   - Wi-Fi and the card
        - the card
        - the card
        - digital only

The digital pins are not in this table: Wi-Fi does not touch them, and the camera takes ``D2``-``D12``
while it runs.

A sketch never configures any of this: the display, the camera and the card slot are driven by one
library, which holds the pin map and the panel settings of the board. See
:doc:`/get_start/libraries`.
