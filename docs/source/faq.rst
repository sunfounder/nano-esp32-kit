.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

FAQ
===

Uploading
---------

**The board does not appear under Tools > Port.**

Two usual reasons: the cable carries power but no data, or the port is held by another program. Use
the USB-C cable from the kit, try another USB port on the computer, and close any second IDE window
or serial monitor. If the board is still not found, **press its reset button twice in quick
succession**: it restarts in bootloader mode, the LED pattern changes, and it appears in the list
again. Plug the cable into the **Nano ESP32's own USB-C socket**, not into the expansion board's
**USB SERIAL** socket - the IDE talks to the board, and only one of the two sockets is the board.

**The upload fails with LIBUSB_ERROR_PIPE or uploading error: exit status 74.**

Not a code problem, and not a broken board. The upload is a short burst of USB traffic,
and while the expansion board is **on** the camera, the card slot, the panel and its
backlight all draw from the same USB 5 V rail. The current spike during the transfer
drops the USB link, and the upload dies in the middle.

The order that works every time:

#. Switch the expansion board **off**.
#. Upload the sketch.
#. Press **RESET** on the board.
#. Switch the expansion board **on** again - the panel, the card and the camera need power.
   camera, the card and the display come alive at that moment.

``dfu-util`` fails the same way for the same reason. If an upload still fails with the
switch off, close the Arduino IDE (it holds the DFU device between attempts), try another
USB port on the back of the computer rather than a hub, and use a cable that is known to
carry data, not only power.

**The upload succeeds but nothing happens on the panel.**
The panel keeps its last picture until a sketch initialises it, so an old image does not
prove the new sketch is running. Press **RESET**, and if that changes nothing, power-cycle
the board: unplug USB, switch the expansion board off and on, plug USB back in.

**The Serial Monitor shows nothing at all.**
Check the speed in the monitor first: the sketches use **115200**, and the monitor usually
starts at 9600. If that is right, pick the board's port again in **Tools → Port** — the
board has more than one USB socket on the expansion board, and only one of them is the
Nano ESP32 itself.

**The upload says it finished, but the sketch does not seem to run.**
Check **Tools → Board** first: it has to say *Arduino Nano ESP32*, not an ``esp32`` entry from
the other package with a similar name. Then check **Tools → Port** - with the expansion board
attached there are two sockets, and the IDE has to be pointed at the Nano ESP32 itself.

Camera and card
---------------

**The camera reports ESP_ERR_NOT_SUPPORTED.**
The sketch asked the sensor for a pixel format it does not produce. The lesson code
already tries the formats a camera on this board can offer, so seeing this on the last
attempt means the camera is not answering as expected: re-seat the camera's flat cable,
check that the expansion board is switched on, and power-cycle the board. If it still
fails, the module itself is the place to look, not your sketch.

**The card will not mount, or mounting works only sometimes.**
Check the expansion board's power switch first: with it off the Nano still runs from USB
and the camera still answers, but the card is unpowered. Then check that the card is
**FAT32** and fully seated. The lessons mount at a low clock first and retry, because the
card on this board is happy at 400 kHz and not at higher speeds.

**A saved photo is much smaller than expected.**
The GC2145 gives 640 x 480 YUV422, which the lessons convert to 320 x 240 RGB565 before
encoding, so the file is a 320 x 240 JPEG. A dark or plain scene compresses very well, and
a few kilobytes is normal for it.

Board package and libraries
---------------------------

**Which board package should I install?**
The **Arduino ESP32 Boards** package (``arduino:esp32``, version 2.0.18) with the board
**Arduino Nano ESP32**. Keep **Tools → Pin Numbering → By Arduino pin**, because the
lessons use Arduino pin numbers.

**Which libraries are needed?**
One: **SunFounder Nano ESP32 Extension**, which brings the display libraries and ``esp_new_jpeg``
with it — :doc:`/get_start/libraries` covers it. Anything else is only needed when a lesson's Setup
section names it.

**I am preparing a classroom. Which libraries does the whole course use?**
Install the extension library first, then these; together they take a minute in the Library Manager.
This is the set the course uses today — a lesson's own Setup section is always the authority.

.. list-table::
    :widths: 40 60
    :header-rows: 1

    *   - Library
        - What it gives you
    *   - **esp_new_jpeg** (Espressif Systems)
        - Decoding and encoding JPEG images, for a camera that has no JPEG output of its own. It
          arrives with the extension library.
    *   - **Adafruit GFX Library** with **Adafruit ST7735 and ST7789 Library**
        - Drawing primitives and the display driver: text, shapes, bitmaps, colours. **Adafruit BusIO**
          comes as their dependency.
    *   - **ArduinoJson**
        - Reading and writing JSON, for any service that answers with structured text.
    *   - **PubSubClient**
        - An MQTT client: connect to a broker, publish a reading, subscribe to a topic.
    *   - **UniversalTelegramBot**
        - A Telegram bot client, with the message types and the polling that a bot needs.
    *   - **DHT sensor library**
        - The DHT11 and DHT22 temperature and humidity sensors.
    *   - **ArduinoBLE**
        - Bluetooth Low Energy, in the peripheral and in the central role.

**Two boards have the same name in the Board menu.**
That is the same hardware offered by two packages. Choose the one under **Arduino ESP32
Boards**, which is the package the course uses.
