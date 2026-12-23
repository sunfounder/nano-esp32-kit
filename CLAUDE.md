# Nano ESP32 IoT & AI STARTER KIT - Project Documentation

## Project Overview

This is the documentation and course repository for the **SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32**. Through hardware experiments, IoT applications, and AI technology practices, learners progress from basic hardware control to IoT systems to AI agents — See, Sense, Think, Act.

- **Docs engine**: Sphinx (RST format, sphinx_rtd_theme)
- **Source**: `docs/source/`
- **Language**: English
- **Status**: Eight chapters and 75 lessons written; chapter 9 (AI agents) has no
  pages yet.

## Repository Layout

One GitHub repository, two branches that share no history:

- **`main`** — the example code handed to readers. The chapter folders
  (``01_basic`` … ``08_telegram``) sit at the repository root, each lesson a folder
  holding one sketch named after the folder. This is the default branch.
- **`docs-en`** — this documentation project: ``docs/``, ``hardware/``,
  ``.readthedocs.yaml``, ``LICENSE``, ``README.md`` and this file.

Two submodules hang off ``docs/source`` on `docs-en`:

- ``docs/source/_code`` → this repository's `main`, so a lesson page includes the
  very sketch a reader downloads;
- ``docs/source/_shared`` → ``sunfounder/sf-shared``, the pages and images every
  SunFounder kit shares.

A fresh clone therefore needs ``git submodule update --init --recursive`` before
Sphinx can resolve a single ``literalinclude``.

**Where a sketch is edited, and how the documentation follows it.** ``main`` is checked out twice on
a development machine: ``_publish\main``, and ``_publish\work\docs\source\_code``, the submodule the
build reads. They are the same branch, so a commit in either one is a commit to ``main`` - but the
copy a reader opens is ``_publish\main``, and nothing keeps two checkouts in step. Write and commit
in ``_publish\main``, then move the submodule pointer to that commit:

```powershell
git -C _publish\main commit -am "07_realtime_chart: ..."
git -C _publish\main push origin main          # GitHub
git -C _publish\main push bare main            # the local bare repository, for offline builds
git -C _publish\work\docs\source\_code fetch origin
git -C _publish\work\docs\source\_code merge --ff-only origin/main
git -C _publish\work add docs/source/_code
git -C _publish\work commit -m "docs/source/_code: pick up the chart fix"
```

Both submodules resolve ``origin`` to GitHub, which is what ``.gitmodules`` records, so a fresh clone
gets the sketches and the shared pages from the same place. The bare repository under ``_publish`` is
a backup remote only. Committing straight into ``docs/source/_code`` also works - it is the same
branch - and that is how the flicker fix was first landed. It cost a day: ``_publish\main`` stayed
five commits behind, the sketch was built and flashed from it, and the panel kept showing the black
frame that the fix was supposed to remove. One editing copy, one direction of sync.

Four things stay out of the repository on purpose and live in a private
development folder beside it:

- ``tools\`` — ``sync_headers.ps1``, ``sync_camera_header.ps1``,
  ``audit_chapter_deps.ps1`` (``sync_panel_header.ps1`` retired with the panel mirrors)
- ``reference\`` — the vendor example sets and their library zips
- the product plan document and the parts list
- ``hardware\fritzing\`` — the Fritzing part of the board, the scripts that generate it and the
  wiring ``.fzz`` diagrams. It is tooling for drawing pictures, not documentation, and a part is
  a binary blob that goes stale with the next board revision. The repository keeps only the board
  photos and the pin record under ``hardware/``

## Hardware

The kit is built around the **Arduino Nano ESP32** and a dedicated **expansion board** (camera, 2.4-inch TFT display, TF card slot, rechargeable power, GPIO expansion), plus sensors, actuators, and electronic components.

Do not mirror the component list, pin assignments, or board specs in this file — they change with the kit. The Get Started pages are the source of truth:

- ``docs/source/component.rst`` — the index of every part; the three board pages it lists under
  **Parts in the kit** are ``nano_esp32.rst`` (the board, with its analog table),
  ``expansion_board.rst`` (what the modules occupy, the analog matrix, the assembly order) and
  ``tft_panel.rst`` (the panel and its connector)

The prototype expansion board itself is recorded in ``hardware/README.md``
(photo, header row and screw terminal pin map). Note that the concept renders
inside the product plan document still carry the silkscreen of the older
ESP32-WROOM reference board and must not be used as a pin reference.

Pin assignments live in each lesson's own Setup section.

