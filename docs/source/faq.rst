.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

FAQ
===

Uploading
---------

**The upload fails with ``LIBUSB_ERROR_PIPE`` or ``uploading error: exit status 74``.**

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
Set **Tools → USB CDC On Boot → Enabled**. The Nano ESP32 sends its serial output over
USB, and with that option off the port exists but stays silent.

Camera and card
---------------

**The camera reports ``ESP_ERR_NOT_SUPPORTED``.**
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
``esp_new_jpeg`` (Espressif Systems) from the Library Manager - search for it by name - plus the Adafruit display
libraries named in each lesson. ``esp32-camera``, SDMMC, FAT, ``WiFi``, ``time`` and the
Bluetooth stack already come with the board package.

**Two boards have the same name in the Board menu.**
That is the same hardware offered by two packages. Choose the one under **Arduino ESP32
Boards**, which is the package the course uses.
