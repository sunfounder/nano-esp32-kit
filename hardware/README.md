# Nano ESP32 Camera Extension — hardware reference

Reference record of the **actual prototype expansion board** of this kit, as
photographed by the project owner on **2026-10-12**. This is the authoritative
source for pin naming; the concept renders in the product plan document are not.

| File | What it is |
| ---- | ---------- |
| `nano-esp32-camera-extension_photo.jpg` | the photo, unmodified |
| `terminals_labels_zoom.png` | the two terminal blocks, rotated and cropped so the silkscreen can be read |
| `battery_connector_u6_zoom.png` | the U6 battery connector, zoomed 7x to count the contacts |
| `fritzing/` | a Fritzing part of the board, for drawing the lesson wiring diagrams |

## Board identity

* Silkscreen title: `Nano ESP32 Camera Extension`
  * The board is printed as **"Extention"** (missing the "s") — a silkscreen typo
    to fix in the next revision.
* Carrier for the Arduino Nano ESP32, which plugs into the two rows of female
  headers in the middle of the board.
* The camera and the micro SD slot are on board, as in the product plan.

## Screw terminal blocks — pin map

Each side carries a **3.5 mm** screw terminal block with 14 positions (see the
correction about the pitch further down), labelled with **Arduino Nano ESP32 pin
names** (`D0`-`D13`, `A0`-`A7`, plus `B0`/`B1`).

### J3 — left block (top of the board to the bottom)

| 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| D1 | D0 | D2 | D3 | D4 | D5 | D6 | D7 | D8 | D9 | D10 | D11 | D12 | GND |

### J4 — right block (bottom of the board to the top)

| 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| GND | 5V | 3V3 | D13 | B0 | A0 | A1 | A2 | A3 | A4 | A5 | A6 | A7 | B1 |

Taken together, the two blocks break out **every** Nano ESP32 GPIO of the Nano
form factor: `D0`-`D13`, `A0`-`A7`, `B0`, `B1`, plus `3V3`, `5V` and `GND`.

`B0` and `B1` are the two strapping pins of the module (BOOT0 = GPIO46,
BOOT1 = GPIO0). Avoid using them as inputs in lessons where the boot behaviour
matters.

## Inner headers

The two rows of female headers that carry the Nano ESP32 (J2 on the left,
J5 on the right) repeat the `D`/`A`/`B` labels and additionally expose the
camera / display signals of the reference design:

* left row, above the `D` pins: `TX0`, `RX0`, `SDA`, `SCL`, `VSYNC`, `HREF`,
  `Y9`, `XCLK`, `Y8`, `Y7`, `PCLK`, `Y6`, `Y2`
* right row: `BOOT`, `Y5`, `Y3`, `Y4`, `MOSI`, `SCLK`, `MISO`, `SD_SS`

## On-board features seen in the photo

* `CAMERA` — 24-pin FPC connector (J6), camera module marked
  `DZ176-OV3660-V1.0` (matches BOM item `A0001370`)
* `micro SD` — card slot
* USB-C connector plus a `BOOT` button (U7) on the left edge of the expansion
  board, in addition to the Nano ESP32's own USB-C and buttons
* power switch, `PWR` LED (D1) and `CHG` LED (D3)
* battery connector U6 — **2 pins**, PH2.0 (`battery_connector_u6_zoom.png`)

## Corrections to earlier records

**1. The GPIO terminal silkscreen in the product plan document is obsolete.**
The two concept renders in
`Arduino_Nano_ESP32_AI_IoT_Learning_Kit_Plan_with_Product_Images.docx` show the
terminals of the older ESP32-WROOM reference board:

* Figure 1: `3V3 GND IO13 IO14 IO27 IO26 IO25 TI32 RX0 SCL SDA 5V`
  (rendered as `TI32`, and `TX0` is missing)
* Figure 2: `3V3 GND IO13 IO14 IO27 IO26 IO25 IO32 TX0 RX0 SCL SDA 5V`

The real board uses the Nano ESP32 names listed above, and callouts in both
renders are annotated "(Same as reference)", which is consistent with the board
having been derived from an existing ESP32 camera expansion board (BOM item
`ST0222 / O3101V12 / ESP32摄像头扩展板`). Those renders should be redrawn before
they are used in the documentation.

