# -*- coding: utf-8 -*-
"""
Generate the Fritzing part for the Nano ESP32 Camera Extension board.

Layout follows the WROOM based part of the same family that already ships in the
Fritzing library (ESP32-Camera-Extensiton): a screw terminal block per side plus the
header row next to it, both carrying the same 14 signals.

Geometry (mm), all derived from the prototype photo and the existing part:
  board 65.0 x 68.0 mm
  screw terminals  14 positions @ 3.5 mm, 49.1 mm long, vertically centred
  header rows      14 positions @ 2.54 mm, 35.6 mm long, vertically centred
  the header row is the primary place where the user plugs wires in
"""
import os, zipfile, hashlib

OUT_DIR = r"F:\0000000-AAAAAAA-项目文件\NanoESP32\NanoESP32-rtd-20261008\nanoesp32\hardware\fritzing"
PART_NAME = "Nano ESP32 Camera Extension"
VER = 1

# ---------------------------------------------------------------- geometry (mm)
BW, BH = 65.0, 68.0

TERM_W, TERM_H = 8.4, 49.1
TERM_PITCH = 3.5
TERM_X_L, TERM_X_R = 5.7, BW - 5.7
TERM_TOP = round((BH - TERM_H) / 2.0, 2)            # 9.45
TERM_FIRST_Y = TERM_TOP + 1.85                      # 11.30

HDR_PITCH = 2.54
HDR_N = 14
HDR_X_L, HDR_X_R = 14.85, BW - 14.85
HDR_W = 2.5
HDR_FIRST_Y = BH / 2.0 - (HDR_N - 1) * HDR_PITCH / 2.0    # 17.49

LABEL_X_L, LABEL_X_R = 10.1, BW - 10.1

NANO_X, NANO_W = 23.6, 17.8
NANO_Y, NANO_H = 25.5, 42.0

J3 = ["D1", "D0", "D2", "D3", "D4", "D5", "D6", "D7",
      "D8", "D9", "D10", "D11", "D12", "GND"]
J4 = ["B1", "A7", "A6", "A5", "A4", "A3", "A2", "A1",
      "A0", "B0", "D13", "3V3", "5V", "GND"]

# connector id allocation:
#   0..13   left header row   (primary connection point)
#   14..27  right header row
#   28..41  J3 screw terminals
#   42..55  J4 screw terminals
CONNECTORS = []          # (id, name, group, x, y)
for i, lab in enumerate(J3):
    CONNECTORS.append((i, lab, "J3H", HDR_X_L, HDR_FIRST_Y + i * HDR_PITCH))
for i, lab in enumerate(J4):
    CONNECTORS.append((14 + i, lab, "J4H", HDR_X_R, HDR_FIRST_Y + i * HDR_PITCH))
for i, lab in enumerate(J3):
    CONNECTORS.append((28 + i, lab, "J3", TERM_X_L, TERM_FIRST_Y + i * TERM_PITCH))
for i, lab in enumerate(J4):
    CONNECTORS.append((42 + i, lab, "J4", TERM_X_R, TERM_FIRST_Y + i * TERM_PITCH))

GROUP_DESC = {
    "J3H": "J3 header pin", "J4H": "J4 header pin",
    "J3": "J3 screw terminal", "J4": "J4 screw terminal",
}
SIGNAL_DESC = {"GND": "GND", "3V3": "3.3 V supply", "5V": "5 V supply (USB powered)"}


SC = 100.0 / 25.4        # svg user units per mm (1 unit = 1/100 inch)


def esc(s):
    return s.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;")


