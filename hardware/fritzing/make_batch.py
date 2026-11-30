# -*- coding: utf-8 -*-
"""
Batch wiring diagrams for the remaining lessons of chapter 1.

Reuses the helpers that already produce the LED diagram (make_fzz.py) and generalises the
part that was lesson specific: several components and several wires per circuit, each wire
matched to the path Fritzing drew by its end point, labels per component.

Usage:  python make_batch.py traffic_light [more names ...]
"""
import os, re, sys, zipfile, subprocess
import make_fzz as M

SIGNALS = ["#f28a00", "#2e9e4f", "#8e5bd0", "#c9a227"]   # one colour per signal wire
CELL = 60.0                     # six breadboard columns between two component cells

# header row of our board, top to bottom: D1 D0 D2 D3 D4 D5 D6 D7 D8 D9 D10 D11 D12 GND
HDR = ["D1", "D0", "D2", "D3", "D4", "D5", "D6", "D7", "D8", "D9", "D10", "D11", "D12", "GND"]
# the right hand header row of the board (connector14 .. connector27)
HDR_R = ["B1", "A7", "A6", "A5", "A4", "A3", "A2", "A1", "A0", "B0", "D13", "3V3", "5V", "GND"]
GND_IDX = 13


def padinfo(pin_name):
    """(index in its header row, connector id of our part) for a pin name."""
    if pin_name in HDR:
        i = HDR.index(pin_name)
        return i, f"connector{i}"
    i = HDR_R.index(pin_name)
    return i, f"connector{14 + i}"


def led_cell(k):
    """Resistor + LED of one cell, all offsets from the reference sketch."""
    dx = CELL * k
    return {
        "res_tl": (M.RES_TL[0] + dx, M.RES_TL[1]),
        "res_holes": (f"pin{35 + 6 * k}F", f"pin{39 + 6 * k}F"),
        "led_tl": (M.LED_TL[0] + dx, M.LED_TL[1]),
        "led_holes": (f"pin{34 + 6 * k}H", f"pin{35 + 6 * k}H"),
        "signal_hole": (M.WIRE_END["d2"][0] + dx, M.WIRE_END["d2"][1]),      # pin39J
        "gnd_hole": (M.WIRE_END["gnd"][0] + dx, M.WIRE_END["gnd"][1]),       # pin34F
        "res_value": "220 \u03a9",
    }


