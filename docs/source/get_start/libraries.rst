.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

Libraries
=========

The board package already contains almost everything: Wi-Fi, Bluetooth, the camera driver, SDMMC,
FAT and the time functions all come with it. One library goes on top — the board support for the
expansion board — and that is the only one to install before the display and the camera come into
play.

Install nothing "just in case". Every lesson that needs a library says so in its own Setup section,
and that sentence is the only place that decides a library is needed.

The extension library
---------------------

**SunFounder Nano ESP32 Extension** is the board support for the expansion board: one object that
starts the display, the camera and the microSD slot with three ``begin()`` calls. It carries the pin
map, the timings and the panel settings of the board, so a sketch never repeats them.

.. code-block:: cpp

   #include <SunFounder_NanoESP32_Extension.h>

   SNE_Ext ext;

   void setup() {
     ext.display.begin();     // portrait; ext.display.begin(1) gives landscape 320x240
     ext.camera.begin();      // 640x480
     ext.sd.begin();          // microSD, SDMMC 1-bit
     ext.display.print("Hello SunFounder");
   }

``ext.display`` **is** an ``Adafruit_ST7789``, so every Adafruit GFX call works on it, and the library
adds ``drawFrame()`` for a camera frame, ``drawJpeg()`` and ``drawJpegFit()`` for a photo, and
``drawRgb565()`` for a buffer of your own.

#. Open **Tools > Manage Libraries**.
#. Search for **SunFounder Nano ESP32 Extension** and click **Install**.
#. When the IDE offers to install the dependencies as well, accept. The library declares
   **Adafruit GFX Library**, **Adafruit ST7735 and ST7789 Library** and **esp_new_jpeg**, so all four
   arrive in one install.

.. figure:: img/lib_sunfounder_extension.png
   :align: center
   :alt: The SunFounder Nano ESP32 Extension entry in the Arduino Library Manager

   One entry in the Library Manager, with the version beside the **INSTALL** button. The three
   libraries it depends on are installed with it.

If your Library Manager does not list it, download
``https://github.com/sunfounder/arduino-nano-esp32-extension`` as a ZIP and use
**Sketch > Include Library > Add .ZIP Library**.

Its examples appear under **File > Examples > SunFounder Nano ESP32 Extension**. Run ``07_SelfTest``
if you want to know that the board works before you start the course.

Version notes
-------------

**Use the Adafruit display libraries, not Arduino_GFX.** Arduino_GFX cannot build for this board
package: versions 1.6.2 and newer include a header that only exists from ESP32 core 3.0 on, and
versions up to 1.6.1 declare functions that this core redefines as macros. Both failures were seen on
real builds of the display lessons.

**Keep the board package at 2.0.18.** A sketch that compiles today can stop compiling after an
unrelated update. The display sketches also ship a ``sketch.yaml`` next to them, which pins the core
and library versions for ``arduino-cli``; the Arduino IDE ignores that file and uses the board
selected in its menus.