**2. Battery connector — verified as 2-pin.** The first pass of this record read
U6 as a 3-pin connector; that was wrong. U6 is a **2-pin PH2.0** connector, which
matches BOM item `A0001381` (`SFB10001S1C` with a PH2.0-**2P** wire). Confirmed
by the project owner and re-checked on the photo
(`battery_connector_u6_zoom.png`): two contacts with the centre locating rib
between them, not a third contact.

**3. Board outline — 65 × 68 mm.** Measuring the photo gave about 66 × 63 mm, but
that value carries the perspective error of a hand-held camera. A better source was
found in the Fritzing library of this project: the part
`ESP32-Camera-Extensiton_3a29940cd4828a41ef4168f05be802ff_4.fzp`, the WROOM based
board of the same family, has a breadboard SVG of exactly
2.5590551 in × 2.6771653 in = **65.0 × 68.0 mm**. The Fritzing part of the Nano board
in `fritzing/` uses that outline. The terminal pitch is **3.5 mm** (not 5.08 mm):
14 positions measure 49.1 mm on the photo, and a 3.5 mm block is 8.4 mm wide, which
is exactly what the photo shows.

**4. Where the user connects.** Per side the board carries four rows of contacts. A
cross-section of the photo shows the order from the board edge inwards:

```
screw terminal  ->  header row printed with D / A / B pin names  ->  header row printed
with display and camera signals (VSYNC, HREF, XCLK, SD_SS, ...)  ->  Nano ESP32
```

The **header row with the pin names is the primary connection point** used by the
students, not the screw terminal. The two rows have different pitches: the header row
is a 2.54 mm row (14 pins, about 35.6 mm), the screw terminal is a 3.5 mm block
(14 positions, 49.1 mm), and both are centred vertically.

## Drawing the lesson wiring diagrams

`fritzing/Nano ESP32 Camera Extension.fzpz` is a Fritzing part of this board with the
Nano already mounted on it. It has 56 connectors: for every signal one pin on the
**header row** (where the jumper wires are plugged in) and one on the **screw
terminal**, tied together by a bus. Import it with **File > Open** in Fritzing and
confirm that it should be stored in *My Parts*; see `fritzing/README.md` for details,
including what is modelled and what is decoration only.

## What the example code assumes

See `../docs/source/_code/README.md`. In short:

* digital outputs on `D2`-`D8`, analog inputs on `A0`-`A3`
* everything powered from the `3V3` rail; `5V` is available on J4 if a louder
  buzzer or a 5 V load is wanted
* pins kept free: `D0`/`D1` (UART), `D11`-`D13` (SPI, `D13` = LED_BUILTIN),
  `A4`/`A5` (I2C), `A6`/`A7` (`ADC2`, unusable while Wi-Fi is on)

All of those pins are present on J3/J4, so the chapter 1 examples can be wired
directly to the header rows without a breadboard for the simple LED/button
projects.

## Camera pin map - verified on hardware

Confirmed on **2026-10-21** with a working `esp_camera_init()` on the actual board
(`sensor id 0x3660`, QVGA JPEG frames). The pairing was read from the inner header
silkscreen, where each camera signal sits on the same row as a Nano ESP32 pin name,
and converted to the **GPIO number** that ESP-IDF expects.

| Camera signal | Header row shows | GPIO | note |
|---|---|---|---|
| XCLK | D7 | 10 | |
| SIOD (SCCB data) | D2 | 5 | |
| SIOC (SCCB clock) | D3 | 6 | |
| Y9 (D7) | D6 | 9 | |
| Y8 (D6) | D8 | 17 | |
| Y7 (D5) | D9 | 18 | |
| Y6 (D4) | D11 | 38 | |
| Y5 (D3) | A7 | 14 | |
| Y4 (D2) | A5 | 12 | |
| Y3 (D1) | A6 | 13 | |
| Y2 (D0) | D12 | 47 | |
| VSYNC | D4 | 7 | |
| HREF | D5 | 8 | |
| PCLK | D10 | 21 | |