# ---------------------------------------------------------------- breadboard svg
def breadboard_svg():
    p = []
    p.append('<?xml version="1.0" encoding="UTF-8" standalone="no"?>')
    p.append('<svg xmlns="http://www.w3.org/2000/svg" version="1.1" '
             f'width="{BW / 25.4:.7f}in" height="{BH / 25.4:.7f}in" '
             f'viewBox="0 0 {BW * SC:.5f} {BH * SC:.5f}" id="breadboard">'
             f'<g transform="scale({SC:.9f})">')
    p.append(f'  <desc id="desc1"><referenceFile>{PART_NAME}_breadboard.svg</referenceFile></desc>')

    # board and mounting holes
    p.append(f'  <rect id="board" x="0" y="0" width="{BW}" height="{BH}" rx="3" ry="3" '
             'fill="#1a1a1a" stroke="#0d0d0d" stroke-width="0.4"/>')
    for hx, hy in ((4.0, 4.0), (BW - 4.0, 4.0), (4.0, BH - 4.0), (BW - 4.0, BH - 4.0)):
        p.append(f'  <circle cx="{hx}" cy="{hy}" r="2.1" fill="#0a0a0a" stroke="#c9a227" stroke-width="0.9"/>')
        p.append(f'  <circle cx="{hx}" cy="{hy}" r="1.1" fill="#0a0a0a"/>')

    # pin designations of the header rows, printed inboard and aligned with the 2.54 mm
    # grid of the headers, so that a wire can be plugged into the right pin directly
    for i in range(HDR_N):
        cy = HDR_FIRST_Y + i * HDR_PITCH + 0.6
        p.append(f'  <text x="{HDR_X_L + HDR_W / 2 + 1.0:.2f}" y="{cy:.2f}" '
                 'font-family="Helvetica,Arial,sans-serif" font-size="1.8" '
                 f'fill="#dcdcdc">{esc(J3[i])}</text>')
        p.append(f'  <text x="{HDR_X_R - HDR_W / 2 - 1.0:.2f}" y="{cy:.2f}" '
                 'font-family="Helvetica,Arial,sans-serif" font-size="1.8" '
                 f'fill="#dcdcdc" text-anchor="end">{esc(J4[i])}</text>')

    # the two header rows the user connects to: black sockets with gold pads
    for cx in (HDR_X_L, HDR_X_R):
        p.append(f'  <rect x="{cx - HDR_W / 2:.2f}" y="{HDR_FIRST_Y - 1.6:.2f}" width="{HDR_W}" '
                 f'height="{(HDR_N - 1) * HDR_PITCH + 3.2:.2f}" rx="0.4" fill="#151515" stroke="#4a4a4a" stroke-width="0.35"/>')

    for cid, lab, grp, cx, cy in CONNECTORS:
        if grp.endswith("H"):
            p.append(f'  <rect id="connector{cid}pin" x="{cx - 0.75:.2f}" y="{cy - 0.75:.2f}" width="1.5" '
                     'height="1.5" rx="0.15" fill="#c9a227" stroke="#8a6d14" stroke-width="0.25"/>')
            p.append(f'  <rect id="connector{cid}terminal" x="{cx - 1.0:.2f}" y="{cy - 1.0:.2f}" width="2.0" '
                     'height="2.0" fill="none" stroke="none"/>')

    # screw terminal blocks
    for cx in (TERM_X_L, TERM_X_R):
        p.append(f'  <rect x="{cx - TERM_W / 2:.2f}" y="{TERM_TOP}" width="{TERM_W}" height="{TERM_H}" '
                 'rx="0.6" fill="#4fae4f" stroke="#2f7a2f" stroke-width="0.45"/>')
        p.append(f'  <rect x="{cx - TERM_W / 2 + 0.5:.2f}" y="{TERM_TOP + 1.8:.2f}" width="{TERM_W - 1.0:.2f}" '
                 f'height="{TERM_H - 3.6:.2f}" fill="#3f9a3f"/>')
    for cid, lab, grp, cx, cy in CONNECTORS:
        if grp.endswith("H"):
            continue
        p.append(f'  <circle id="connector{cid}pin" cx="{cx}" cy="{cy:.2f}" r="1.45" '
                 'fill="#d5d5d5" stroke="#8e8e8e" stroke-width="0.35"/>')
        p.append(f'  <rect id="connector{cid}terminal" x="{cx - 0.9:.2f}" y="{cy - 0.9:.2f}" '
                 'width="1.8" height="1.8" fill="none" stroke="none"/>')
        p.append(f'  <line x1="{cx - 0.85:.2f}" y1="{cy - 0.85:.2f}" x2="{cx + 0.85:.2f}" y2="{cy + 0.85:.2f}" '
                 'stroke="#7d7d7d" stroke-width="0.4"/>')

    # silkscreen labels, printed once between the terminal and the header row
    for i, lab in enumerate(J3):
        p.append(f'  <text x="{LABEL_X_L}" y="{TERM_FIRST_Y + i * TERM_PITCH + 0.75:.2f}" '
                 'font-family="Helvetica,Arial,sans-serif" font-size="2.0" fill="#e8e8e8">'
                 f'{esc(lab)}</text>')
    for i, lab in enumerate(J4):
        p.append(f'  <text x="{LABEL_X_R}" y="{TERM_FIRST_Y + i * TERM_PITCH + 0.75:.2f}" '
                 'font-family="Helvetica,Arial,sans-serif" font-size="2.0" fill="#e8e8e8" '
                 f'text-anchor="end">{esc(lab)}</text>')

    # the Nano ESP32, mounted in the middle (part of this same part)
    p.append(f'  <rect x="{NANO_X + 0.6:.2f}" y="{NANO_Y + 0.6:.2f}" width="{NANO_W}" height="{NANO_H}" '
             'rx="1" ry="1" fill="#0e0e0e"/>')
    p.append(f'  <rect x="{NANO_X}" y="{NANO_Y}" width="{NANO_W}" height="{NANO_H}" rx="1" ry="1" '
             'fill="#0a4d8c" stroke="#062f56" stroke-width="0.4"/>')
    p.append(f'  <rect x="{NANO_X + 1.5:.2f}" y="{NANO_Y + 2.5:.2f}" width="14.8" height="10.5" rx="0.6" '
             'fill="#d8d8d8" stroke="#9a9a9a" stroke-width="0.3"/>')
    p.append(f'  <rect x="{NANO_X + 4.6:.2f}" y="{NANO_Y + 6.0:.2f}" width="8.6" height="3.6" rx="0.3" '
             'fill="#b0b0b0" stroke="#8f8f8f" stroke-width="0.25"/>')
    p.append(f'  <rect x="{NANO_X + 2.9:.2f}" y="{NANO_Y + 15.0:.2f}" width="12.0" height="9.0" rx="0.6" '
             'fill="#083b6b" stroke="#062f56" stroke-width="0.3"/>')
    p.append(f'  <rect x="{NANO_X + 5.5:.2f}" y="{NANO_Y + 37.0:.2f}" width="6.8" height="5.0" rx="0.8" '
             'fill="#b9b9b9" stroke="#8a8a8a" stroke-width="0.3"/>')
    p.append(f'  <circle cx="{NANO_X + NANO_W / 2:.2f}" cy="{NANO_Y + 27.5:.2f}" r="2.2" '
             'fill="#e8e8e8" stroke="#a0a0a0" stroke-width="0.4"/>')
    p.append(f'  <text x="{NANO_X + NANO_W / 2:.2f}" y="{NANO_Y + 1.7:.2f}" '
             'font-family="Helvetica,Arial,sans-serif" font-size="2.0" fill="#ffffff" '
             'text-anchor="middle">Nano ESP32</text>')

    # camera connector, micro SD, power area, USB-C
    p.append('  <rect x="17.0" y="5.2" width="14.0" height="4.5" rx="0.5" fill="#f2f2f2" stroke="#b5b5b5" stroke-width="0.35"/>')
    for k in range(19):
        p.append(f'  <rect x="{17.8 + k * 0.69:.2f}" y="5.7" width="0.3" height="1.3" fill="#9a9a9a"/>')
    p.append('  <text x="24.0" y="12.3" font-family="Helvetica,Arial,sans-serif" font-size="1.8" '
             'fill="#dcdcdc" text-anchor="middle">CAMERA</text>')
    p.append('  <rect x="20.4" y="2.4" width="7.2" height="2.4" rx="0.4" fill="#141414" stroke="#3a3a3a" stroke-width="0.3"/>')
    p.append('  <rect x="37.0" y="1.0" width="14.5" height="10.8" rx="0.7" fill="#c9c9c9" stroke="#8f8f8f" stroke-width="0.4"/>')
    p.append('  <rect x="38.2" y="2.2" width="12.1" height="8.4" rx="0.4" fill="#e6e6e6" stroke="#a8a8a8" stroke-width="0.3"/>')
    p.append('  <text x="44.2" y="7.5" font-family="Helvetica,Arial,sans-serif" font-size="1.7" '
             'fill="#555555" text-anchor="middle">micro SD</text>')
    p.append('  <text x="32.5" y="16.0" font-family="Helvetica,Arial,sans-serif" font-size="2.2" '
             'fill="#cfe8ff" text-anchor="middle">Nano ESP32</text>')
    p.append('  <text x="32.5" y="19.3" font-family="Helvetica,Arial,sans-serif" font-size="2.2" '
             'fill="#cfe8ff" text-anchor="middle">Camera Extension</text>')
    # power area, bottom right, clear of the Nano: power switch and battery connector
    p.append('  <rect x="42.2" y="53.6" width="5.2" height="3.0" rx="0.3" fill="#1c1c1c" stroke="#6a6a6a" stroke-width="0.35"/>')
    p.append('  <rect x="44.2" y="54.2" width="2.6" height="1.8" rx="0.2" fill="#8f8f8f"/>')
    p.append('  <rect x="42.6" y="58.4" width="5.0" height="4.2" rx="0.4" fill="#f4f4f4" stroke="#bdbdbd" stroke-width="0.35"/>')
    p.append('  <rect x="43.6" y="59.2" width="1.0" height="2.6" fill="#cfcfcf"/>')
    p.append('  <rect x="45.6" y="59.2" width="1.0" height="2.6" fill="#cfcfcf"/>')
    p.append('  <text x="45.1" y="65.4" font-family="Helvetica,Arial,sans-serif" font-size="1.7" fill="#dcdcdc" text-anchor="middle">U6</text>')
    p.append('  <rect x="6.6" y="61.6" width="7.0" height="4.4" rx="0.8" fill="#c4c4c4" stroke="#8d8d8d" stroke-width="0.4"/>')
    p.append('  <rect x="7.3" y="62.3" width="5.6" height="3.0" rx="0.5" fill="#3a3a3a"/>')
    p.append('  <circle cx="16.2" cy="63.6" r="1.6" fill="#e8e8e8" stroke="#a8a8a8" stroke-width="0.4"/>')
    p.append('  <text x="16.2" y="67.3" font-family="Helvetica,Arial,sans-serif" font-size="1.6" fill="#dcdcdc" text-anchor="middle">BOOT</text>')
    p.append('</g></svg>')
    return "\n".join(p)