**The board support library is the authority: ``SunFounder_NanoESP32_Extension``.**
``https://github.com/sunfounder/arduino-nano-esp32-extension`` drives the panel, the camera and
the card slot, and its header (``src/SunFounder_NanoESP32_Extension.h``) is the authoritative pin
map, SPI clock, rotation table, colour order and inversion for the board that ships. It beats any
note, screenshot, concept render or older pin table - including the first table in
``hardware/README.md``, which describes an older prototype board with an ILI9341.

``card_setup.h`` inside the lesson folders is a **transitional mirror** of the library's SD
support. It exists so that a lesson folder still compiles on its own, and it is deleted as each
chapter moves over. **Chapters 3 and 5 are done**, and so is every camera and display lesson of
chapters 6 to 8: they declare ``SNE_Ext ext`` and call the library, and every ``panel.h`` and
``camera_setup.h`` is gone. Only the card-only lessons of chapter 6 still carry ``card_setup.h``.
When a mirror and the library disagree, the library is right and the mirror is what gets fixed.

**A chapter 3 sketch asks for landscape explicitly**: ``ext.display.begin(1)``. The library's
default is rotation 0, which is 240 x 320, and those layouts were drawn on 320 x 240 - a circle at
``x = 240`` or a 16 x 12 snake grid only makes sense in landscape.

**A student-facing page never repeats the library's register values.** ``0xE8``, ``0xA0``,
``10 MHz``, ``27 MHz``, ``invertDisplay()`` and the MADCTL discussion belong to the library header
and to this file. A lesson says what the display *does* - "the panel setup decides orientation and
colour order; do not call ``setRotation()`` afterwards" - never which byte it writes. A page that
states a register value is a page that goes wrong with the next panel batch.

The panel is a **2.4-inch module that plugs into the expansion board**, and the
production screen is a custom board that plugs in the same way. So a lesson never
describes wiring it and never shows a jumper diagram: the Setup section states **which
pins the module occupies**, each silkscreen name beside its Arduino number, so a reader
can point at the board and find it.

