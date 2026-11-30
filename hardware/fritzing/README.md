# Fritzing part — Nano ESP32 Camera Extension

`Nano ESP32 Camera Extension.fzpz` is a Fritzing part for the expansion board of this
kit **with the Arduino Nano ESP32 mounted on it**, drawn as one object. Use it to draw
the wiring diagrams of the lessons (the pictures that belong in `docs/source/img/wiring/`).

The layout follows the WROOM based part of the same board family that already exists in
the Fritzing library (`ESP32-Camera-Extensiton_3a29940cd4828a41ef4168f05be802ff_4.fzp`):
one screw terminal block per side, and the header row next to it carrying the same
signals.

Breadboard view:

![breadboard view of the part](preview_breadboard.png)

Schematic view:

![schematic view of the part](preview_schematic.png)

## Install

1. Start Fritzing.
2. **File > Open…** and pick `Nano ESP32 Camera Extension.fzpz`.
3. Fritzing asks whether to import the part into **My Parts** — confirm. The part then
   appears in the *Mine* tab of the parts palette.
4. Drag it into the breadboard view and draw wires from the header pins.

The part is only needed once per computer; after the import it stays in the palette.

## What the part contains

**56 connectors — 28 signals, each with two connection points:**

* The **header row** on each side is where the user plugs the jumper wires in
  (drawn as gold square pads, like the pads on the real board):
  * left row, top to bottom: `D1 D0 D2 D3 D4 D5 D6 D7 D8 D9 D10 D11 D12 GND`
  * right row, top to bottom: `B1 A7 A6 A5 A4 A3 A2 A1 A0 B0 D13 3V3 5V GND`
* The **screw terminal block** on each side carries the same 14 signals:
  * `J3` on the left, `J4` on the right, same order as the header row next to it.
* Both points of a signal are tied together in a `<bus>`, so Fritzing treats them as
  one net. Wiring a diagram from the header pin or from the screw terminal therefore
  gives the same result. In the schematic view the header pin is drawn in dark grey and
  the screw terminal of the same signal in light grey.

Drawn for orientation only, **not** connectors:

* the Nano ESP32 in the middle (its pins sit in the socket rows),
* camera FPC connector, micro SD slot, battery connector U6, power switch, the USB-C
  connector and the BOOT button of the board.

Every pin of a header row is **named twice** in the breadboard view: once at the pitch of
the screw terminal and again on the 2.54 mm grid of the header row, right next to the
pad. The prototype board is silkscreened the same way, and the second column is what
makes a pin findable — the two rows have different pitches (3.5 mm and 2.54 mm) and are
centred independently, so the terminal labels do not line up with the header pads.

Header pin `D1` is `connector0` … `GND` is `connector13` on the left row; `B1` is
`connector14` … `GND` is `connector27` on the right row.

The inner socket row that the real board carries for the display / camera signals
(`VSYNC HREF Y9 XCLK …` on the left, `SD_SS MISO SCLK MOSI …` on the right) is not drawn:
it is unused in this course and its pin assignment is still open. When the display
chapter is written, add it back together with its connectors.

## Geometry

| Value | Source |
| ----- | ------ |
| Board outline **65.0 × 68.0 mm** | the existing part of the WROOM based board of the same family; its breadboard SVG is exactly 2.5590551 in × 2.6771653 in |
| Header rows: **14 pins, 2.54 mm pitch**, about 35.6 mm long, vertically centred | measured on the prototype photo (the pads span ~34 mm) |
| Screw terminals: **14 positions, 3.5 mm pitch**, 49.1 mm long, vertically centred | measured on the prototype photo; a 3.5 mm block is 8.4 mm wide, which matches |
| Order of the rows from the board edge | read from a cross-section of the photo: screw terminal → header row with pin names → display/camera row → Nano |
| Pin names and their order | read from the silkscreen of the prototype, see `../README.md` |

The photo alone suggested 66 × 63 mm; the 65 × 68 mm value comes from a real drawing and
is used instead. If a mechanical drawing of the Nano version becomes available, update
`BW` / `BH` in the generator.

## Remaining diagrams of chapter 1 (state of the batch)

Done and verified (picture produced, looked at, `.. image::` enabled): lessons 02, 03, 04,
05, 06 (06 reuses `wiring_led.png`), 11, 12. `make_batch.py` holds the circuit table; add an
entry per lesson and run `python make_batch.py <name>`.

Still to do, with the data already gathered from the AI kit sketches (same breadboard):

| lesson | picture | circuit | parts and holes |
| ------ | ------- | ------- | --------------- |
| 07 | `wiring_rgb_led` | RGB LED on D3/D5/D6 + GND | RGB LED `d4d5af9700923b8a114f57961f29a8a0ColorLEDModuleID` or `rgb_led_*` from the library; three 220 Ω resistors in front of each colour leg |
| 08 | `wiring_buzzer_transistor` | 3V3 → buzzer `+`, buzzer `-` → S8050 collector, emitter → GND, D8 → 1 kΩ → base | `NPN-to92-ebc` at `(349.691, 5.93144)` → `pin39J`(E) `pin40J`(B) `pin41J`(C); buzzer from the library |
| 09 | `wiring_piano` | as 08 plus three buttons on D5/D6/D7 → GND | buttons `button12x12_ef870c5789ce4273326c97224a5738fa_6` (2 pins), e.g. at `(383.207, 27.8766)` → `pin43J`/`pin46J` |
| 10 / 14 | `wiring_potentiometer_led` | 3V3 → pot outer leg, GND → other outer leg, A0 → wiper; plus the LED branch of lesson 02 on D2 | `potentiometer_SF1_b85acfceb61106b22cfaf99dd004f288_3` at `(343.583, 52.9373)` → `pin39G`/`pin40H`/`pin41G` (middle = wiper) |
| 13 | `wiring_transistor_switch` | 3V3 → 220 Ω → LED anode; motor + flyback diode + S8050; D6 → base, D5 → button → GND | motor `1000FADF10011leg`, diode `3254CBFC44diode` at `(440.363, 95.1344)` → `pin41F`/`pin41D`, transistor as in 08 |
| 15 | `wiring_alarm` | tilt switch on D5 → GND; buzzer on D8 via S8050 as in 08 | `Tilt Switch-black_193e8aede046141070213a80049a68ef_6` → `pin48J`/`pin49J` |