CIRCUITS = {
    # 03 Traffic Light: three LEDs on D2/D3/D4, each through its own 220 ohm resistor
    "traffic_light": {"pins": ["D2", "D3", "D4"], "title": "wiring_traffic_light"},
    # 04 Push Button / 05 Toggle Switch: LED branch + switch to GND + 10 k pull-up to 3V3
    # (the sketch keeps INPUT_PULLUP, the external resistor is drawn as well)
    "button_led": {"kind": "divider", "title": "wiring_button_led",
                   "parts": [
                       (M.RES_MODULE_HINT, M.RES_TL,
                        [("connector0", "pin35F"), ("connector1", "pin39F")], M.RES_TRANSFORM),
                       ("5mmColorLEDModuleID", M.LED_TL,
                        [("connector0", "pin34H"), ("connector1", "pin35H")]),
                       # pull-up: one leg on the button's column (43), the other on pin39J
                       (M.RES_MODULE_HINT, (349.32, 39.30),
                        [("connector0", "pin43J"), ("connector1", "pin39J")], M.RES_TRANSFORM),
                       ("button12x12_ef870c5789ce4273326c97224a5738fa_6", (383.207, 27.8766),
                        [("connector0", "pin43J"), ("connector1", "pin46J")]),
                   ],
                   "wires": [("GND", (306.0, 81.0)), ("D2", (351.0, 45.0)),
                             ("3V3", (352.07, 45.0)), ("D5", (387.0, 45.0)),
                             ("GND", (414.0, 45.0))],
                   "labels": [(333.0, 81.0, "220 \u03a9"), (300.0, 63.0, "\u2212"),
                              (321.0, 63.0, "+"), (369.0, 31.0, "10 k\u03a9")]},
    "tilt_switch_led": {"kind": "divider", "title": "wiring_tilt_switch_led",
                        "parts": [
                            (M.RES_MODULE_HINT, M.RES_TL,
                             [("connector0", "pin35F"), ("connector1", "pin39F")],
                             M.RES_TRANSFORM),
                            ("5mmColorLEDModuleID", M.LED_TL,
                             [("connector0", "pin34H"), ("connector1", "pin35H")]),
                            (M.RES_MODULE_HINT, (403.32, 39.30),
                             [("connector0", "pin48J"), ("connector1", "pin45J")],
                             M.RES_TRANSFORM),
                            ("Tilt Switch-black_193e8aede046141070213a80049a68ef_6",
                             (427.605, -11.1055),
                             [("connector0", "pin48J"), ("connector1", "pin49J")]),
                        ],
                        "wires": [("GND", (306.0, 81.0)), ("D2", (351.0, 45.0)),
                                  ("3V3", (406.07, 45.0)), ("D5", (441.0, 45.0)),
                                  ("GND", (451.0, 45.0))],
                        "labels": [(333.0, 81.0, "220 \u03a9"), (300.0, 63.0, "\u2212"),
                                   (321.0, 63.0, "+"), (423.0, 31.0, "10 k\u03a9")]},
    # 07 RGB Color Mixer: one common cathode RGB LED, no resistors in this circuit
    "rgb_led": {"kind": "divider", "title": "wiring_rgb_led",
                "sensor": ("d4d5af9700923b8a114f57961f29a8a0ColorLEDModuleID", (331.65, -21.94),
                           [("connector0", "pin37J"), ("connector1", "pin38J"),
                            ("connector2", "pin39J"), ("connector3", "pin40J")]),
                "wires": [("D3", (333.0, 45.0)), ("D5", (351.0, 45.0)),
                          ("D6", (360.0, 45.0)), ("GND", (342.0, 45.0))]},
    # 10 Potentiometer Dimmer / 14 PWM Control: pot on 3V3/A0/GND plus the LED branch of 02
    "potentiometer_led": {"kind": "divider", "title": "wiring_potentiometer_led",
                          "parts": [
                              ("potentiometer_SF1_b85acfceb61106b22cfaf99dd004f288_3",
                               (343.583, 52.9373),
                               [("connector0", "pin39G"), ("connector1", "pin40H"),
                                ("connector2", "pin41G")]),
                              (M.RES_MODULE_HINT, (222.75, 75.2988),
                               [("connector0", "pin25F"), ("connector1", "pin29F")],
                               M.RES_TRANSFORM),
                              ("5mmColorLEDModuleID", (210.339, -4.2786),
                               [("connector0", "pin24H"), ("connector1", "pin25H")]),
                          ],
                          # the LED's ground wire must come first: the export offset is taken
                          # from the first ground wire
                          "wires": [("GND", (216.0, 81.0)), ("D2", (261.0, 45.0)),
                                    ("3V3", (351.0, 72.0)), ("A0", (360.0, 63.0)),
                                    ("GND", (369.0, 72.0))],
                          "labels": [(243.0, 81.0, "220 \u03a9"), (210.0, 63.0, "\u2212"),
                                     (231.0, 63.0, "+")]},
    # 08 Make Some Noise: buzzer driven by an S8050, base through a 1 k resistor from D8
    "buzzer_transistor": {"kind": "divider", "title": "wiring_buzzer_transistor",
                          "parts": [
                              ("NPN-to92-ebc", (349.691, 5.93144),
                               [("connector0", "pin39J"), ("connector1", "pin40J"),
                                ("connector2", "pin41J")]),
                              (M.RES_MODULE_HINT, (321.819, 48.2988),
                               [("connector1", "pin36I"), ("connector0", "pin40I")],
                               M.RES_TRANSFORM),
                              # 2 pin buzzer: pins are 30.2 units apart, connector0 sits
                              # (10.62, 25.55) from the part origin; the - leg shares the
                              # column of the collector (pin41I/J)
                              ("buzzer_sf_13e78eeefe13281a5a713d1b06a5baaa_3", (358.38, 28.45),
                               [("connector0", "pin41I"), ("connector1", "pin44I")]),
                          ],
                          "wires": [("GND", (351.0, 45.0)), ("D8", (324.0, 54.0)),
                                    ("3V3", (399.2, 54.0))],
                          "labels": [(342.0, 54.0, "1 k\u03a9")]},
    # 15 Mini Electronic Alarm: tilt switch on D5 plus the same buzzer/transistor stage
    "alarm": {"kind": "divider", "title": "wiring_alarm",
              "parts": [
                  ("NPN-to92-ebc", (349.691, 5.93144),
                   [("connector0", "pin39J"), ("connector1", "pin40J"),
                    ("connector2", "pin41J")]),
                  (M.RES_MODULE_HINT, (321.819, 48.2988),
                   [("connector1", "pin36I"), ("connector0", "pin40I")],
                   M.RES_TRANSFORM),
                  ("buzzer_sf_13e78eeefe13281a5a713d1b06a5baaa_3", (358.38, 28.45),
                   [("connector0", "pin41I"), ("connector1", "pin44I")]),
                  # the tilt switch is moved two columns to the right so that the pull-up
                  # resistor does not touch the buzzer body
                  ("Tilt Switch-black_193e8aede046141070213a80049a68ef_6", (445.605, -11.1055),
                   [("connector0", "pin51J"), ("connector1", "pin52J")]),
                  # 10 k pull-up for the switch pin, on the same node as the switch leg
                  (M.RES_MODULE_HINT, (421.32, 39.30),
                   [("connector0", "pin51J"), ("connector1", "pin47J")], M.RES_TRANSFORM),
              ],
              "wires": [("GND", (351.0, 45.0)), ("D8", (324.0, 54.0)),
                        ("3V3", (399.2, 54.0)), ("D5", (459.0, 45.0)),
                        ("GND", (468.0, 45.0)), ("3V3", (424.07, 45.0))],
              "labels": [(342.0, 54.0, "1 k\u03a9"), (441.0, 31.0, "10 k\u03a9")]},
    # 09 Mini Piano: buzzer stage of lesson 08 plus three buttons on D5/D6/D7
    "piano": {"kind": "divider", "title": "wiring_piano",
              "parts": [
                  ("NPN-to92-ebc", (349.691, 5.93144),
                   [("connector0", "pin39J"), ("connector1", "pin40J"),
                    ("connector2", "pin41J")]),
                  (M.RES_MODULE_HINT, (321.819, 48.2988),
                   [("connector1", "pin36I"), ("connector0", "pin40I")],
                   M.RES_TRANSFORM),
                  ("buzzer_sf_13e78eeefe13281a5a713d1b06a5baaa_3", (358.38, 28.45),
                   [("connector0", "pin41I"), ("connector1", "pin44I")]),
                  # buttons: the sketch's own placement sits with leg0 at +3.79/+17.12 from
                  # the origin and leg1 27 units to the right
                  ("button12x12_ef870c5789ce4273326c97224a5738fa_6", (383.207, 27.8766),
                   [("connector0", "pin43J"), ("connector1", "pin46J")]),
                  ("button12x12_ef870c5789ce4273326c97224a5738fa_6", (230.21, 27.8766),
                   [("connector0", "pin26J"), ("connector1", "pin29J")]),
                  # the signal leg of this button is its right hand leg (column 33) so that its
                  # pull-up can reach the free column 37 instead of column 26 (button 2)
                  ("button12x12_ef870c5789ce4273326c97224a5738fa_6", (266.21, 27.8766),
                   [("connector1", "pin33J"), ("connector0", "pin30J")]),
                  # one 10 k pull-up per button, in the empty row G, each with a leg on the
                  # column of the button's signal leg (same node)
                  (M.RES_MODULE_HINT, (349.32, 66.30),
                   [("connector0", "pin43G"), ("connector1", "pin39G")], M.RES_TRANSFORM),
                  (M.RES_MODULE_HINT, (196.32, 66.30),
                   [("connector0", "pin26G"), ("connector1", "pin22G")], M.RES_TRANSFORM),
                  (M.RES_MODULE_HINT, (294.25, 66.30),
                   [("connector1", "pin33G"), ("connector0", "pin37G")], M.RES_TRANSFORM),
              ],
              "wires": [("GND", (351.0, 45.0)), ("D8", (324.0, 54.0)),
                        ("3V3", (399.2, 54.0)),
                        ("D5", (387.0, 45.0)), ("GND", (414.0, 45.0)),
                        ("D6", (234.0, 45.0)), ("GND", (261.0, 45.0)),
                        ("D7", (297.0, 45.0)), ("GND", (270.0, 45.0)),
                        ("3V3", (352.07, 72.0)), ("3V3", (199.07, 72.0)),
                        ("3V3", (332.0, 72.0))],
              "labels": [(342.0, 54.0, "1 k\u03a9"), (369.0, 88.0, "10 k\u03a9"),
                         (216.0, 88.0, "10 k\u03a9"), (314.0, 88.0, "10 k\u03a9")]},
    # 13 Transistor Switch: 3V3 - 220R - LED - collector, emitter to GND, D6 - 1k - base,
    # D5 - button - GND.  The motor of the experiment section is not part of the circuit.
    "transistor_switch": {"kind": "divider", "title": "wiring_transistor_switch",
                          "parts": [
                              (M.RES_MODULE_HINT, M.RES_TL,
                               [("connector0", "pin35F"), ("connector1", "pin39F")],
                               M.RES_TRANSFORM),
                              ("5mmColorLEDModuleID", M.LED_TL,
                               [("connector0", "pin34H"), ("connector1", "pin35H")]),
                              # E/B/C one column apart; the collector shares the column of the
                              # LED cathode (34) and the base the column of the 1 k resistor
                              ("NPN-to92-ebc", (286.69, 5.93),
                               [("connector0", "pin32J"), ("connector1", "pin33J"),
                                ("connector2", "pin34J")]),
                              (M.RES_MODULE_HINT, (294.82, 48.30),
                               [("connector1", "pin33I"), ("connector0", "pin37I")],
                               M.RES_TRANSFORM),
                              ("button12x12_ef870c5789ce4273326c97224a5738fa_6",
                               (383.207, 27.8766),
                               [("connector0", "pin43J"), ("connector1", "pin46J")]),
                              # 10 k pull-up for the button pin, on the same node as the button
                              (M.RES_MODULE_HINT, (349.32, 39.30),
                               [("connector0", "pin43J"), ("connector1", "pin39J")],
                               M.RES_TRANSFORM),
                          ],
                          "wires": [("GND", (288.0, 45.0)), ("3V3", (356.0, 81.0)),
                                    ("D6", (333.0, 54.0)), ("D5", (387.0, 45.0)),
                                    ("GND", (414.0, 45.0)), ("3V3", (352.07, 45.0))],
                          "labels": [(336.0, 81.0, "220 \u03a9"), (315.0, 54.0, "1 k\u03a9"),
                                     (300.0, 63.0, "\u2212"), (321.0, 63.0, "+"),
                                     (369.0, 31.0, "10 k\u03a9")]},
    # 11 Light Sensor / 12 Thermistor: a voltage divider into A0, no LED
    "photoresistor": {"kind": "divider", "title": "wiring_photoresistor",
                      "sensor": ("2010BBCD20113PhotocellModuleID", (357.902, 50.6475),
                                 [("connector0", "pin40H"), ("connector1", "pin43H")]),
                      "res": ((384.25, 51.70),
                              [("connector1", "pin43H"), ("connector0", "pin46H")]),
                      "wires": [("3V3", (359.2, 57.4)), ("A0", (387.0, 57.4)),
                                ("GND", (421.9, 57.4))],
                      "label": ((387.0 + 421.9) / 2.0, 57.4, "10 k\u03a9")},
    "thermistor": {"kind": "divider", "title": "wiring_thermistor",
                   "sensor": ("2012BCEC1FBThermistorModuleID", (367.65, 7.875),
                              [("connector0", "pin41J"), ("connector1", "pin43J")]),
                   "res": ((384.25, 22.87),
                           [("connector1", "pin43J"), ("connector0", "pin46J")]),
                   "wires": [("3V3", (368.99, 28.57)), ("A0", (387.0, 28.57)),
                             ("GND", (421.9, 28.57))],
                   "label": ((387.0 + 421.9) / 2.0, 28.57, "10 k\u03a9")},
    # 06 breathing LED and 02 blink reuse the existing diagram, they are not listed here
}