# ---------------------------------------------------------------- schematic svg
def schematic_svg():
    U = 72.0 / 25.4
    pitch = 7.2
    body_x, body_w = 70.0, 60.0
    top = 40.0
    rows = 28                                    # 14 signals x 2 connection points
    body_h = (rows - 1) * pitch + 14.0
    W = 200.0
    H = top + body_h + 14.0
    p = ['<?xml version="1.0" encoding="UTF-8" standalone="no"?>']
    p.append(f'<svg xmlns="http://www.w3.org/2000/svg" version="1.1" width="{W / U / 25.4:.7f}in" '
             f'height="{H / U / 25.4:.7f}in" viewBox="0 0 {W / U * SC:.5f} {H / U * SC:.5f}" id="schematic">'
             f'<g transform="scale({SC / U:.9f})">')
    p.append('  <g id="schematic_layer">')
    p.append(f'    <rect id="body" x="{body_x}" y="30.0" width="{body_w}" height="{body_h + 12:.2f}" '
             'rx="2.5" fill="#F5F5F5" stroke="#4A4A4A" stroke-width="1.6"/>')
    p.append('    <text x="100.0" y="13.0" font-family="Helvetica,Arial,sans-serif" font-size="8" '
             'fill="#333333" text-anchor="middle">Nano ESP32 + Camera Extension</text>')
    p.append('    <text x="100.0" y="23.0" font-family="Helvetica,Arial,sans-serif" font-size="6" '
             'fill="#666666" text-anchor="middle">dark pin = header, grey pin = screw terminal (same net)</text>')
    left_order, right_order = [], []
    for i in range(14):
        left_order.append((0 + i, "M"))          # left header row  (primary)
        left_order.append((28 + i, "T"))         # J3 screw terminal
        right_order.append((14 + i, "M"))        # right header row (primary)
        right_order.append((42 + i, "T"))        # J4 screw terminal
    for k in range(rows):
        y = top + k * pitch
        for side, order in (("L", left_order), ("R", right_order)):
            cid, kind = order[k]
            c = CONNECTORS[cid]
            if side == "L":
                x1, x2 = body_x, body_x - 26.0
                tx, anchor = body_x + 3.0, "start"
            else:
                x1, x2 = body_x + body_w, body_x + body_w + 26.0
                tx, anchor = body_x + body_w - 3.0, "end"
            p.append(f'    <line id="connector{cid}pin" x1="{x1:.2f}" y1="{y:.2f}" x2="{x2:.2f}" y2="{y:.2f}" '
                     f'stroke="{"#4A4A4A" if kind == "M" else "#9A9A9A"}" stroke-width="1.4" stroke-linecap="round"/>')
            p.append(f'    <rect id="connector{cid}terminal" x="{x2 - 1.2:.2f}" y="{y - 1.2:.2f}" '
                     'width="2.4" height="2.4" fill="none" stroke="none"/>')
            p.append(f'    <text x="{tx:.2f}" y="{y + 2.4:.2f}" font-family="Helvetica,Arial,sans-serif" '
                     f'font-size="6.4" fill="{"#333333" if kind == "M" else "#9A9A9A"}" '
                     f'text-anchor="{anchor}">{esc(c[1])}</text>')
    p.append('  </g>')
    p.append('</g></svg>')
    return "\n".join(p)