Two rules that cost the most time here: derive the export offset **from a wire end** (never
from our own part), and composite every part whose `.fzp` lives under `Documents\Fritzing\parts`
— Fritzing's batch export only draws the parts of its own bundled library, so the downloaded
buttons, switches, buzzers and modules would otherwise be missing from the picture.

## Adding the wiring diagram of another lesson

`make_fzz.py` is written for the LED lesson but its steps are the general recipe. To add a
lesson, extend it into a table (one entry per circuit) and follow this exactly — every line
below is something that went wrong at least once:

1. **Instance the parts.** A circuit is `<instance>` entries: the breadboard, one entry per
   component, our board, and one wire per connection. Each part needs its `moduleId`, its
   `path`, and its position. Component positions can be copied from a sketch that already
   uses the same breadboard (`Fritzing图/1.1.1.fzz` of the AI kit is one).
2. **Never drop the `<transform>`.** A part's `<geometry>` may carry a nested
   `<transform m11= … m33=/>` (the 5 band resistor has a 180° one). Without it the part is
   drawn unrotated and lands on the wrong holes.
3. **Coordinates are 1/100 inch.** The breadboard `RSR 03MB102` sits at `(-4.64845, 0)`, its
   instance layer is `breadboardbreadboard`. One hole column is 10 units; in the AI kit
   sketch `pin34F=(306,81)`, `pin35F=(316,81)`, `pin39F=(356,81)`, `pin39J=(351,45)`, the
   resistor row is `y=81` and the LED row is `y=32.23`. Add components by whole columns.
4. **Write the netlist, not just the picture.** Every part connector that takes part in the
   circuit gets `<connects><connect connectorId=… modelIndex=… layer=…/>`; the breadboard
   only lists the holes that are used.
5. **Export with Fritzing**: `Fritzing.exe -svg <folder>`. It only instantiates parts of its
   bundled parts database, so parts from the user library (ours, the AI kit's HAT+) are
   skipped — they have to be put into the export afterwards, which step 7 does.
6. **Derive the export offset from a wire, never from our own part.** Our part is home made
   and Fritzing computes its connector positions with a different scale, so the offset must
   come from `end of a wire Fritzing drew − the sketch coordinate of that hole`. Using our
   pin instead is off by ~11 mm and every wire ends beside the pad.
7. **Post-process the exported breadboard SVG** (all of it in `composite()`):
   * delete the whole `<g id="watermark">` group (brace matching) — otherwise a Fritzing
     logo stays in the corner;
   * insert our board's SVG (from the `.fzpz`) **before the group that draws the wires**, so
     the wires pass over the board and visually reach the header pads;
   * only insert parts Fritzing really skipped (test for the resistor's art ids such as
     `band_1_st`), otherwise the part is drawn twice;
   * rewrite each wire path so that its **start is our drawn pad** and its **end is
     Fritzing's own end** (the last coordinate pair of the original path), and bend it with
     corners so it never covers a component. Fritzing draws every wire twice (outline +
     colour) with the same `d`, so replace the `d` string to change both;
   * add the labels: LED `+` / `-` as single characters beside the two leads, the resistor
     value above its body, bold `#c62828` with a white `paint-order="stroke"` halo. No label
     may touch a wire;
   * crop `viewBox`/`width`/`height` to the content plus a 60 mils margin;
   * render the PNG with headless Chrome
     (`--headless=new --force-device-scale-factor=3 --window-size=<content>`).
8. **Enable the picture in the lesson**: replace the commented `.. image::` placeholder of
   that lesson with the live directive. Lesson 06 reuses `wiring_led.png` and lesson 14
   reuses `wiring_potentiometer_led.png`.
9. **Look at every picture before committing it** (the lesson-02 diagram was wrong three
   times in ways only the eye caught): wires have to start on the header pads, end on a hole
   in the same column as the component leg, never cover a component, and the labels must not
   touch a wire.

## Regenerating the part

The part is produced by `generate_part.py`, which writes the four SVGs and the `.fzp`, so
the three views always agree with the connector table. The SVGs are hand-written vector art
— no bitmap tracing — which is why the whole part is only ~13 kB and stays editable.

```sh
python generate_part.py          # rewrites Nano ESP32 Camera Extension.fzpz
```

`make_fzz.py` builds the wiring diagrams of the lessons as real Fritzing sketches
(`wiring_led.fzz` for the LED lesson), drives `Fritzing.exe -svg` to export them and turns
the export into the PNG the lessons include; see `../../../docs/source/img/README.md`.
Fritzing's batch exporter cannot instantiate parts from the user library, so the script
inserts the board into the exported SVG itself, at the position Fritzing reports.

After a change, check that:

* every `connectorNpin` referenced in the `.fzp` exists in the breadboard, schematic and
  PCB SVGs (56 each), and that the `connectorNterminal` elements exist in the breadboard
  and schematic SVGs;
* connector ids run `connector0 … connector55` without gaps;
* the `referenceFile` and the four `image=` paths use the same module id as the file names
  inside the zip;
* the views are rendered once (any browser opens the SVGs) and checked for overlapping
  silkscreen labels.