- **Controller: ST7789**, driven by **Adafruit_ST7789** (the Adafruit GFX + "Adafruit
  ST7735 and ST7789" libraries) and set up by the board support library, which holds the
  orientation and the colour order of the shipped panel. It is not an ILI9341 and not an ST7735.
- **Pins occupied, as the library header defines them: ``D13`` = 13 (CS), ``A0`` = 17 (DC),
  ``A1`` = 18 (SCK), ``B0`` = 14 (MOSI).** ``RST`` has no pin at all: the board resets the panel
  through an RC network, so the constructor gets ``-1``.
- **The panel owns its own SPI instance** — ``SPIClass tftSPI(FSPI);``, MISO
  unconnected — which keeps the camera chapter's bus free.
- ``A0`` and ``A1`` belong to the panel from the display chapter on, so no analog sensor
  may sit on either of them. The sensor chapter comes first and uses both freely, so that
  chapter owns the "take the sensor off ``A0``" line; nothing after the display chapter may
  put a component on ``A0``, ``A1``, ``D13`` or ``B0``.

## Software Platform

**Arduino IDE 2.x** with the Arduino-branded ``arduino:esp32`` board package 2.0.18, set up
exactly as ``docs/source/get_start/first_run.rst`` describes. Two of those steps are
settings rather than installs and the lessons assume both:

- *Tools > Pin Numbering > By Arduino pin* stays on its default, so the pin names printed on
  the board (``D2``, ``A0``) are what a sketch writes. ``BOARD_USES_HW_GPIO_NUMBERS`` must not
  be defined.
- *Tools > USB Mode* stays on *Normal mode (TinyUSB)*. This board has **no** *USB CDC On Boot*
  menu: ``nano_nora.build.cdc_on_boot=1`` is set unconditionally in ``boards.txt``, so
  ``Serial`` is the USB CDC port at boot in either USB mode. *Debug mode (Hardware CDC)* only
  exchanges ``USBCDC`` (TinyUSB) for ``HWCDC`` (the chip's own USB-Serial-JTAG peripheral),
  which is for hardware debugging, and it changes the port the board appears as.

## Course Structure

The lesson inventory belongs to the course, not to this file. The per-chapter toctrees in ``docs/source/`` are the single source of truth for which lessons exist, their order, and how many there are — read them before writing or renumbering a lesson instead of assuming a count from this file.

Eight chapters, 75 lessons in total — chapter 9 (AI agents) has no pages yet.
``docs/source/outline.rst`` lists all of them with their global numbers.

**Pedagogical principle** (inherited from the UNO Q AI Kit): Each lesson introduces at most one genuinely new concept. Everything else builds on previously learned knowledge, so students feel "I already know this, just one small new thing."

## Lesson Structure

Every lesson follows the shared five-section skeleton (canonical reference: ``01_basic/01_hello_nano_esp32.rst``):

```
NN Lesson Title

.. include:: /index.rst

Introduction
    - Hook sentence connecting to prior lessons
    - 3-5 learning objectives (bullet list)

1. Setup
    - What You Need: list-table with :ref: component links and
      |list_xxx| image substitutions (defined in conf.py)
    - Software Requirements
    - Pins Used for a module that plugs into the board (silkscreen name and Arduino
      number side by side), or Wiring Diagram - ONE concrete sentence + image in
      /img/wiring/ - when parts really are wired by the reader

2. Code / Run the App
    - Import and run steps, then the sketch and How it Works

3. Experiment
    - Guided table + challenge

4. Troubleshooting
    - **bold heading** per issue + * Cause: / * Solution: bullets

5. Summary
    - Celebratory sentence + bullets, tease next lesson
```

## Writing Conventions

Inherited from the UNO Q AI Kit docs (unoq-ai-kit); see that repository's CLAUDE.md for the full rationale.

- **Never** reference specific lesson numbers in text or READMEs — lesson order may change.
- **The same applies to libraries.** A Get Started page says what a library *does*, never which
  chapter or lesson uses it: "this lesson needs ``ArduinoJson``" belongs in that lesson's Setup
  section, which is the only place allowed to decide that a library is needed. A table of "which
  library for which chapter" is a table that goes wrong with the next reordering, and it also puts a
  pile of names in front of a reader who has nothing to install yet.
- **No internal part numbers in student-facing text.** ``ST0001`` is our SKU for the joystick and
  ``O1107V10-B1`` is a board revision: neither is printed on the part, so a reader can neither look
  it up nor order it, and the page reads like a catalogue. Write what the reader holds -
  "joystick module", "the S8050", "the 103 thermistor". Generic designations that *are* printed on
  the component stay, because a datasheet can be found by them: ``103``, ``S8050``, ``S8550``,
  ``TA6586``, ``SW-520D``. SKUs and board revisions belong to the BOM and to ``hardware/README.md``.
- **Never pass judgement on the kit's own parts.** Not "cheap", "low-cost", "poor quality".
  When a part is imprecise, name the *reason* and the *size* - "each potentiometer has its own
  mechanical tolerance, so an axis rests a few dozen counts from 2048" - and then give the reader
  the correction to make. A tolerance is a fact the reader can act on; "cheap" is an opinion about
  the product we sell, and it also tells the reader nothing about what to do.
- **Write only what the reader can check and do.** A page says where a part goes, which pin it
  uses and what to look for. The reason behind it earns its place only when it changes what the
  reader does or how they read a failure - otherwise it belongs in this file, not in a lesson.
  That test rejected a whole class of paragraphs during the chapter 2 and 3 reviews: that `D2`/`D3`
  is *not* the analog bus, why the library picked its SPI speed, what a different panel batch would
  look like, that a 20 cm cable means the numbers describe the module. A reader following the page
  meets none of it.
- **A note that repeats the table above it is noise.** The IMU page carried a note saying
  "`D2` and `D3` are now in use, the analog pins stay free" directly under a table that already read
  `SDA -> D2`, `SCL -> D3`. If deleting a sentence loses nothing, delete it.
- **Never describe what a connector feels like.** "It will click", "it will not seat if it is upside
  down" - a reader holding the cable reported that the SH1.0 plugs are identical at both ends and
  give no click at all. Write the judgement the reader can make: colour, silkscreen, a visible gap,
  which way the shaped housing faces. A wrong feel-based instruction sends fault-finding the wrong
  way, and it is worse than saying nothing.
- **A paragraph's first sentence picks up the last concrete thing.** After a table of pads, start
  from the pads; after a code block, start from that call. "One data wire is enough" written after a
  table that never mentioned wires is a paragraph with no head - the reader has to guess what
  question it is answering.
- **Teach a new interface against the old one.** Before explaining a pulse train, say what is
  different from the duty cycle the reader already uses; the protocol then explains why the call
  looks the way it does, instead of arriving as an assertion. Three cases in a table beat three
  clauses in a sentence.
- **One idea per sentence.** A second dash, a second semicolon or a `which` clause is the place to
  split. Examples in a series use one shape each ("`(0, 0)` is the top left, `(0, height() - 1)` the
  bottom left"), and a pronoun goes back to the name it stands for (`width()`/`height()`, not
  "them"). A sentence that survived two review rounds unchanged was still the one the reader could
  not follow.
- **Never** use ASCII art (``├──``) for directory trees or flows — use RST nested lists and Mermaid (``.. mermaid::``) instead.
- Wiring diagrams live in ``docs/source/img/wiring/``, referenced with absolute paths (``/img/wiring/wiring_*.png``). Lesson screenshots live in each module's own ``img/`` folder.
- Modules that live on the expansion board (the TFT panel, the camera, the TF card slot) are never wired by the reader. Do not write "connect it", do not draw it: list **which pins the module occupies**, each silkscreen name beside its Arduino number, and say which pins are therefore no longer free.
- Component images live in ``docs/source/img/list_cpn/``, substituted via ``|list_xxx|`` defined in ``conf.py``.
- Lesson files use two-digit numbering (``01_hello_nano_esp32.rst``); titles carry the number (``01 Hello Nano ESP32``).

## File Organization

``docs/source/`` holds:

- ``index.rst`` — home page
- ``conf.py`` — Sphinx configuration: extensions, theme, and the ``|list_xxx|``
  component image substitutions
- ``outline.rst`` — course outline, the authoritative lesson list
- ``faq.rst`` and ``component.rst`` — FAQ and the component index; the three board pages sit
  beside them: ``nano_esp32.rst``, ``expansion_board.rst``, ``tft_panel.rst``
- ``get_start/`` — the pages a reader sees before lesson one
- ``01_basic/`` … ``08_telegram/`` — one directory per chapter: its chapter page
  (``basic.rst``), its ``NN_name.rst`` lesson pages and that chapter's own ``img/``
- ``img/`` — ``wiring/`` (circuits the reader really wires, PNG and SVG) and
  ``list_cpn/`` (the component thumbnails behind ``|list_xxx|``)
- ``_static/``, ``_templates/`` — theme overrides
- ``_code/`` — submodule, the delivered example code from ``main``
- ``_shared/`` — submodule, ``sunfounder/sf-shared``

The rest of this branch: ``docs/`` (``Makefile``, ``make.bat``, ``requirements.txt``),
``hardware/`` (the board record and its photos; the Fritzing part lives in the private
folder), ``.readthedocs.yaml``, ``LICENSE``, ``README.md`` and ``show``.

## Code Delivery Convention

Settled: plain Arduino sketches on the ``main`` branch, one folder per lesson, no zips.
A page never contains a copy of a sketch. Every lesson includes the delivered file out
of the ``docs/source/_code`` submodule:

```
.. literalinclude:: ../_code/<chapter>/<NN>_name/<NN>_name.ino
   :language: cpp
   :linenos:
```

so a page and the file a reader downloads cannot drift apart. Prose that tells the
reader which file to open names the path inside ``main``
(``01_basic/16_joystick/16_joystick.ino``), never the submodule path.

## Lesson Writing and Verification Checklist

Every lesson written from now on has to pass these checks. The first two are
writing rules, the rest are one command each and they have already caught more
than ten real mistakes in chapters 3 and 4.

**Page template (settled after the chapter 8 review; use it for every new page)**

- Five sections, always the same names: ``1. Setup`` / ``2. Code`` /
  ``3. Experiment`` / ``4. Troubleshooting`` / ``5. Summary``. The section names do
  not change between lessons; only the sub-headings inside them do.
- **Opening, three parts, in this order.** (1) the goal and the visible effect -
  what the reader will see when it works; (2) the principle - what the service or
  the hardware actually requires, which is the one idea the lesson exists to
  explain; (3) ``**What you will learn**`` as a numbered list, then one sentence
  naming the finished capability. Say "language model (LLM)" in full the first
  time; introduce each acronym where it first appears.
- **Objectives are transferable skills**, never function names, JSON fields or
  compatibility workarounds: "build and send a JSON request over HTTPS", not "call
  ``useHTTP10(true)``". A workaround belongs in Code or Troubleshooting.
- **Setup has four fixed blocks**: ``**Required components**`` (say explicitly
  when a board or expansion board is *not* needed) / ``**Configuring the sketch**``
  (every setting named, one line each; configuration caveats go here, in a
  ``.. note::`` right under the list) / ``**Running the project**`` (one action per
  step: switches, upload, baud rate, line ending, RESET, first command) /
  ``**Expected result**`` (a realistic sample of the output, plus one sentence that
  the numbers vary). A ``.. warning::`` for anything that can cost money, leak a
  key or damage hardware.
- **Code is ordered: expected result, the listing, program flow, explanation.** The run steps
  open the section, then ``**Expected result**`` (the serial sample and any figure) so the
  reader knows what the sketch will do before meeting it - and the thing to compare against
  when it is uploaded. Then the one ``.. literalinclude::`` of the whole sketch. Then
  ``**Program flow**``, a ``code-block:: text`` arrow diagram of what runs at power-on and in
  the loop: it summarises the code, so it is the first paragraph of the explanation, not part
  of the setup. Then the noun-phrase explanations (``**Polling Telegram**``, not "The board
  asks and Telegram answers"), each with a lead-in sentence and three to eight real lines. A
  fragment quoted before the listing made the reader guess where in the file it sat; the
  target output first gives every paragraph a reason to be read. A lesson with two files in
  its folder (LVGL's ``build_opt.h`` beside the ``.ino``) includes the ``.ino`` only.
- ``.. literalinclude::`` appears once per page, ahead of ``**Program flow**`` and the
  explanation paragraphs.
- **Experiment starts with ``**Vary one thing at a time.**``** and a
  change-to-effect ``list-table``, then ``**Try it yourself**`` (a no-hardware
  experiment, usually the system prompt or one constant), then ``**Further
  exercise**``. Include at least one row that makes a *failure* visible on purpose.
- **Troubleshooting entries are the literal string the sketch prints**, not a
  paraphrase, each with *Cause* and *Solution*.
- Summary is three to five statement sentences, then one sentence pointing at the
  next lesson.

**Accuracy and process rules**

- **Never describe code that is not in the file.** Before writing a Code section,
  read the sketch; after writing, grep the page for every symbol quoted and confirm
  it exists. A claimed ``role: "system"`` message once turned out to be a string
  concatenation.
- **Every "the previous lesson..." must be checkable in that lesson.** If the claim
  cannot be found there, delete it.
- **No invented sample output.** Run it, or say the numbers are illustrative. A
  sample with wrong token counts teaches the reader to distrust the page.
- **No absolute claims.** "The model was trained on most of the written word",
  "the answer comes back short", "a key is only valid at one endpoint" - each is
  either unsupported or false in some case. Prefer "guides", "asks for", "usually".
- **Compatibility problems are never objectives.** HTTP/1.0 replies, chunked
  bodies, mbedTLS memory - these are notes and troubleshooting rows.
- **Hardware-dependent lessons are run on the board before the prose is written.**
  Compiling is not working: the Telegram photo upload compiled for weeks and never
  sent a byte until it was rewritten with ``HTTPClient``. When a lesson is verified,
  record it in this file.
- **One implementation, thin wrappers.** Two copies of the same request function in
  ``ai_client.h`` meant a fix landed in one copy and ``aiChat()`` stayed broken.
- **Write, then read the file back.** A script that prints ``ok`` without a final
  write reported three successful edits and changed nothing.
- Delivered sketches carry placeholders only: ``"your-network"``,
  ``"your-password"``, ``"your-bot-token"``, ``"your-chat-id"``, ``"sk-your-key"``.
  Real values are typed in for testing and stripped before delivery.
- Wi-Fi credentials are two macros at the top of every sketch that uses Wi-Fi:
  ``#define WIFI_SSID "your-network"`` and ``#define WIFI_PASS "your-password"``.
  The LLM and Telegram chapters always wrote them that way; chapter 4 and the Wi-Fi camera
  lesson now do too (they used ``const char *`` and the name ``WIFI_PASSWORD``). Lesson 11
  keeps the macros in ``arduino_secrets.h``, beside the cloud values.
- The other strings a reader may edit are macros too - ``API_KEY``, ``LOCATION``, ``NTP_SERVER``, ``BROKER``, ``PREFIX``,
  ``DEVICE_NAME``, ``MODEL_PATH``, ``LABEL`` - while long text (``SYSTEM_PROMPT``, ``TOOLS_JSON``, ``GOAL``)
  stays a ``const char *``, because a raw string literal reads better than a macro.

**Verification commands**

1. Build: ``python -m sphinx -b html -E -q -w docs/build/warnings.txt docs/source <out>``.
   The exit code must be 0, and every warning has to fall into one of two known classes:
   ``image file not readable: img/list_cpn/list_*.png`` - the 47 component thumbnails
   behind ``|list_xxx|`` are not in the repository yet - and ``document isn't included in
   any toctree`` for the ~48 ``_shared`` pages no page reaches. Anything outside those two
   classes is a defect in the page you just touched. Never compare the total: the
   thumbnail class reports once per built page, so adding a page moves the count by the
   number of substitutions (47) with nothing wrong. A build that dies on ``literalinclude``
   means the submodules are not initialised.
2. Pin comparison. Extract ``const <type> NAME = Dn/An;`` from each ``.ino`` and
   every ``Dn``/``An`` from the matching ``.rst``; the lesson must mention every
   pin the sketch uses. This found 6 wrong pins in the IoT chapter and 3 in the sensor
   chapter.
3. Name match: inside ``_code``, each ``<chapter>/<NN>_name/<NN>_name.ino`` must
   exist and match its folder, otherwise Arduino refuses to compile it.
4. Encoding: write files with
   ``[IO.File]::WriteAllLines($path, $lines, (New-Object System.Text.UTF8Encoding($false)))``.
   ``Set-Content -Encoding UTF8`` adds a BOM and is not allowed.
5. Compile check: ``_publish\dev-only\tools\arduino-cli.exe --config-file``
   ``_publish\dev-only\cli-data.yaml``, with ``--build-path`` under ``dev-only\cli-build\``.
   Two quirks of the sandbox decide that layout: the CLI may write only inside the workspace,
   so its data directory cannot be ``Arduino15`` (which also stays readable by the running IDE);
   and the platform recipes run through ``cmd /c``, which cannot read the CJK in
   ``0000000-AAAAAAA-项目文件``. Map the publish folder to a drive letter first:
   ``subst N: F:\0000000-AAAAAAA-项目文件\NanoESP32\_publish``, then
   ``compile --fqbn arduino:esp32:nano_nora N:\main\03_tft\<lesson>``. A good build ends with
   ``Sketch uses <n> bytes``. The data directory holds a copy of ``packages\arduino\hardware``
   (422 MB) with junctions for ``packages\arduino\tools``, ``packages\esp32`` and
   ``packages\builtin``.


**RST traps that cost time in this project**

- Inline ``**bold**`` and ```text``` may not span a line break, and a CJK
  character immediately before ``**`` is not a valid start-string. Keep spaces
  around bold text in Chinese sentences.
- In a ``list-table`` every row must have the same number of bullet items; Sphinx
  reports the row number, so read the message.
- When replacing several lines, work line by line. ``String.Contains`` with
  embedded newlines fails on CRLF files.
- A title underline must be at least as long as the title, and **a CJK character
  counts as two columns**. A Chinese heading of 71 characters with 10 CJK glyphs
  needs 81 dashes, not 71; Sphinx reports "Title underline too short" for the
  difference.
- When a lesson moves between chapters, edit the outline by **inserting at the end
  of the target chapter**, not by appending to the list and renumbering. Appending
  put Smart Security Camera at the wrong end of the whole course once.
- In PowerShell, ``$array[$i + 1]`` is easy to get one line off in a numbered file,
  and ``[char] * [int]`` is not a string operation. Use ``('-' * $n)`` and print the
  line you think you changed before trusting the result: two "fixed" runs changed
  nothing.
- A lesson opens with one sentence that says what the student will build and will
  see, in the form "You will ...". The bullets that follow are things the student
  **does**, not things they explain: "publish one reading and receive it on a
  laptop", not "understand broker, topic and publish". Push the metaphor, if any,
  into the Code section where it can help an explanation.
- **Read the vendor's newest example before writing a driver.** Everything that cost
  days in chapter 5 was already solved in ``docs/source/_code/05_camera/`` and in the
  expansion board's own test sketches: the card is SDMMC 1-bit (not SPI), and the
  panel is an **ST7789** - the factory test sketch calls it "ST7789 240x320" and
  writes ``0x36=0x60`` (``0xA0`` when the colours come out wrong). Two wrong guesses
  about hardware produced a mirroring hack, a colour swap, a 4 KB write limit that did
  not exist, and hours of retrying.
- **Check the expansion board's power switch first.** With it off the Nano still runs
  from USB and the camera still answers, but the card is unpowered, and every mount
  returns ``ESP_ERR_TIMEOUT``. Ask about the switch before debugging any storage code.
- **A lesson file name must match its toctree entry.** ``07_timelapse_camera.rst`` next
  to a toctree entry ``07_timelapse_camera`` is fine, but a file named
  ``07_time_lapse_camera.rst`` with the other spelling produced 48 "document isn't
  included in any toctree" warnings and a duplicated skeleton.
- **No ellipsis inside a ``code:: cpp`` block.** ``{ … }`` makes Pygments fall back to
  "relaxed mode" and adds a warning; write the real statement or a comment instead.
- **Generated code needs its escapes checked.** Writing ``\\n`` into a C string through
  PowerShell produces a literal backslash-n; read the generated line back before
  trusting it.
- **Pin macros are not portable between cores.** ``A0`` is GPIO 1 on ``esp32:esp32`` and
  17 on ``arduino``; ``B0`` is 46 versus 14. Use fixed numbers for hardware buses and
  keep the silkscreen name in a comment: the TFT is **CS 13, DC 17, SCK 18, MOSI 14,
  RST -1**. Those five values live in the library header
  (``src/SunFounder_NanoESP32_Extension.h``, the ``SNE_TFT_*`` defines); read them there
  rather than deriving them from a silkscreen photo, and never rewrite them from memory.
- **A library's units are part of its interface.** ``SunFounder_IMU::get_accel()``
  multiplies by 9.80665 and returns **m/s²**, while ``get_gyro()`` is already in deg/s. A
  sketch that labels the first one "g" and compares it with a 0.85 g threshold gets a test
  that *every* value passes - the reported symptom was an orientation word stuck on "flat"
  for a module lying on its side. Convert once in a helper, and let every threshold in the
  file use one unit.
- **Library headers define macros.** ``SunFounder_IMU`` ships ``#define G 9.80665f``, so a
  local ``const float G = 9.80665f;`` is replaced by the number during preprocessing and
  fails with "expected unqualified-id before numeric constant". Prefix or rename the local
  (``GRAVITY``); a macro does not respect scope.
- **``imu.read()`` reads all three chips; ``imu.motion_sensor->read()`` reads one.** The
  magnetometer and barometer are unused in the sensor chapter, and a failing bus then
  prints three groups of retries instead of one. The module's pointers are public for
  exactly this.
- **The Qwiic socket and the camera share ``D2``/``D3``.** ``SNE_QWIIC_SDA``=5 (``D2``),
  ``SNE_QWIIC_SCL``=6 (``D3``); the camera's ``SIOD``/``SIOC`` are the same pair. ``A4``/
  ``A5`` are a *second* I²C bus on this board, so a sketch that opens the wrong pair finds
  nothing at all - the scan runs, every chip reports itself missing, and ``begin()`` still
  returns ``true``.
- **A wrong or stale picture usually means the board has not restarted.** The panel keeps
  its last frame until a sketch re-initialises it. Ask for RESET first, then a power
  cycle (USB out, expansion board switch off and on), before reading the code.


## Board package and the one extra library

The course stays on the **Arduino-branded ``arduino:esp32`` package (2.0.18)**, because
that is what a Nano ESP32 owner already has. Version 2.0.18 does contain a ``gc2145``
driver inside its prebuilt ``libesp32-camera.a``, so the new sensor works there too -
the trap is the pixel format, not the driver.

The reader installs **one** library: **``SunFounder_NanoESP32_Extension``**, published in the
Arduino Library Manager. Its ``depends`` field pulls **``esp_new_jpeg``** (Espressif),
**Adafruit GFX Library** and **Adafruit ST7735 and ST7789 Library** with it, so all four arrive
as a single install and a reader never fetches a dependency by hand. ``esp_new_jpeg`` provides
``esp_jpeg_dec.h`` and ``esp_jpeg_enc.h``, which the camera path uses to decode a preview and to
encode a photo from the GC2145, which has no JPEG output of its own. A reader who uses only the
mirror headers still installs ``esp_new_jpeg`` directly, which is why
``docs/source/get_start/first_run.rst`` names it as well.

**Supporting both camera modules is the rule for every camera lesson.** The final
vendor example (``Nano ESP32 扩展板 例程源码 RA18``, in the private ``reference\``
folder) shows how:

- try ``PIXFORMAT_JPEG`` at QVGA first - an OV3660 answers, and a frame is a file;
- if that is refused, ask for ``PIXFORMAT_YUV422`` at VGA - that is the GC2145, and it
  needs the YUV to RGB565 conversion for the screen and ``jpeg_enc_process`` for saving;
- ``ESP_ERR_NOT_SUPPORTED`` from a JPEG request is exactly what a GC2145 returns, so it
  is a signal to fall back, not a reason to give up.
- **Turn the expansion board OFF to upload.** With it on, the camera, card, panel and
  backlight load the same USB 5 V rail, and the DFU transfer dies with
  ``LIBUSB_ERROR_PIPE`` (exit 74). Order that works: switch off, upload, switch on, then
  press RESET last (``ext.display.begin()`` runs at sketch start, so the panel must already
  have power). This is a power problem, not a code or cable problem, and ``dfu-util``
  fails the same way.
- **A lesson never mentions that more than one camera module exists.** The student owns
  one camera; the lessons say "the camera" and let ``camera_setup.h`` handle the pixel
  format and the encoding. Sensor names belong in ``CLAUDE.md`` and ``hardware/README.md``
  for the developer, and nowhere a student reads. The same rule applies to the board
  package and the JPEG library: the Setup section says what to install once, and the
  lesson then talks about the sketch, not the plumbing.
- **Vendor test sketches live in the private ``reference\`` folder, never inside a lesson
  folder and never in this repository.** They are reference material for the developer:
  they do not follow the lesson skeleton and their ``camera_setup.h`` must not be
  touched. ``tools\sync_headers.ps1`` only refreshes folders whose name starts with two
  digits, which is exactly the lesson folders; keep it that way by moving any new vendor
  drop into ``reference\`` before running the sync. Diagnostic sketches (``probe_*``) are
  deleted once they have answered their question and never committed.

## Extra libraries: allowed, with rules

Extra libraries are allowed when they come from the Arduino **Library Manager** and are
well maintained. The original rule ("only `esp_new_jpeg`") was about **not requiring a
zip that is not published**, not about keeping the list short. What matters:

- **published and stable** - it can be installed by name, from the Library Manager, at any
  time, without a vendor file that expires;
- **documented in the Setup section** - each lesson that needs one says its name once, the way
  the camera chapter says `esp_new_jpeg`;
- **used where it earns its place** - a library that saves a fragile hand-written parser is
  worth it; a library added for three lines of code is not;
- **never in place of understanding** - the Edge AI chapter computes a classifier by hand
  first and only then shows the same feature row going through a network. Keep that order.

Libraries currently relied on: `esp_new_jpeg` (camera), `Adafruit GFX` / `Adafruit ST7735 and
ST7789` (display), `SunFounder_IMU` (reference only), and `ArduinoJson` where a reply or a
payload has structure worth parsing properly.

**lvgl needs a config file unless the sketch says otherwise.** LVGL 9 includes
`../../../../lv_conf.h` from `include/lvgl/config/`, i.e. `libraries/lv_conf.h` beside the
library, and a build without it stops at `lv_conf.h: No such file or directory`. The lesson's
sketch folder ships `build_opt.h` with `-DLV_CONF_SKIP`, which tells every translation unit to
use LVGL's built-in defaults, so the reader installs the library and creates nothing. Verified
with arduino-cli against lvgl 9.6.0 and the `lv_conf.h` removed: it compiles to the same
sizes (582553 bytes flash, 97740 bytes globals). `build_opt.h` is applied by Arduino IDE 2.2
and newer only; the page's troubleshooting names the fallback for an older IDE. The same file
turns off the widgets the sketch does not use (`-DLV_USE_DROPDOWN=0` and 27 more): flash
582529 to 523513 bytes, RAM 97740 to 97660. It does **not** make the first build shorter
(120 s before, 117 s after) - LVGL's core, draw and font sources dominate that - but a
rebuild against the same build path takes about 15 s, and about 18 s after editing only the
`.ino`, so a reader waits for the library once per machine.

## Configuration belongs in the sketch, never in a shared header

A header that is copied from `common/` by a sync script is **maintained by the developer**, not
by the student. Anything a student has to edit therefore lives in the `.ino`:

- a `YOUR SETTINGS` block at the top of every skill, above `#include "<header>.h"`;
- the header itself holds **no** keys, no SSID, no endpoint, no model name;
- optional settings get **empty defaults plus a run-time check**, so a sketch that does not use
  them still compiles, and a sketch that does gets one clear message instead of a link error;
- the settings that pair - a text model and a vision model - are **independent**: a lesson that
  only sends pictures defines the vision three and nothing else.

The reason is not tidiness. A key typed into a synced header is lost the next time the headers
are synced, and the student sees "it worked a minute ago" with no code change to explain it.
The header sync script (``tools\sync_headers.ps1``, private development folder) refreshes
``camera_setup.h`` and ``ai_client.h`` into the lesson folders; the sketch is
the only file a reader is expected to edit.