# ------------------------------------------------------------------ sketch
_BUNDLED = None


def bundled_ids():
    """moduleIds of the parts that ship with Fritzing (its batch export draws those)."""
    global _BUNDLED
    if _BUNDLED is None:
        import glob
        ids = set()
        root = os.path.dirname(M.FZ_CORE)
        for p in glob.glob(os.path.join(root, "*", "*.fzp")) + \
                 glob.glob(os.path.join(root, "*", "*", "*.fzp")):
            try:
                mm = re.search(r'moduleId="([^"]*)"',
                               open(p, encoding="utf-8", errors="replace").read())
                if mm:
                    ids.add(mm.group(1))
            except Exception:
                pass
        _BUNDLED = ids
        print(f"   Fritzing's own library: {len(ids)} part ids")
    return _BUNDLED


def build(name):
    spec = CIRCUITS[name]
    cells = [led_cell(k) for k in range(len(spec.get("pins", [])))]
    mid, names, members = M.load_part(M.PARTZIP)
    path = M.install(mid, members)
    bb_id, led_id = M.core_mid("breadboard2.fzp"), M.core_mid("LED-generic-5mm.fzp")
    res_fzp, res_id, res_svg = M.find_in_library(M.RES_MODULE_HINT)

    mi_bb, mi_mine = 1, 2
    n_extra = 2 if spec.get("switch") else 0
    mi_res = [3 + 2 * k for k in range(len(cells))]
    mi_led = [4 + 2 * k for k in range(len(cells))]
    mi_sw = 3 + 2 * len(cells)
    mi_sig = [3 + 2 * len(cells) + n_extra + k for k in range(len(cells))]
    mi_gnd = [3 + 3 * len(cells) + n_extra + k for k in range(len(cells))]
    mi_sw_sig = 3 + 2 * len(cells) if n_extra else None
    mi_sw_gnd = 4 + 2 * len(cells) if n_extra else None

    def pad(pin_name):
        idx, _c = padinfo(pin_name)
        return (M.BRD_TL[0] + M.BRD_HDR_X, M.BRD_TL[1] + M.BRD_HDR_Y0 + idx * 10)

    inst = []
    bb_conn = []
    for k, c in enumerate(cells):
        bb_conn += [(c["res_holes"][0], [(mi_res[k], "connector0", "breadboard")]),
                    (c["res_holes"][1], [(mi_res[k], "connector1", "breadboard")]),
                    (c["led_holes"][1], [(mi_led[k], "connector1", "breadboard")]),
                    (c["led_holes"][0], [(mi_led[k], "connector0", "breadboard")]),
                    (c["signal_hole"][1] and f"pin{39 + 6 * k}J",
                     [(mi_sig[k], "connector1", "breadboardWire")]),
                    (c["gnd_hole"][1] and f"pin{34 + 6 * k}F",
                     [(mi_gnd[k], "connector1", "breadboardWire")])]
    # de-duplicate: the first ground wire is listed twice above
    seen, bb_final = set(), []
    for hole, links in bb_conn:
        if hole in seen:
            continue
        seen.add(hole)
        bb_final.append((hole, links))
    inst.append(M.part_instance(bb_id, ":/resources/parts/core/breadboard2.fzp", mi_bb,
                                M.BB_TL, bb_final, layer="breadboardbreadboard"))
    for k, c in enumerate(cells):
        inst.append(M.part_instance(res_id, res_fzp.replace("\\", "/"), mi_res[k], c["res_tl"], [
            ("connector0", [(mi_bb, c["res_holes"][0], "breadboardbreadboard")]),
            ("connector1", [(mi_bb, c["res_holes"][1], "breadboardbreadboard")]),
        ], transform=M.RES_TRANSFORM))
        inst.append(M.part_instance(led_id, ":/resources/parts/core/LED-generic-5mm.fzp", mi_led[k],
                                    c["led_tl"], [
            ("connector0", [(mi_bb, c["led_holes"][0], "breadboardbreadboard")]),
            ("connector1", [(mi_bb, c["led_holes"][1], "breadboardbreadboard")]),
        ]))
    mine_links = [(mi_sig[k], "connector0", "breadboardWire") for k in range(len(cells))]
    mine_links += [(mi_gnd[k], "connector0", "breadboardWire") for k in range(len(cells))]
    inst.append(M.part_instance(mid, path, mi_mine, M.BRD_TL,
                                [(f"connector{HDR.index(p)}", [l]) for p, l in
                                 zip(spec.get("pins", []) + (["GND"] if spec.get("pins") else []),
                                     mine_links)]))
    for k, c in enumerate(cells):
        inst.append(M.wire_instance(mi_sig[k], pad(spec["pins"][k]), c["signal_hole"],
                                    SIGNALS[k % len(SIGNALS)],
                                    (mi_mine, f"connector{HDR.index(spec['pins'][k])}",
                                     "breadboardbreadboard"),
                                    (mi_bb, f"pin{39 + 6 * k}J", "breadboardbreadboard")))
        inst.append(M.wire_instance(mi_gnd[k], pad("GND"), c["gnd_hole"], M.COLOR_GND,
                                    (mi_mine, f"connector{GND_IDX}", "breadboardbreadboard"),
                                    (mi_bb, f"pin{34 + 6 * k}F", "breadboardbreadboard")))
    if spec.get("switch"):
        sw_hint, sw_tl, sw_h1, sw_h2, sw_pin = spec["switch"]
        sw_fzp, sw_id, _svg = M.find_in_library(sw_hint)
        n1 = int(round(34 + (sw_h1[0] - 301) / 10))
        n2 = int(round(34 + (sw_h2[0] - 301) / 10))
        inst.append(M.part_instance(sw_id, sw_fzp.replace("\\", "/"), mi_sw, sw_tl, [
            ("connector0", [(mi_bb, f"pin{n1}J", "breadboardbreadboard")]),
            ("connector1", [(mi_bb, f"pin{n2}J", "breadboardbreadboard")]),
        ]))
        inst.append(M.wire_instance(mi_sw_sig, pad(sw_pin), sw_h1, SIGNALS[1 % len(SIGNALS)],
                                    (mi_mine, f"connector{HDR.index(sw_pin)}", "breadboardbreadboard"),
                                    (mi_bb, f"pin{n1}J", "breadboardbreadboard")))
        inst.append(M.wire_instance(mi_sw_gnd, pad("GND"), sw_h2, M.COLOR_GND,
                                    (mi_mine, f"connector{GND_IDX}", "breadboardbreadboard"),
                                    (mi_bb, f"pin{n2}J", "breadboardbreadboard")))
        print(f"   switch {sw_id} on pin{n1}J / pin{n2}J, {sw_pin} + GND")
    if spec.get("kind") == "divider":
        inst = [M.part_instance(bb_id, ":/resources/parts/core/breadboard2.fzp", mi_bb, M.BB_TL,
                                [], layer="breadboardbreadboard")]
        idx = 3
        # a list of parts, each (hint, top left, [(connector, hole)], [transform])
        for desc in (spec.get("parts") or ([spec["sensor"]] if spec.get("sensor") else [])):
            h, tl, conns = desc[0], desc[1], desc[2]
            tr = desc[3] if len(desc) > 3 else None
            p_fzp, p_mid, _svg = M.find_in_library(h)
            inst.append(M.part_instance(p_mid, p_fzp.replace("\\", "/"), idx, tl,
                                        [(cid, [(mi_bb, hole, "breadboardbreadboard")])
                                         for cid, hole in conns], transform=tr))
            idx += 1
        if spec.get("res") and not spec.get("parts"):
            r_tl, r_conn = spec["res"]
            inst.append(M.part_instance(res_id, res_fzp.replace("\\", "/"), idx, r_tl,
                                        [(cid, [(mi_bb, hole, "breadboardbreadboard")])
                                         for cid, hole in r_conn], transform=M.RES_TRANSFORM))
            idx += 1
        cols = {"3V3": "#e5352b", "5V": "#e5352b", "GND": M.COLOR_GND}
        for p in ("A0", "D2", "D3", "D4", "D5", "D6", "D7", "D8", "D9", "D10", "D11", "D12"):
            cols.setdefault(p, SIGNALS[("D2 D3 D4 D5 D6 D7 D8 D9 D10 D11 D12 A0".split().index(p)) % 4])
        links, wires = [], []
        for n, (padpin, hole_xy) in enumerate(spec["wires"]):
            mi = idx + n
            hole_n = int(round(hole_xy[0] / 9.0))          # one hole column is 9 units
            row = "JIHGF"[int(round((hole_xy[1] - 45) / 9.0))]
            _idx, connid = padinfo(padpin)
            links.append((connid, [(mi, "connector0", "breadboardWire")]))
            wires.append(M.wire_instance(mi, pad(padpin), hole_xy, cols[padpin],
                                         (mi_mine, connid, "breadboardbreadboard"),
                                         (mi_bb, f"pin{hole_n}{row}", "breadboardbreadboard")))
        inst.append(M.part_instance(mid, path, mi_mine, M.BRD_TL, links))
        inst += wires
        print(f"   divider: {len(spec['wires'])} wires, {idx - 3} parts")
    body = ['<?xml version="1.0" encoding="UTF-8"?>', '<module fritzingVersion="1.0.3b">',
            ' <views>',
            '  <view name="breadboardView" backgroundColor="#ffffff" gridSize="0.1in" showGrid="1" alignToGrid="1" viewFromBelow="0" colorWiresByLength="0"/>',
            '  <view name="schematicView" backgroundColor="#ffffff" gridSize="0.1in" showGrid="1" alignToGrid="1" viewFromBelow="0"/>',
            '  <view name="pcbView" backgroundColor="#333333" gridSize="0.05in" showGrid="1" alignToGrid="1" viewFromBelow="0"/>',
            ' </views>', ' <instances>'] + inst + [' </instances>', '</module>']
    tmp = os.path.join(M.WORK, "diag_" + name)
    os.makedirs(tmp, exist_ok=True)
    for f in os.listdir(tmp):
        os.remove(os.path.join(tmp, f))
    sketch = os.path.join(tmp, name + ".fzz")
    with zipfile.ZipFile(sketch, "w", zipfile.ZIP_DEFLATED) as z:
        z.writestr(name + ".fz", "\n".join(body).encode("utf-8"))
        for n, data in members:
            z.writestr(n, data)
    open(os.path.join(M.HERE, "wiring_" + name + ".fzz"), "wb").write(open(sketch, "rb").read())
    print(f"sketch: {name}.fzz", os.path.getsize(sketch), "bytes")
    return tmp, sketch, members