# ---------------------------------------------------------------- pcb svg
def pcb_svg():
    U = 72.0 / 25.4
    W, H = BW * U, BH * U
    p = ['<?xml version="1.0" encoding="UTF-8" standalone="no"?>']
    p.append(f'<svg xmlns="http://www.w3.org/2000/svg" version="1.1" width="{BW / 25.4:.7f}in" '
             f'height="{BH / 25.4:.7f}in" viewBox="0 0 {W / U * SC:.5f} {H / U * SC:.5f}" id="pcb">'
             f'<g transform="scale({SC / U:.9f})">')
    p.append(f'  <rect id="boardoutline" x="0" y="0" width="{W:.3f}" height="{H:.3f}" rx="{3 * U:.2f}" '
             'fill="#1b5e20" stroke="#000000" stroke-width="0.8"/>')
    p.append(f'  <rect id="silkscreen" x="{1.0 * U:.2f}" y="{1.0 * U:.2f}" width="{(BW - 2) * U:.2f}" '
             f'height="{(BH - 2) * U:.2f}" fill="none" stroke="#FFFFFF" stroke-width="0.8"/>')
    p.append('  <g id="copper0">')
    p.append('    <g id="copper1">')
    for cid, lab, grp, cx, cy in CONNECTORS:
        r = 1.4 if grp.endswith("H") else 1.7
        p.append(f'      <circle id="connector{cid}pin" cx="{cx * U:.3f}" cy="{cy * U:.3f}" r="{r * U:.3f}" '
                 'fill="none" stroke="#FFBF00" stroke-width="1.25"/>')
    p.append('    </g>')
    p.append('  </g>')
    for cid, lab, grp, cx, cy in CONNECTORS:
        if grp.endswith("T") or grp in ("J3", "J4"):
            tx, anchor = (cx + 2.4) * U, "start" if cx < BW / 2 else "end"
            if cx >= BW / 2:
                tx = (cx - 2.4) * U
            p.append(f'  <text x="{tx:.2f}" y="{cy * U + 1.5:.2f}" font-family="Helvetica,Arial,sans-serif" '
                     f'font-size="{1.8 * U:.2f}" fill="#FFFFFF" text-anchor="{anchor}">{esc(lab)}</text>')
    p.append(f'  <text x="{BW / 2 * U:.2f}" y="{4.2 * U:.2f}" font-family="Helvetica,Arial,sans-serif" '
             f'font-size="{2.2 * U:.2f}" fill="#FFFFFF" text-anchor="middle">Nano ESP32</text>')
    p.append(f'  <text x="{BW / 2 * U:.2f}" y="{7.0 * U:.2f}" font-family="Helvetica,Arial,sans-serif" '
             f'font-size="{2.2 * U:.2f}" fill="#FFFFFF" text-anchor="middle">Camera Extension</text>')
    p.append('</g></svg>')
    return "\n".join(p)


