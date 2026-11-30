/*
  panel.h - the TFT panel, in one place

  Panel : 2.4-inch IPS, 240 x 320, ST7789. It is a module that plugs into the expansion
          board, so nothing is connected by hand and no lesson may say that it is.

  What matters is that the module permanently occupies four pins, and that the board is
  silkscreened with A0, A1, B0 and D13 - the numbers 13, 17, 18 and 14 appear nowhere
  on the hardware.

      silkscreen   Arduino pin   role          state
      ----------   -----------   -----------   ------------------------------
      D13          13            CS            occupied
      A0           17            DC            occupied
      A1           18            SCK           occupied
      B0           14            MOSI          occupied
      -            -1            RST           RC network, no pin in the sketch

  Those four pins are taken from the display chapter on: no other module, button or sensor may
  use A0, A1, D13 or B0, and no analog input may sit on A0 or A1.

  The panel also gets its own SPI instance (FSPI), so the camera chapter's bus stays
  free.

  Library : Adafruit GFX Library + Adafruit ST7735 and ST7789 Library

  This file is copied into each sketch folder of the display chapter instead of being installed as a
  library, so a lesson folder always compiles on its own. When you change it, run
  tools\sync_panel_header.ps1 so every folder stays identical.
*/

#pragma once

#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

// The NUMBERS are used on purpose, and the silkscreen name is kept in the comment.
// The pin macros are not portable: on the esp32 core A0 is GPIO 1, on the arduino
// core it is 17. Numbers mean the same thing everywhere, and they are what the
// vendor example uses as well.
#define TFT_CS   13      // D13
#define TFT_DC   17      // A0
#define TFT_SCK  18      // A1
#define TFT_MOSI 14      // B0

SPIClass tftSPI(FSPI);
Adafruit_ST7789 tft(&tftSPI, TFT_CS, TFT_DC, -1);

// MADCTL decides landscape, mirroring and colour order in one byte. The value below is the
// one the vendor's own test sketches use (FactoryTest.ino and CameraPreview.ino both write
// 0xE8), and it is what the shipped panel needs.
//
//   bit 0x80 MY   row order     1 = flipped
//   bit 0x40 MX   column order  1 = flipped
//   bit 0x20 MV   row/column    1 = landscape (swap the axes)
//   bit 0x10 ML   refresh order
//   bit 0x08 BGR  1 = blue and red swapped
//
// If a panel from another batch comes out mirrored or with red and blue swapped, change ONLY
// this number, rebuild, and write down which panel needed which value:
//
//   0xE8  shipped panel, landscape            <- current
//   0x68  0xE8 without MY      (fixes vertical mirroring)
//   0xA8  0xE8 without MX      (fixes horizontal mirroring)
//   0xE0  0xE8 without BGR     (fixes red and blue swapped)
//
// Do not call tft.setRotation() anywhere after this function: it writes MADCTL again and
// silently undoes the value below. That mistake once cost an afternoon.
#define PANEL_MADCTL 0xE8

// Which panel configuration this file was verified against. Bump the letter when a panel from
// a new batch needs a different MADCTL, and add a row to the table above.
//   VERIFIED 2026-10, panel rev A: MADCTL 0xE8, rotation 1, 10 MHz, invert off
#define PANEL_CONFIG_VERSION "rev A"

// Bring the panel up: bus, size, speed, orientation, colour order.
inline void panelBegin(uint8_t rotation = 1) {
  tftSPI.begin(TFT_SCK, -1, TFT_MOSI, TFT_CS);   // MISO is not connected
  tft.init(240, 320);
  tft.setSPISpeed(10000000);
  tft.setRotation(rotation);                     // 1 = landscape, 320 x 240
  tft.invertDisplay(false);
  uint8_t madctl = PANEL_MADCTL;                 // after setRotation, never before
  tft.sendCommand(ST77XX_MADCTL, &madctl, 1);
  tft.fillScreen(ST77XX_BLACK);
}