def export(folder, name):
    for f in [p for p in os.listdir(folder) if p.endswith(".svg")]:
        os.remove(os.path.join(folder, f))
    p = subprocess.Popen([M.FZ_EXE, "-svg", folder], stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    try:
        p.communicate(timeout=420)
    except subprocess.TimeoutExpired:
        p.kill()
    out = os.path.join(folder, name + "_breadboard.svg")
    if not os.path.exists(out):
        raise SystemExit("Fritzing produced no export for " + name)
    return out


# ------------------------------------------------------------------ compose
def compose(name, svg_path, out_svg, out_png):
    t = open(svg_path, encoding="utf-8", errors="replace").read()
    spec = CIRCUITS[name]
    cells = [led_cell(k) for k in range(len(spec.get("pins", [])))]
    W, H = [float(v) for v in re.search(r'viewBox="0 0 ([\d.]+) ([\d.]+)"', t).groups()]

    # every wire Fritzing drew, sorted by the x of its end point
    wires = []
    for m in re.finditer(r'<path d="(M[^"]*)" fill="none" stroke="(#[0-9a-fA-F]{6})"', t):
        nums = re.findall(r'(-?[\d.]+),(-?[\d.]+)', m.group(1))
        wires.append({"d": m.group(1), "colour": m.group(2).lower(),
                      "end": (float(nums[-1][0]), float(nums[-1][1]))})
    mine = [w for w in wires if w["colour"] in [c.lower() for c in SIGNALS]
            + [M.COLOR_GND.lower(), "#e5352b"]]
    mine.sort(key=lambda w: w["end"][0])
    gnd_ends = sorted([w["end"] for w in mine if w["colour"] == M.COLOR_GND.lower()])
    if not gnd_ends:
        raise SystemExit("no ground wire found in the export")
    gh = (min([h for p, h in spec["wires"] if p == "GND"], key=lambda h: h[0])
          if spec.get("kind") == "divider" else cells[0]["gnd_hole"])
    off_x = gnd_ends[0][0] - gh[0] * 10
    off_y = gnd_ends[0][1] - gh[1] * 10
    print(f"   offset from the ground wire: {off_x:.1f}, {off_y:.1f}")

    if spec.get("kind") == "divider":
        cols = {"3V3": "#e5352b", "A0": SIGNALS[0], "GND": M.COLOR_GND}
        for padpin, hole in spec["wires"]:
            ex, ey = hole[0] * 10 + off_x, hole[1] * 10 + off_y
            idx, _connid = padinfo(padpin)
            px = (M.BRD_TL[0] + M.BRD_HDR_X) * 10 + off_x
            py = (M.BRD_TL[1] + M.BRD_HDR_Y0 + idx * 10) * 10 + off_y
            best = min(mine, key=lambda w: abs(w["end"][0] - ex) + abs(w["end"][1] - ey))
            d = (f"M{px:.2f},{py:.2f}C{px - 120:.2f},{py - 70:.2f} "
                 f"{ex + 200:.2f},{ey - 120:.2f} {ex:.2f},{ey:.2f}")
            t = t.replace(best["d"], d)
            best["d"] = d
        font = ('font-family="Helvetica,Arial,sans-serif" font-weight="bold" '
                'stroke="#ffffff" stroke-width="10" paint-order="stroke"')
        for lx, ly, ltxt in (spec.get("labels") or
                             ([spec["label"]] if spec.get("label") else [])):
            t = t.replace("</svg>",
                          f'<text x="{lx * 10 + off_x:.1f}" y="{(ly - 14) * 10 + off_y:.1f}" '
                          f'{font} font-size="115" fill="#c62828" text-anchor="middle">'
                          f'{ltxt}</text>\n</svg>')

    # place our board (and nothing else: Fritzing draws the components itself)
    with zipfile.ZipFile(M.PARTZIP) as z:
        bn = [n for n in z.namelist() if "_breadboard.svg" in n][0]
        bs = z.read(bn).decode("utf-8")
    tmp = os.path.join(M.WORK, "_board_batch.svg")
    open(tmp, "w", encoding="utf-8").write(bs)
    groups = M.svg_group(tmp, M.BRD_TL, off_x, off_y, "ourexpansionboard")
    # components of a divider circuit that live in the user library have to be added here
    # as well - Fritzing's batch export only draws the parts of its own library
    for desc in (spec.get("parts") or ([spec["sensor"]] if spec.get("sensor") else [])):
        h, tl = desc[0], desc[1]
        p_fzp, p_mid, p_svg = M.find_in_library(h)
        if p_mid not in bundled_ids():
            groups += "\n" + M.svg_group(p_svg, tl, off_x, off_y,
                                         "part_" + re.sub(r"\W", "_", h[:16]))
            print(f"   component composited by hand: {h[:40]}")
    # any other part Fritzing skipped (library parts are not in its bundled database)
    if spec.get("switch"):
        sw_hint, sw_tl, _h1, _h2, _pin = spec["switch"]
        sw_fzp, _mid, sw_svg = M.find_in_library(sw_hint)
        # Fritzing's batch export only draws parts of its own bundled library; everything
        # that lives in the user library (ours, the downloaded buttons and switches) has to
        # be put into the picture here
        drawn = not os.path.abspath(sw_fzp).lower().startswith(os.path.abspath(M.FZ_USER).lower())
        print(f"   switch in Fritzing's own library (drawn by it): {drawn}")
        if not drawn:
            groups += "\n" + M.svg_group(sw_svg, sw_tl, off_x, off_y, "ourswitch")

    # rewrite each wire: start on our pad, end on the hole Fritzing used
    for k, c in enumerate(cells):
        for kind, hole, padpin, colour in (
                ("sig", c["signal_hole"], spec["pins"][k], SIGNALS[k % len(SIGNALS)]),
                ("gnd", c["gnd_hole"], "GND", M.COLOR_GND)):
            ex, ey = hole[0] * 10 + off_x, hole[1] * 10 + off_y
            idx = HDR.index(padpin)
            px = (M.BRD_TL[0] + M.BRD_HDR_X) * 10 + off_x
            py = (M.BRD_TL[1] + M.BRD_HDR_Y0 + idx * 10) * 10 + off_y
            best = min(mine, key=lambda w: abs(w["end"][0] - ex) + abs(w["end"][1] - ey))
            if kind == "sig":
                d = (f"M{px:.2f},{py:.2f}C{px - 120:.2f},{py - 70:.2f} "
                     f"{ex + 200:.2f},{ey - 130:.2f} {ex:.2f},{ey:.2f}")
            else:
                low = ey + 190
                d = (f"M{px:.2f},{py:.2f}C{px - 130:.2f},{py + 70:.2f} "
                     f"{px - 300:.2f},{low:.2f} {ex + 160:.2f},{low:.2f}"
                     f"L{ex:.2f},{low:.2f}L{ex:.2f},{ey:.2f}")
            t = t.replace(best["d"], d)
            best["d"] = d

    if spec.get("switch"):
        _h, _tl, sw_h1, sw_h2, sw_pin = spec["switch"]
        for hole, padpin, colour in ((sw_h1, sw_pin, SIGNALS[1 % len(SIGNALS)]),
                                     (sw_h2, "GND", M.COLOR_GND)):
            ex, ey = hole[0] * 10 + off_x, hole[1] * 10 + off_y
            idx = HDR.index(padpin)
            px = (M.BRD_TL[0] + M.BRD_HDR_X) * 10 + off_x
            py = (M.BRD_TL[1] + M.BRD_HDR_Y0 + idx * 10) * 10 + off_y
            best = min(mine, key=lambda w: abs(w["end"][0] - ex) + abs(w["end"][1] - ey))
            d = (f"M{px:.2f},{py:.2f}C{px - 120:.2f},{py + 70:.2f} "
                 f"{ex + 200:.2f},{ey + 150:.2f} {ex:.2f},{ey:.2f}")
            t = t.replace(best["d"], d)
            best["d"] = d

    # labels: polarity beside each LED, value above each resistor
    font = ('font-family="Helvetica,Arial,sans-serif" font-weight="bold" '
            'stroke="#ffffff" stroke-width="10" paint-order="stroke"')
    labels = ""
    for k, c in enumerate(cells):
        gx = c["gnd_hole"][0] * 10 + off_x
        gy = c["gnd_hole"][1] * 10 + off_y
        cx = (c["signal_hole"][0] * 10 + off_x + c["gnd_hole"][0] * 10 + off_x) / 2 + 45
        labels += (f'<text x="{gx - 45:.1f}" y="{gy - 330:.1f}" {font} font-size="130" '
                   f'fill="#c62828" text-anchor="end">&#8722;</text>'
                   f'<text x="{gx + 86 + 45:.1f}" y="{gy - 330:.1f}" {font} font-size="130" '
                   f'fill="#c62828">+</text>'
                   f'<text x="{cx:.1f}" y="{gy - 135:.1f}" {font} font-size="115" '
                   f'fill="#c62828" text-anchor="middle">{c["res_value"]}</text>')
    t = t.replace("</svg>", labels + "\n</svg>")

    i = t.find('<g id="watermark"')
    if i >= 0:
        depth, j = 0, i
        while True:
            o, c2 = t.find("<g", j + 1), t.find("</g>", j + 1)
            if c2 < 0:
                break
            if 0 <= o < c2:
                depth += 1
                j = o
            elif depth:
                depth -= 1
                j = c2
            else:
                j = c2 + 4
                break
        t = t[:i] + t[j:]

    low = t.lower()
    pos = [low.find(c.lower()) for c in SIGNALS + [M.COLOR_GND]]
    pos = [p for p in pos if p > 0]
    if pos:
        cut = t.rfind("<g ", 0, min(pos))
        t = t[:cut] + groups + "\n" + t[cut:]

    bb_w, bb_h = M.part_size_mm(os.path.join(M.FZ_CORE, "breadboard2.fzp"))
    x0 = min(M.BB_TL[0], M.BRD_TL[0]) * 10 + off_x - 60
    x1 = M.BRD_TL[0] * 10 + off_x + 65.0 * M.U * 10 + 60
    y0 = min(M.BB_TL[1], M.BRD_TL[1]) * 10 + off_y - 60
    y1 = max(M.BB_TL[1] + bb_h * M.U, M.BRD_TL[1] + 68.0 * M.U) * 10 + off_y + 60
    t = re.sub(r'viewBox="0 0 [\d.]+ [\d.]+"',
               f'viewBox="{x0:.1f} {y0:.1f} {x1 - x0:.1f} {y1 - y0:.1f}"', t, count=1)
    t = re.sub(r'width="[\d.]+in"', f'width="{(x1 - x0) / 1000:.5f}in"', t, count=1)
    t = re.sub(r'height="[\d.]+in"', f'height="{(y1 - y0) / 1000:.5f}in"', t, count=1)
    open(out_svg, "w", encoding="utf-8").write(t)
    subprocess.run([M.CHROME, "--headless=new", "--disable-gpu", "--hide-scrollbars",
                    "--force-device-scale-factor=3", f"--screenshot={out_png}",
                    f"--window-size={int((x1 - x0) / 1000 * 96)},{int((y1 - y0) / 1000 * 96)}",
                    "file:///" + out_svg.replace("\\", "/")], capture_output=True)
    print("wrote:", out_png, os.path.getsize(out_png) if os.path.exists(out_png) else "FAILED")


if __name__ == "__main__":
    for wanted in (sys.argv[1:] or ["traffic_light"]):
        title = CIRCUITS[wanted]["title"]
        folder, sketch, _ = build(wanted)
        svg = export(folder, wanted)
        os.makedirs(M.OUT_WIRING, exist_ok=True)
        compose(wanted, svg, os.path.join(M.OUT_WIRING, title + ".svg"),
                os.path.join(M.OUT_WIRING, title + ".png"))