# ---------------------------------------------------------------- fzp
def fzp(module_id):
    p = ["<?xml version='1.0' encoding='UTF-8'?>"]
    p.append(f'<module fritzingVersion="1.0.0" moduleId="{module_id}" referenceFile="{PART_NAME}.fzp">')
    p.append(' <version>1</version>')
    p.append(' <author>www.sunfounder.com</author>')
    p.append(f' <title>{PART_NAME}</title>')
    p.append(f' <label>{PART_NAME}</label>')
    p.append(' <date>2026-10-12</date>')
    p.append(' <url>https://www.sunfounder.com/</url>')
    p.append(' <tags>')
    p.append('  <tag>Nano ESP32</tag>')
    p.append('  <tag>camera</tag>')
    p.append('  <tag>extension board</tag>')
    p.append(' </tags>')
    p.append(' <properties>')
    p.append('  <property name="variant">variant 1</property>')
    p.append('  <property name="family">ESP32</property>')
    p.append('  <property name="type">nano esp32</property>')
    p.append('  <property name="layer"/>')
    p.append('  <property name="mpn">O3101V12</property>')
    p.append('  <property name="part number">ST0222</property>')
    p.append('  <property name="mn"/>')
    p.append(' </properties>')
    p.append(' <description>The expansion board of the SunFounder IoT &amp; AI STARTER KIT with the Arduino Nano ESP32 for the '
             'Arduino Nano ESP32, with the Nano ESP32 mounted on it, drawn as a single part. '
             'On each side the board carries a 14 pin header row, which is where the user plugs the '
             'jumper wires in, and a 14 position screw terminal block carrying the same signals. '
             'Every signal therefore has two connectors, one for the header pin and one for the '
             'screw terminal; both are tied together in a bus. Header pitch 2.54 mm, terminal pitch '
             '3.5 mm. Board outline 65 x 68 mm.</description>')
    p.append(' <views>')
    p.append(f'  <iconView><layers image="icon/{PART_NAME}_{HASH}_{VER}_icon.svg">'
             '<layer layerId="icon"/></layers></iconView>')
    p.append(f'  <breadboardView><layers image="breadboard/{PART_NAME}_{HASH}_{VER}_breadboard.svg">'
             '<layer layerId="breadboardbreadboard"/></layers></breadboardView>')
    p.append(f'  <schematicView><layers image="schematic/{PART_NAME}_{HASH}_{VER}_schematic.svg">'
             '<layer layerId="schematic"/></layers></schematicView>')
    p.append(f'  <pcbView><layers image="pcb/{PART_NAME}_{HASH}_{VER}_pcb.svg">'
             '<layer layerId="copper0"/><layer layerId="copper1"/><layer layerId="silkscreen"/></layers></pcbView>')
    p.append(' </views>')
    p.append(' <connectors>')
    for cid, lab, grp, _cx, _cy in CONNECTORS:
        d = SIGNAL_DESC.get(lab, lab)
        p.append(f'  <connector name="{esc(lab)}" type="female" id="connector{cid}">')
        p.append(f'   <description>{GROUP_DESC[grp]} - {esc(d)}</description>')
        p.append('   <views>')
        p.append(f'    <breadboardView><p layer="breadboardbreadboard" svgId="connector{cid}pin" '
                 f'terminalId="connector{cid}terminal"/></breadboardView>')
        p.append(f'    <schematicView><p layer="schematic" svgId="connector{cid}pin" '
                 f'terminalId="connector{cid}terminal"/></schematicView>')
        p.append(f'    <pcbView><p layer="copper0" svgId="connector{cid}pin"/>'
                 f'<p layer="copper1" svgId="connector{cid}pin"/></pcbView>')
        p.append('   </views>')
        p.append('  </connector>')
    p.append(' </connectors>')
    p.append(' <buses>')
    by_signal = {}
    for cid, lab, grp, _cx, _cy in CONNECTORS:
        by_signal.setdefault(lab, []).append(cid)
    for lab, ids in by_signal.items():
        p.append(f'  <bus id="{esc(lab)}">')
        for cid in ids:
            p.append(f'   <nodeMember connectorId="connector{cid}"/>')
        p.append('  </bus>')
    p.append(' </buses>')
    p.append('</module>')
    return "\n".join(p)


