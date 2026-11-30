# nanoesp32code

Example code for the **SunFounder AI & IoT Learning Kit for Arduino Nano ESP32**.

Every project of the course gets its own folder, and every folder contains one
sketch with the same name as the folder, which is what the Arduino IDE expects.

## Folder layout

* `01_basic/` — Arduino & Electronics Basics
* `02_sensors/` — Sensors & Smart Devices
* `03_tft/` — TFT & Interactive Applications
* `04_iot/` — Wi-Fi, Bluetooth & IoT
* `05_camera/` — Camera & Smart Vision
* `06_edge_ai/` — Data & Edge AI
* `07_llm/` — LLM & Vision AI
* `08_telegram/` — Telegram AI & Voice
* `09_agents/` — AI Agents & OpenClaw

Chapters that have no code yet only contain a `.gitkeep` file so that the
folder structure stays in the repository.

## How to run a sketch

1. Install the Arduino IDE 2.x from <https://www.arduino.cc/en/software>.
2. In **Boards Manager**, install **Arduino ESP32 Boards**. The board package
   also installs the USB driver and the tools for the Nano ESP32.
3. Connect the Nano ESP32 with a USB-C cable.
4. Open the sketch: **File > Open** and pick the `.ino` file inside the lesson
   folder, for example `01_basic/02_blink_an_led/02_blink_an_led.ino`.
5. Select **Arduino Nano ESP32** in the board menu, then click **Upload**.
6. Open the **Serial Monitor** and set it to **115200 baud** to follow what the
   sketch is doing.

If the board ever stops responding, double-tap the reset button: the Nano ESP32
then starts in bootloader mode (the green LED pulses) and can be programmed again.

## Wiring conventions used by the course

* All breadboard circuits are powered from the **3V3** and **GND** pins of the
  expansion board header rows. The logic of the ESP32-S3 is 3.3 V, and a GPIO must never
  be connected to a higher voltage.
* The Nano ESP32 has no 5 V pin. **VBUS** only supplies 5 V while the board is
  powered over USB, so the course keeps everything on the 3.3 V rail.
* Digital outputs use **D2 - D10**, analog inputs use **A0 - A3**.
* The example code uses the pin names printed on the board (`D2`, `A0`, ...),
  which is what the expansion board is silkscreened with. The pins are available on
  the **header rows** on the two sides of the board — that is where the jumper wires
  are plugged in — and the screw terminal blocks next to them carry the same signals.
* The pin map of the board (header rows and terminal blocks) is recorded in
  [`../hardware/README.md`](../hardware/README.md) together with a photo of the
  prototype.

### Nano ESP32 pin map

| Nano  | ESP32  | | Nano | ESP32  |
| ----- | ------ | - | ---- | ------ |
| D0    | GPIO44 | | A0   | GPIO1  |
| D1    | GPIO43 | | A1   | GPIO2  |
| D2    | GPIO5  | | A2   | GPIO3  |
| D3    | GPIO6  | | A3   | GPIO4  |
| D4    | GPIO7  | | A4   | GPIO11 |
| D5    | GPIO8  | | A5   | GPIO12 |
| D6    | GPIO9  | | A6   | GPIO13 |
| D7    | GPIO10 | | A7   | GPIO14 |
| D8    | GPIO17 | |      |        |
| D9    | GPIO18 | |      |        |
| D10   | GPIO21 | |      |        |
| D11   | GPIO38 | |      |        |
| D12   | GPIO47 | |      |        |
| D13   | GPIO48 | |      |        |

Pins that the course keeps free:

* **D0 / D1** — the UART port (`Serial0`), used by the bootloader.
* **D11 / D12 / D13** — the SPI bus; `D13` is also `LED_BUILTIN`.
* **A4 / A5** — the I2C bus (SDA / SCL), used by most modules and the camera.
* **A6 / A7** — analog inputs of `ADC2`, which stops working while Wi-Fi is on.

## Chapter 1 - Arduino & Electronics Basics

| # | Project | Main new idea |
| - | ------- | ------------- |
| 01 | Hello Nano ESP32 | Uploading a sketch, the Serial Monitor, the on-board LEDs |
| 02 | Blink an LED | `pinMode()` / `digitalWrite()` and a current limiting resistor |
| 03 | Traffic Light | Several outputs and a sequence in time |
| 04 | Push Button | `digitalRead()` with the internal pull-up resistor |
| 05 | Toggle Switch | Watching for a change of state (falling edge) |
| 06 | Breathing LED | PWM with `analogWrite()` |
| 07 | RGB Color Mixer | Mixing three PWM channels |
| 08 | Make Some Noise | Driving a load with a transistor |
| 09 | Mini Piano | Playing frequencies with `tone()` |
| 10 | Potentiometer Dimmer | `analogRead()` -> `analogWrite()` |
| 11 | Light Sensor | Reading a voltage divider |
| 12 | Thermistor | Turning a resistance into a temperature |
| 13 | Transistor Switch | A small current controls a large current |
| 14 | PWM Control | Duty cycle, resolution and averaging |
| 15 | Mini Electronic Alarm | A first complete device: sensor + output + state |