PWDN and RESET are not broken out on the header; they are handled on the board, so
both stay ``-1`` in ``camera_config_t``.

**The trap that cost the most time:** the Nano ESP32 variant exposes two numberings.
Arduino pin names are remapped indexes, while ESP-IDF (and therefore ``esp_camera``)
needs the hardware GPIO. ``D10``, ``D11`` and ``D12`` differ between the two
(21/38/47 versus 10/11/12); using the wrong column keeps ``esp_camera_init()``
returning ``ESP_ERR_NOT_FOUND`` (0x0105) forever.

Verified working configuration: ``xclk_freq_hz`` 20 MHz, ``PIXFORMAT_JPEG``,
``FRAMESIZE_QVGA``, ``fb_count`` 1, on the Espressif core (``esp32:esp32:nano_nora``).

## micro SD slot - status: not working yet

Tested on **2026-10-21**. The card is a known-good **FAT32** card, fully seated, and
the vendor states the slot is **SPI**. Everything below still fails:

- ``SD_MMC.begin()``, 4-bit and 1-bit
- ``SD.begin(cs)`` with the default SPI bus, on 12 candidate chip-select pins
  (1, 2, 3, 4, 11, 15, 16, 39, 40, 41, 42, 48)
- ``SPI.begin(4, miso, mosi, cs)`` + ``SD.begin(cs, SPI, 1 MHz or 4 MHz)`` with
  MOSI/MISO in both orders, on CS pins A1, A0, D8 and D5

Note that GPIO 26..37 must never be touched: they belong to the SPI flash and PSRAM
on the ESP32-S3, and using GPIO 28 as a chip select reboots the board.

**Next step:** ask SunFounder for a working micro SD example for this board, or for
the schematic of the slot. Until that arrives, the storage lessons stay parked and
the camera lessons that only need Wi-Fi (live streaming, Telegram upload) are the
ones to run.

## Display, SD card and camera - verified 2026-10-21

All three peripherals were brought up on the real board. The authoritative example
is the vendor example set that ships with the expansion board (kept outside this repository); the table
below is what it confirms.

**Display on this prototype board: the controller is ILI9341.** The board the lessons
actually run on is the newer revision, with an **ST7789** and different pins - see
"CORRECTIONS" below, and ``../docs/source/_code/03_tft/common/panel.h`` for the configuration
that is proven.

| Signal | Board pin | GPIO |
|---|---|---|
| CS | D13 | 48 |
| DC | A0 | 1 |
| SCK | A3 | 4 |
| MOSI | A4 | 11 |
| RST | RC network (10k + 100nF) | - |
| BL | 3.3 V | - |

It is driven with ``Adafruit_ILI9341 tft(TFT_CS, TFT_DC, -1)``. Earlier work in
this repository assumed an ST7789 and fought mirroring and colour order for days;
with the right driver none of that is needed.

**micro SD card**

| Signal | Board pin | GPIO |
|---|---|---|
| CS | A1 | 2 |
| MISO | A2 | 3 |
| SCK | A3 | 4 |
| MOSI | A4 | 11 |

Rules that the experiments forced, one by one:

- use the **pin names** (``A1``..``A4``) in ``SPI.begin()``, not raw GPIO numbers;
  on the Arduino core a number is remapped again and lands on the wrong pin
