# Nano ESP32 Camera Extension — hardware reference

The board this kit ships: silkscreen `Nano ESP32 Extension`, revision **01107V10-B1**, for the
Arduino Nano ESP32 (ABX00083). Two photos of it live in this folder; the prototype board of
October 2026 is a different PCB and is recorded at the end of this file.

**The board support library is the authority** for every number on this page:
`SunFounder_NanoESP32_Extension`, `src/SunFounder_NanoESP32_Extension.h`. It beats this file,
any photo and any older pin table. What this file adds is what the library does not say: how the
rows are ordered, what the silkscreen prints, and which mistakes cost time.

| File | What it is |
| ---- | ---------- |
| `expansion_board_top_photo.jpg` | the board from above with the camera plugged in and no panel: every connector and the four header rows; source of `docs/source/img/expansion_board_photo.jpg` |
| `nano_esp32_top_photo.jpg` | the bare Nano ESP32 from above, the pin names a sketch writes; source of `docs/source/img/nano_esp32_top.jpg` |
| `panel_mounted_photo.jpg` | the same board with the display mounted and the camera off; source of `docs/source/img/panel_mounting.jpg` |
| `nano-esp32-camera-extension_photo.jpg`, `terminals_labels_zoom.png`, `battery_connector_u6_zoom.png` | the October prototype and the zoomed evidence read off it - **private**, in `_publish/dev-only/hardware/` |
| `fritzing/` | the Fritzing part and the scripts that generate it - **private**, in `_publish/dev-only/hardware/fritzing/` |

## What the board carries

From the edge inwards, on each side, **four rows**:

```text
14-position screw terminal (3.5 mm)
  -> 14-pin header row, printed with the D / A / B pin names
  -> 14-pin header row, printed with the module signals
  -> the Nano ESP32's own row
```

The row with the pin names is where the reader plugs jumpers in, and the screw terminal below it
is the same net pin by pin. Beyond that the board carries a QWIIC socket (SH1.0, 4-pin), a 24-pin
camera FFC, a micro SD slot, a USB-C socket labelled **USB SERIAL**, a battery connector (PH2.0,
2-pin), a power switch, and the **BOOT** and **RST** buttons.

Mechanical: the product spec sheet says **72.1 × 64.1 × 1.6 mm** with four M3 holes; the photo
does not have that aspect (at the 3.5 mm terminal pitch its visible board measures about
69 × 81 mm). The Fritzing drawing is **66 × 70 mm** because it has to look like the board and
place the pins on their real pitch, not to reproduce the outline to the millimetre.

## Screw terminal blocks — pin map

Each side carries a **3.5 mm** terminal block with 14 positions, labelled with Arduino pin names.
Measured on the photo: 14 positions span 49.1 mm, and a 3.5 mm block is 8.4 mm wide.

### J3 — left block, top of the board to the bottom

| 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| D1 | D0 | D2 | D3 | D4 | D5 | D6 | D7 | D8 | D9 | D10 | D11 | D12 | GND |

### J4 — right block, bottom of the board to the top

| 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| GND | 5V | 3V3 | D13 | B0 | A0 | A1 | A2 | A3 | A4 | A5 | A6 | A7 | B1 |

Together the two blocks break out every pin of the Nano form factor: `D0`-`D13`, `A0`-`A7`,
`B0`, `B1`, `3V3`, `5V` and `GND`.

`B0` and `B1` are strapping pins (BOOT0 = GPIO46, BOOT1 = GPIO0), so a lesson should not use them
as inputs where the boot behaviour matters.

## Inner header rows — what the silkscreen prints

These rows repeat the same 14 pins as the row beside them, and each pin is also labelled with the
module signal that shares it. Left row, top to bottom:

| Pin | D1 | D0 | D2 | D3 | D4 | D5 | D6 | D7 | D8 | D9 | D10 | D11 | D12 | GND |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| also | TX0 | RX0 | SDA | SCL | VSYNC | HREF | Y9 | XCLK | Y8 | Y7 | PCLK | Y6 | Y2 | - |

Right row, top to bottom:

| Pin | B1 | A7 | A6 | A5 | A4 | A3 | A2 | A1 | A0 | B0 | D13 | 3V3 | 5V | GND |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| also | BOOT | Y5 | Y3 | Y4 | SD_CMD | SD_SCK | SD_D0 | - | - | - | - | - | - | - |

The October prototype printed `MOSI SCLK MISO SD_SS` there instead. The shipping board prints the
SDMMC names, which is why the library has `SNE_SD_CMD`, `SNE_SD_CLK`, `SNE_SD_D0` and no SPI card
path at all.

