# Image Folders

Naming conventions (inherited from unoq-ai-kit):

- `list_cpn/` — component photos, one per component: `list_<component>.png` (e.g. `list_nano_esp32.png`, `list_220ohm.png`). Referenced via the `|list_xxx|` substitutions defined in `conf.py`. **Not drawn yet** — until these files exist, every build reports an `image file not readable` warning for each of them.
- `wiring/` — wiring diagrams shared by the lessons: `wiring_<circuit>.png` (e.g. `wiring_led.png`). Referenced with absolute paths (`/img/wiring/...`).
- Per-module `img/` folders (e.g. `01_basic/img/`) — lesson-specific screenshots and result images, referenced with relative paths (`img/...`). Still empty.
- `home_page.png` — kit hero image for the home page (referenced in `index.rst`, currently commented out).

## Wiring diagrams

Every diagram exists twice:

- `wiring_<circuit>.svg` — Fritzing's own export of the sketch, with the expansion board
  put in at the same position (see below);
- `wiring_<circuit>.png` — the file the lessons include.

They are produced by `hardware/fritzing/make_fzz.py`, which writes a real Fritzing sketch
(`hardware/fritzing/wiring_<circuit>.fzz`), lets Fritzing export it and renders the PNG:

```sh
python hardware/fritzing/make_fzz.py
```

**Why the board is put in afterwards.** `Fritzing.exe -svg <folder>` exports every sketch
in a folder, but the batch exporter only instantiates parts of Fritzing's bundled parts
database (`D:\Program Files\Fritzing\fritzing-parts\parts.db`, built when Fritzing was
installed). Parts that live in the *user* library - our expansion board, and also the
Funsion HAT+ of the AI kit - are skipped: they are accounted for in the canvas but drawn
as nothing (verified against the AI kit sketch `1.1.1.fzz`). The script therefore takes the
export Fritzing produces and inserts the board's SVG at the position Fritzing reports,
which is exactly where Fritzing's own GUI would draw it. Open the `.fzz` in the Fritzing
GUI to see the complete picture and to export it there if a Fritzing-only file is needed.

Diagrams that share the same circuit share one file (for example the potentiometer dimmer
and the PWM control lesson use the same wiring).
