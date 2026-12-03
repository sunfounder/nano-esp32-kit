.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

First Run
=========

This page is the whole setup in one pass: install the software, get the lesson code, and make the
first sketch print into the Serial Monitor. It is done **once** and takes about fifteen minutes,
including the downloads.

Work through the steps in order. If one of them does not look the way it is described, stop there and
fix it — the next step depends on it. The answers are in the :doc:`/faq`.

1. Install the Arduino IDE
--------------------------

#. Open https://www.arduino.cc/en/software in a browser.
#. Download the file for your computer. Take the **2.x** one — the older 1.8.x has a different
   window layout and the menus below will not match:

   * **Windows** — "Windows Win 10 and newer, 64 bits"
   * **macOS** — "macOS ... Intel" or "... Apple Silicon", whichever your Mac is
   * **Linux** — "Linux AppImage 64 bits (X86-64)"

#. Install it:

   * **Windows** — run the downloaded ``.exe`` and allow the driver installation when Windows asks
     for it. If a blue "Windows protected your PC" window appears, choose **More info** and then
     **Run anyway**.
   * **macOS** — drag the Arduino IDE into **Applications**. If macOS refuses to open it the first
     time, open **System Settings > Privacy & Security** and click **Open Anyway**.
   * **Linux** — make the AppImage executable (right-click, **Properties**, allow executing) and start
     it. Your user also has to be allowed to use serial ports: add yourself to the ``dialout`` group
     and log in again.

#. Start the IDE. You should see the editor window with an empty sketch and a toolbar along the top.

2. Install the board package
----------------------------

The board package teaches the IDE about the Nano ESP32. It is a few hundred megabytes, so give it a
few minutes.

#. Open **Tools > Board > Boards Manager**, or click the boards icon in the left-hand sidebar.
#. Type **Arduino ESP32** into the search field. Typing the full name would hide the second package,
   and the second package is the trap.
#. Two packages in that list look almost the same. Install the one **published by Arduino**:

   * **Arduino ESP32 Boards**, published by *Arduino* — the package this course uses.
   * **esp32**, published by *Espressif Systems* — a different package with a different pin numbering.

#. In the version drop-down at the right of the entry, choose **2.0.18**. That is the version the
   lessons are tested with, and newer versions change behaviour.
#. Click **INSTALL** and wait. The button turns into a progress bar, and finally into the word
   **INSTALLED**.

.. image:: /get_start/img/ide_boards_manager.png
    :width: 70%
    :align: center
    :alt: Boards Manager with the search field holding Arduino ESP32 and the entry published by
          Arduino expanded, showing version 2.0.18 and an INSTALL button, with a second and
          similarly named package below it

3. Select the board, then set two options
-----------------------------------------

Board-specific entries appear in the **Tools** menu only after a board has been selected, so this
order matters.

#. **Tools > Board > Arduino ESP32 Boards > Arduino Nano ESP32**
#. **Tools > Pin Numbering > By Arduino pin** — the lessons use the pin names printed on the board
   (``D2``, ``A0``), not raw GPIO numbers.
#. **Tools > USB Mode > Normal mode (TinyUSB)** — this is the default, so nothing has to be changed.
   The other entry, *Debug mode (Hardware CDC)*, is for attaching a hardware debugger; it also
   changes the port the board appears as.

The three entries then read like this:

.. image:: /get_start/img/ide_tools_menu.png
    :width: 85%
    :align: center
    :alt: The Tools menu with Board: Arduino Nano ESP32, Pin Numbering: By Arduino pin, and
          USB Mode: Normal mode (TinyUSB) visible in the board section

The IDE remembers this for every sketch afterwards.

4. Get the lesson code
----------------------

Download the course repository, either as a ZIP or with ``git clone``, and unzip it where you can find
it again. :doc:`/get_start/download_code` has both commands and the folder layout; you only need to
know, for this page, that the folder of a lesson holds one ``.ino`` file of the same name.

5. Open the first sketch
------------------------

**File > Open**, then navigate to ``01_basic/01_hello_nano_esp32/01_hello_nano_esp32.ino`` and pick
the file. The IDE opens it in a new tab whose title is the file name.

6. Connect the board and choose the port
----------------------------------------

#. Connect the Nano ESP32 with a **USB-C data cable**. A charge-only cable powers the board but
   carries no data, and the port never appears.
#. Use the **Nano ESP32's own USB-C socket** — the one on the small blue board itself. If the Nano
   sits on the expansion board, that board has a second socket labelled **USB SERIAL**; that one is
   not the board.
#. Under **Tools > Port**, pick the entry that has just appeared: on Windows a ``COM`` number such as
   ``COM7``, on macOS ``/dev/cu.usbmodem...``, on Linux ``/dev/ttyACM0``. If several entries are
   listed, unplug the board and open the menu again — the entry that disappeared is the one you want.

   The same choice sits in the toolbar, in the menu beside the **Upload** button, which is quicker
   than going through the menus:

   .. image:: /get_start/img/ide_board_port_selector.png
       :width: 70%
       :align: center
       :alt: The board and port menu in the toolbar: Arduino Nano ESP32 on COM7 selected, an unknown
             board on COM1, a DFU entry, and the entry Select other board and port at the bottom

   **Select other board and port…** opens a dialog that shows the board **twice**, once from the
   ``Arduino ESP32 Boards`` package and once from ``esp32``. The parentheses in each line name the
   package; take the one that says *Arduino ESP32 Boards*:

   .. image:: /get_start/img/ide_board_and_port.png
       :width: 90%
       :align: center
       :alt: The Select Other Board and Port dialog, with Arduino Nano ESP32 - Arduino ESP32 Boards
             ticked on the left and COM7 Serial Port (USB) ticked on the right

7. Upload the sketch
--------------------

#. Press the **Upload** button in the toolbar — the arrow pointing right. The check mark beside it
   only compiles the sketch without sending anything.
#. Watch the panel at the bottom: the IDE compiles the sketch, shows a progress bar, and finally
   **Done uploading**. The board resets and starts the sketch.
#. **If the Nano sits on the expansion board, switch the expansion board off before the upload, and
   on again afterwards.** With it on, the camera, the card slot, the display and its backlight draw
   from the same 5 V rail, and the upload breaks with ``LIBUSB_ERROR_PIPE`` or ``exit status 74``.
   The order that works, every time: switch the expansion board **off**, upload, switch it **on**,
   then press **RESET**.

8. Open the Serial Monitor
--------------------------

Click the **Serial Monitor** icon in the top right corner of the window — the small magnifier. A panel
opens at the bottom with a speed drop-down, usually set to **9600**; change it to **115200**, which is
the speed every sketch of this course uses. Uploading closes the monitor, so open it again after every
upload.

What you should see
-------------------

.. code-block:: text

   Hello Nano ESP32!
   The on-board yellow LED is on pin D13
   Watch the yellow LED and the RGB LED cycle through colours.
   Red
   Green
   Blue
   Yellow LED only
   Red
   ...

Three lines from ``setup()``, then one line every half second while the sketch runs — and the LEDs on
the board change with those lines. That is the end of the setup: from here on, a lesson is open the
sketch, upload it, read the monitor.

Nothing on the monitor, or the board is missing from **Tools > Port**? The :doc:`/faq` under
*Uploading* has the three usual causes. The board's own modules — display, camera, card slot — need one
more library, which is on :doc:`/get_start/libraries`; nothing on this page depends on it.
