.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

Software Setup
==============

The course uses the **Arduino IDE 2.x** with the Arduino board package for the
ESP32 family. Everything below is a one-time setup; after it, the lessons are
open, Verify and Upload.

Install the board package
-------------------------

The course uses the **Arduino-branded ESP32 package**, because that is the package a
Nano ESP32 owner already has. Two things must be installed, in this order.

#. Open **Tools → Board → Boards Manager**.
#. Search for **Arduino ESP32 Boards** (published by *Arduino*) and install it.
   This package contains the board definition for the **Arduino Nano ESP32** and needs
   no extra boards-manager URL. Version **2.0.18** is what the lessons are tested on.
#. Select the board: **Tools → Board → Arduino ESP32 Boards → Arduino Nano ESP32**.
#. Set **Tools → Pin Numbering → By Arduino pin**. The lessons use Arduino pin numbers,
   so this must stay on the default.
#. Set **Tools → USB CDC On Boot → Enabled**. The Nano ESP32 sends its serial output
   over USB, and the Serial Monitor stays empty without it.
#. Plug the board in and pick the port under **Tools → Port**.

Install the JPEG library
------------------------

The camera chapter needs one library that the board package does not carry: the
Espressif JPEG codec, which both decodes the preview and encodes a photo taken with
the GC2145 sensor.

#. Open **Tools → Manage Libraries**.
#. Search for **esp_new_jpeg** (published by *Espressif Systems*) and install it.
   The library is in the Library Manager: search for **esp_new_jpeg** (published by
   *Espressif Systems*), and install the latest version.
   The Library Manager entry looks like this - install the latest version, not a fixed one:

.. image:: /get_start/img/lib_esp_new_jpeg.png
   :width: 80%
   :alt: The esp_new_jpeg entry in the Arduino Library Manager

#. Nothing else is needed for the camera: ``esp32-camera``, the SDMMC and FAT support,
   ``WiFi``, ``time`` and the Bluetooth stack all come with the board package.

**Other libraries, only when a chapter needs one.** The Library Manager also has
**ArduinoJson** for the later chapters that parse a structured reply, and
**Adafruit GFX Library** with **Adafruit ST7735 and ST7789 Library** for the display. Each
lesson that needs one says so in its Setup section - install nothing "just in case".
**The camera is handled by the lesson code.** ``camera_setup.h`` in each camera lesson
takes care of the sensor: it converts the frame to RGB565 for the screen and encodes it
to JPEG for the card. You do not configure anything about the camera.

**Add only the Adafruit libraries the lessons name**: **Adafruit GFX Library**,
**Adafruit ST7735 and ST7789 Library** (the display), **DHT sensor library** (the
temperature lessons) and **PubSubClient** (the MQTT lessons).

Install the libraries
---------------------

Open **Tools → Manage Libraries** and install:

.. list-table::
   :widths: 38 62
   :header-rows: 1

   * - Library
     - Used for
   * - **Adafruit GFX Library**, together with **Adafruit ILI9341** or
       **Adafruit ST7735 and ST7789 Library**
     - The TFT display lessons. Which driver runs is chosen in the sketch and its
       pins are constructor arguments, so no library file has to be edited -
       unlike TFT_eSPI, whose pins live in a library header. The display libraries
       pull in Adafruit BusIO as a dependency.
   * - **ArduinoJson**
     - The Wi-Fi, cloud, Telegram and AI lessons, which parse JSON replies.
   * - **PubSubClient**
     - The MQTT lessons.
   * - **UniversalTelegramBot**
     - The Telegram lessons.
   * - **ArduinoBLE**
     - The Bluetooth lesson.

Arduino installs library dependencies along with each library, so there is
nothing else to fetch by hand.

Version notes
-------------

**The display lessons use the Adafruit libraries, not Arduino_GFX.** Arduino_GFX
cannot build for the Arduino ESP32 Boards package, whichever version is installed:

* **1.6.2 and newer** include ``esp32-hal-periman.h``, a header that only exists
  from ESP32 core 3.0 on, while that package ships core 2.0.18. The build stops
  with ``fatal error: esp32-hal-periman.h: No such file or directory``.
* **1.6.1 and older** declare ``pinMode``, ``digitalWrite`` and ``digitalRead`` as
  member functions. The Nano ESP32 core redefines those three names as macros, so
  the declarations expand into invalid code and the build stops with
  ``error: 'digitalPinToGPIONumber' is not a type``.

Both messages were seen on real builds of the display lesson, and both are
reproducible. The Adafruit libraries call those functions instead of declaring
them, so the macros stay harmless there.

* Keep the board package at the version a chapter was tested with. A lesson that
  compiles today can stop compiling after an unrelated update.
* The display sketches ship with a ``sketch.yaml`` next to them, which pins the
  core and the library versions for ``arduino-cli``. The Arduino IDE ignores that
  file and uses the board selected in its menus.

Check the setup
---------------

Open the first display sketch, press **Verify**, then **Upload**, and open the
Serial Monitor at **115200 baud**. A working setup prints the panel size and the
free heap, and the panel itself shows a title, a frame and a moving bar.
Uploading
---------

**Switch the expansion board off before every upload.** With the expansion board on, the
camera, the card slot, the panel and its backlight draw from the same USB 5 V rail as the
Nano ESP32, and the current spike during an upload breaks the USB link - the IDE then
reports ``LIBUSB_ERROR_PIPE`` or ``uploading error: exit status 74``. That message means
"the cable dropped", not "the code is wrong".

The order that works, every time:

#. Switch the expansion board **off**.
#. Upload the sketch.
#. Press **RESET** on the board.
#. Switch the expansion board **on** again.
   the card and the display come alive at that moment.