## Camera pin map — verified on hardware

Confirmed with a working `esp_camera_init()`. The pairing was read from the inner header
silkscreen, where each camera signal sits on the same row as a Nano ESP32 pin name, and converted
to the **GPIO number** that ESP-IDF expects.

| Camera signal | Header row shows | GPIO | note |
|---|---|---|---|
| XCLK | D7 | 10 | |
| SIOD (SCCB data) | D2 | 5 | also the QWIIC `SDA` |
| SIOC (SCCB clock) | D3 | 6 | also the QWIIC `SCL` |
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

PWDN and RESET are not broken out on the header; they are handled on the board, so both stay
`-1` in `camera_config_t`.

**The trap that cost the most time:** the Nano ESP32 variant exposes two numberings. Arduino pin
names are remapped indexes, while ESP-IDF (and therefore `esp_camera`) needs the hardware GPIO.
`D10`, `D11` and `D12` differ between the two (21/38/47 versus 10/11/12); using the wrong column
keeps `esp_camera_init()` returning `ESP_ERR_NOT_FOUND` (0x0105) forever.

Also: **GPIO 26 to 37 must never be touched** - they belong to the SPI flash and PSRAM on the
ESP32-S3, and using GPIO 28 as a chip select reboots the board.

## Display and card — what the library sets up

Display: **ST7789, 240 × 320**, on its own SPI instance. Pins in Arduino numbers:
**CS 13 (`D13`), DC 17 (`A0`), SCK 18 (`A1`), MOSI 14 (`B0`)**, and **no reset pin** - the board
resets the panel through an RC network, so the constructor gets `-1`. Orientation, colour order
and clock live in the library header; a page never repeats them.

Card: **SDMMC in one-bit mode**, not SPI.

| Signal | Board pin | GPIO |
|---|---|---|
| CLK | A3 | 4 |
| CMD | A4 | 11 |
| D0 | A2 | 3 |
| DAT3 | not connected (47k pull-up to 3V3) | - |

Mount with `esp_vfs_fat_sdmmc_mount()`, `SDMMC_HOST_FLAG_1BIT`,
`slot.clk = 4, slot.cmd = 11, slot.d0 = 3, width = 1`, and write with `fopen` / `fwrite`. The SPI
recipes that appear in the history below were symptoms of driving an SDMMC card through the SPI
layer.

## The numbering rule

> The display and the buttons use **Arduino pin numbers** (13, 17, 18, 14, 15); the camera and
> the card use **hardware GPIO numbers**. Never mix the two: `A1` is Arduino pin 18, while GPIO18
> is the camera's D5.

Pin macros are not portable between cores either: `A0` is GPIO 1 on `esp32:esp32` and pin 17 on
`arduino`, `B0` is 46 in one and 14 in the other. A `#define TFT_DC A0` therefore silently moved
the panel's data/command line and the screen kept its previous frame. The library uses fixed
numbers with the silkscreen name in a comment.

## Analog inputs

`A0` .. `A7` are the eight analog pins. Their **Arduino numbers are not GPIO numbers**; the
mapping lives in the board package, in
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
  sketch that connects to Wi-Fi may only read `A0` .. `A3` - and of those, the display takes `A0`
  and `A1` from the display chapter on, and the card takes `A2` to `A4`.
- `A4` and `A5` are also the I2C pins (`SDA`/`SCL` on the QWIIC socket), so an I2C device takes
  them out of the analog pool too.
- The full picture of who owns what, and which analog pins stay free in each combination, is the
  table on the expansion board page in the docs, not in this file.

## Power and uploading

The board runs from USB-C or from a 3.7 V cell on the PH2.0 connector, which the USB-C socket
charges. The Nano's own cable powers the board as well, so a lesson runs on one cable.

The **power switch** decides what the modules get, and it cost half a day:

- switched **off**, the Nano still runs from USB, the camera still answers - but the micro SD
  card and the panel are unpowered. `esp_vfs_fat_sdmmc_mount()` then returns `ESP_ERR_TIMEOUT` at
  every clock rate, an occasional mount succeeds and the next write stalls at byte 4095, and the
  second file of a session cannot be created.
- it must be **off while a sketch is uploaded**: with it on, the camera, card, panel and its
  backlight draw from the same USB 5 V rail and the DFU transfer dies with `LIBUSB_ERROR_PIPE`
  (exit 74). `dfu-util` fails the same way, for the same reason.

The order that works every time:

1. Switch the expansion board **off**.
2. Upload the sketch - through the **Nano's own USB-C socket**, see below.
3. Press **RESET**.
4. Switch the expansion board **on** again: the panel, the card and the camera need the power.

**Uploads do not go through the board's USB-C.** The product spec sheet lists that socket as
"power, charging and program download", and this record assumed all three. Bench test: the
Arduino IDE cannot flash through it - it only ever sees the Nano. The socket, labelled
**USB SERIAL**, is the power input and charges the battery.

## Board package

Everything here is built with the **Arduino-branded `arduino:esp32` package, 2.0.18**, because
that is what a Nano ESP32 owner already has. It does contain a `gc2145` driver inside its prebuilt
`libesp32-camera.a`, so the camera of the shipping board works there too - the trap is the pixel
format, not the driver. The reader installs `SunFounder_NanoESP32_Extension`, which pulls
`esp_new_jpeg`, Adafruit GFX and the Adafruit ST7789 library with it.

An earlier version of this file claimed the package had to be `esp32:esp32` 3.3.12 or newer
because 2.0.18 "cannot drive the camera". That was wrong: the failure it saw was a GC2145 asked
for JPEG, and the fix is the YUV422 fallback, not a different core.

## What was verified on the board

- `esp_camera_init()` with the pin map above, QVGA JPEG frames.
- The card mounting over SDMMC 1-bit and a time-lapse writing four JPEGs without a retry.
- Panel lessons 01, 02, 03 and 08 of the display chapter flashed and checked: three colours and
  four corner labels, the colour ladder with circles, the five text sizes with a right-aligned
  measure, and the reaction game's four states.
- The chapter 1 examples can be wired straight to the header rows; no breadboard is needed for
  the simple LED and button projects.

Two lessons from that work are worth keeping:

- **A screen that keeps its previous picture, or goes white, is usually a board that has not
  restarted.** The panel holds its last frame until a sketch re-initialises it. Press RESET, then
  power-cycle, and only then suspect the code.
- **A wrong or stale picture usually means the same thing** - so ask for a RESET before reading
  the code.

## Components confirmed in the kit

* **Joystick module `ST0001`** with its cap - two analog axes plus a push button, which is what
  the joystick menu lesson needs.

## Drawing the lesson wiring diagrams

`_publish/dev-only/hardware/fritzing/Nano ESP32 Camera Extension.fzpz` is a Fritzing part of this
board with the Nano already in place. It has 84 connectors: for every signal one pin on the outer
header row (where the reader plugs jumpers in), one on the inner row beside it and one on the
screw terminal, all three tied to one bus. The outline is 66 × 70 mm, drawn from the photo, with
the rows on their real 2.54 mm and 3.5 mm pitches.

`generate_part.py` builds the part, `render_previews.py` screenshots both SVG views with headless
Chrome into `preview_breadboard.png` and `preview_schematic.png`, and `install_part.py` copies the
five files into Fritzing's user parts folder (`Documents\Fritzing\parts\user` plus
`parts\svg\user\<view>\`) and backs up what it replaces. The module id is stable, so the
`wiring_*.fzz` diagrams in that folder keep working; a part already imported into *My Parts*
keeps the old drawing until it is deleted there and imported again.

## History — the October 2026 prototype board

A different PCB, photographed on 2026-10-12 and called `Nano ESP32 Camera Extention` on its own
silkscreen (missing the "s"; the shipping board prints it correctly). The photo and the zoomed
evidence are in the private folder. What it recorded, and why it does not apply:

- **Inner row labels:** `MOSI SCLK MISO SD_SS` on the right, from the WROOM camera reference
  design. The shipping board prints `SD_CMD SD_SCK SD_D0` and the card is SDMMC 1-bit, so the
  prototype's card section - SPI, CS on `A1`, 400 kHz, the 4095-byte stall - describes hardware
  the kit no longer ships.
- **Display:** the prototype ran an **ILI9341** (CS `D13`, DC `A0`, SCK `A3`, MOSI `A4`); the
  shipping board is **ST7789** (SCK `A1`, MOSI `B0`). One pin table cannot cover both - that is
  the transferable lesson from this whole file.
- **Card:** tested for days and left "not working"; it was an SDMMC card driven through the SPI
  layer, with the power switch off. Both are fixed by knowing the board.
- **Battery connector:** first read as 3-pin, then confirmed as **2-pin PH2.0** on the zoom.

The project plan document still carries concept renders of the older ESP32-WROOM board, whose
terminals are silkscreened `3V3 GND IO13 IO14 IO27 IO26 IO25 ...`. They are not a pin reference
for this board and should be redrawn before they are used in any document.