HASH = hashlib.md5(PART_NAME.encode("utf-8")).hexdigest()
MODULE_ID = f"{PART_NAME}_{HASH}_{VER}"

os.makedirs(OUT_DIR, exist_ok=True)
files = {
    f"part.{MODULE_ID}.fzp": fzp(MODULE_ID),
    f"svg.breadboard.{MODULE_ID}_breadboard.svg": breadboard_svg(),
    f"svg.icon.{MODULE_ID}_icon.svg": breadboard_svg(),
    f"svg.schematic.{MODULE_ID}_schematic.svg": schematic_svg(),
    f"svg.pcb.{MODULE_ID}_pcb.svg": pcb_svg(),
}
fzpz = os.path.join(OUT_DIR, f"{PART_NAME}.fzpz")
with zipfile.ZipFile(fzpz, "w", zipfile.ZIP_DEFLATED) as z:
    for name, data in files.items():
        z.writestr(name, data.encode("utf-8"))

print("module id :", MODULE_ID)
print("connectors:", len(CONNECTORS), "(",
      sum(1 for c in CONNECTORS if c[2].endswith("H")), "header,",
      sum(1 for c in CONNECTORS if not c[2].endswith("H")), "terminal )")
print("buses     :", len({c[1] for c in CONNECTORS}))
print("written   :", fzpz, f"({os.path.getsize(fzpz)} bytes)")