- pass **A1 as the fourth argument** of ``SPI.begin()`` (the card's own CS)
- **400 kHz**; 4 MHz and 1 MHz both failed
- **mount once per power cycle**: repeated ``SD.begin()`` corrupts the card state
- **mount the card before starting the camera**; the other order fails
- a JPEG frame lives in PSRAM, so copy it into internal RAM before writing
- **CORRECTION (same day).** An earlier version of this file claimed that a

**Camera**

Pins and order are in the "Camera pin map" section above. ``esp_camera_init()``
must run **after** the card is mounted, and ``esp_camera`` wants hardware GPIO
numbers, not pin names.

## CORRECTIONS to the section above (read this first)

The board used for this project is **O1107V10-B1** with the **ST0367 / O1312V10-B1
screen**. Two facts in the section above were measured on a different prototype and
do not apply:

**1. The card interface also depends on the revision.** On the board in hand the card
is on **SPI** (see ``nano_esp32_sd_test``: ``SPI.begin(A3, A2, A4, A1)`` then
``SD.begin(A1, SPI, 4000000)``, and the vendor notes that 4 MHz works while a lower
clock is needed when the mount fails). On the newer ``O1107V10-B1`` board the card is
**SDMMC 1-bit** (CLK = A3 = GPIO4, CMD = A4 = GPIO11, D0 = A2 = GPIO3) and is mounted
with ``esp_vfs_fat_sdmmc_mount`` and written with ``fopen``/``fwrite``.

| Signal | Board pin | GPIO |
|---|---|---|
| CLK | A3 | 4 |
| CMD | A4 | 11 |
| D0 | A2 | 3 |
| DAT3 | not connected (47k pull-up to 3V3) | - |

Mount it with ``esp_vfs_fat_sdmmc_mount("/sdcard", &host, &slot, &mc, &card)``, using
``SDMMC_HOST_FLAG_1BIT`` and ``slot.clk = 4, slot.cmd = 11, slot.d0 = 3, width = 1``.
Write files with ``fopen`` / ``fwrite`` / ``fclose``, not with ``SD.open``. All the
SPI recipes above (400 kHz, "mount once", the 4095-byte stall) were symptoms of
driving an SDMMC card through the SPI layer. Ignore them.

**2. The display controller depends on the board revision.** The board in hand uses
**ILI9341**; a newer revision (``O1107V10-B1`` with the ``ST0367`` screen) uses
ST7789. Do not copy one pin table onto the other revision.

*ILI9341 board (the one in hand):* CS = D13, DC = A0, SCK = **A3**, MOSI = **A4**,
RST = RC network (10k + 100nF, so ``-1`` in code), backlight = 3.3 V. Driven with
``Adafruit_ILI9341 tft(TFT_CS, TFT_DC, -1)``; this is the configuration described
above and proven by ``NanoESP32-扩展板-测试例程/nano_esp32_final_test``.

*ST7789 board (newer revision):* CS = D13 (Arduino pin 13), DC = A0 (17),
SCK = A1 (18), MOSI = B0 (14), RST not connected (``-1``); 10 MHz, ``setRotation(1)``
and ``MADCTL = 0xE8`` (landscape, RGB order).

| Signal | Board pin | Code value |
|---|---|---|
| CS | D13 | 13 (Arduino pin) |
| DC | A0 | 17 (Arduino pin) |
| SCK | A1 | 18 (Arduino pin) |
| MOSI | B0 | 14 (Arduino pin) |
| RST | not connected | -1 (soft reset) |

Driven with the Adafruit ST7789 library at 10 MHz, ``setRotation(1)`` and
``MADCTL = 0xE8`` (landscape, RGB order). That one register value explains the mirroring
and the swapped colours that this repository fought with for days.

**3. The numbering rule.**

> The display and the buttons use **Arduino pin numbers** (13, 17, 18, 14, 15); the
> camera and the SD card use **hardware GPIO numbers**. Never mix the two: A1 is
> Arduino pin 18, while GPIO18 is the camera's D5.

The authoritative source is the vendor example set SunFounder ships with the expansion board (kept outside this repository).

## The power switch (this cost half a day)

The expansion board has its own **power switch** next to the battery connector. With
it **off** the Nano ESP32 still runs from USB, the camera still answers on I2C, and
the firmware looks healthy - but the micro SD card is unpowered. The result is a
maddening set of symptoms, all of which were observed here before the switch was
found:

- ``esp_vfs_fat_sdmmc_mount()`` returns ``ESP_ERR_TIMEOUT`` at every clock rate
- an occasional mount succeeds, then the next write stalls at byte 4095
- the second file of a session cannot be created
- a camera frame is captured fine, because the camera is fed from the module

**Rule: switch the expansion board on before debugging anything about the card.**
Confirmed by the project owner on 2026-10-21, after which the time-lapse example
wrote four JPEGs without a single retry.

## Components confirmed in the kit

* **Joystick module `ST0001`** with its cap — two analog axes plus a push button, so the
  joystick menu lesson in this chapter has the part it needs.

## Panel lessons verified (2026-10-21)

The chapter 2 sketches `01`, `02`, `03` and `08` were each flashed and checked on the
board: three colours and four corner labels, a colour ladder with circles, the five text
sizes with a right-aligned ``Measured``, and the reaction game's four states. With those
four working, the remaining six lessons use the same header and the same API calls.

Two things were learned the hard way while getting there.

**Pin macros are not portable.** ``A0`` is GPIO 1 on the ``esp32:esp32`` core and pin 17
on the ``arduino`` core; ``B0`` is 46 in one and 14 in the other. Writing
``#define TFT_DC A0`` therefore silently moved the panel's data/command line and the
screen kept the previous frame. The panel pins are fixed numbers now:
**CS 13, DC 17, SCK 18, MOSI 14**, with the silkscreen name in the comment.

**A screen that keeps the previous picture, or goes white, is usually a board that has
not restarted.** The panel holds its last frame until a sketch re-initialises it, so the
fix order is: press RESET, then power-cycle (unplug USB, switch the expansion board off
and on again), and only then suspect the code.

## Board package requirement

Everything in this repository is built with **``esp32:esp32`` (Espressif) 3.3.12 or
newer** and the board **Arduino Nano ESP32** from that package. The Arduino-branded
``arduino:esp32`` 2.0.18 cannot drive the camera on this expansion board: its
``esp32-camera`` has no driver for the sensor and returns ``ESP_ERR_NOT_SUPPORTED``,
and because the driver is compiled into the core, installing a library does not help.
The 3.x package also ships ``esp_jpeg``, so no JPEG library needs to be installed.

## Uploading: switch the expansion board OFF first

``LIBUSB_ERROR_PIPE`` / ``uploading error: exit status 74`` is not a code problem and not
a broken board. With the expansion board switched **on**, the camera, the card slot, the
panel and its backlight all draw from the same USB 5 V rail, and the current spike during
a DFU upload drops the USB link. The upload then dies in the middle of the transfer.

**The working order, confirmed on the bench:**



2. Upload the sketch.
3. Press **RESET**.
4. Switch the expansion board **on** again - the sketch is already running, and the
   camera, card and panel come alive.

``dfu-util`` fails the same way for the same reason; turning the switch off fixes that
too. If an upload still fails with the switch off, close the Arduino IDE (it holds the
DFU device) and check the cable and port.

## Analog inputs — the authoritative table

`A0` .. `A7` are the eight analog pins. Their **Arduino numbers are not GPIO numbers**; the
mapping lives in the board package:

`packages/arduino/hardware/esp32/2.0.18-arduino.5/variants/arduino_nano_nora/io_pin_remap.cpp`
(`TO_GPIO_NUMBER[]`).

| Arduino | pin | real GPIO | ESP32-S3 ADC | usable with Wi-Fi on |
|---------|-----|-----------|--------------|----------------------|
| `A0` | 17 | GPIO 1  | ADC1_CH0 | yes |
| `A1` | 18 | GPIO 2  | ADC1_CH1 | yes |
| `A2` | 19 | GPIO 3  | ADC1_CH2 | yes |
| `A3` | 20 | GPIO 4  | ADC1_CH3 | yes |
| `A4` | 21 | GPIO 11 | ADC2_CH0 | **no** |
| `A5` | 22 | GPIO 12 | ADC2_CH1 | **no** |
| `A6` | 23 | GPIO 13 | ADC2_CH2 | **no** |
| `A7` | 24 | GPIO 14 | ADC2_CH3 | **no** |

Rules that follow from it:

- **ADC1 is GPIO 1-10, ADC2 is GPIO 11-20, and ADC2 cannot be used while Wi-Fi is on.** So a
  sketch that connects to Wi-Fi may only read `A0` .. `A3`.
- The TFT panel occupies `A0` and `A1` from the display chapter on, so a sensor that must keep
  working once Wi-Fi appears has only **`A2` and `A3`** left.
- `A4` and `A5` are also the I2C pins (`SDA`/`SCL`), so an I2C device takes them out of the
  analog pool as well.
- `A0` is used in chapter 6 with **no Wi-Fi and no panel**, which is why that chapter can use it
  freely - see the note in its first lesson.