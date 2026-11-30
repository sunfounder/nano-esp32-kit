# -*- coding: utf-8 -*-
"""
Build the lesson wiring diagram.

  1. writes a real Fritzing sketch      hardware/fritzing/wiring_led.fzz
  2. lets Fritzing export it            Fritzing.exe -svg <folder>
  3. puts our own part into the export  (Fritzing's batch exporter only instantiates
     parts of its bundled parts database, so parts from the user library - ours and the
     ones of the AI kit - are skipped) and writes the PNG the lessons include

The layout is taken from a Fritzing sketch that already wires the same circuit on the
same 830 hole breadboard (AI Fusion Lab Kit, lesson 1.1), so the breadboard, the
resistor, the LED and the two wires keep Fritzing-valid positions.
"""
import os, re, zipfile, subprocess

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
PARTZIP = os.path.join(HERE, "Nano ESP32 Camera Extension.fzpz")
OUT_WIRING = os.path.join(ROOT, "docs", "source", "img", "wiring")
FZ_EXE = r"D:\Program Files\Fritzing\Fritzing.exe"
FZ_CORE = r"D:\Program Files\Fritzing\fritzing-parts\core"
FZ_USER = os.path.expanduser(r"~\Documents\Fritzing\parts")
WORK = os.path.join(os.environ.get("TEMP", "."), "dsh-probe", "fzwork")
CHROME = r"C:\Program Files\Google\Chrome\Application\chrome.exe"

U = 100.0 / 25.4                 # sketch units (1/100 inch) per mm

# reference geometry, copied from the AI kit sketch (same breadboard part)
BB_TL = (-4.64845, 0.0)
LED_TL = (300.339, -4.2786)
# the kit uses the blue 5 band resistor.  Its legs sit on pin35F (left) and pin39F
# (right): pin35F shares the column with the LED anode (pin35H), pin39F with the D2 wire
# (pin39J).  That is what connects resistor -> LED and wire -> resistor.
RES_MODULE_HINT = "5BandResistorModuleID"
# exact geometry of the AI kit sketch (same circuit, same breadboard), including the
# 180 degree transform without which the resistor sits on the wrong holes
RES_TL = (312.75, 75.2988)
RES_TRANSFORM = ('m11="-1" m12="0" m13="0" m21="0" m22="-1" m23="0" '
                 'm31="39.9996" m32="9.9999" m33="1"')
WIRE_END = {"d2": (351.0, 45.0),          # breadboard hole pin39J
            "gnd": (306.0003, 80.9996)}   # breadboard hole pin34F (LED cathode column)

BRD_TL = (676.47, -25.59)        # our expansion board, right of the breadboard
BRD_HDR_X = 14.85 * U            # left header row of our part, in sketch units
BRD_HDR_Y0 = 17.49 * U           # first pin (D1) of that row
PIN_D2, PIN_GND = 2, 13          # index of D2 / GND in that row

COLOR_SIGNAL = "#f28a00"
COLOR_GND = "#418dd9"


# ----------------------------------------------------------------- helpers
def load_part(zip_path):
    with zipfile.ZipFile(zip_path) as z:
        fzp_name = [n for n in z.namelist() if n.endswith(".fzp")][0]
        fzp = z.read(fzp_name).decode("utf-8")
        members = [(n, z.read(n)) for n in z.namelist()]
    mid = re.search(r'moduleId="([^"]*)"', fzp).group(1)
    names = dict((cid, nm) for nm, cid in
                 re.findall(r'<connector name="([^"]*)"[^>]*id="([^"]+)"', fzp))
    return mid, names, members


def install(mid, members):
    for name, data in members:
        if name.endswith(".fzp"):
            dst = os.path.join(FZ_USER, "user", f"{mid}.fzp")
        elif name.startswith("svg."):
            view = name.split(".")[1]
            dst = os.path.join(FZ_USER, "svg", "user", view, name.split(".", 2)[2])
            os.makedirs(os.path.dirname(dst), exist_ok=True)
        else:
            continue
        open(dst, "wb").write(data)
    return f"{FZ_USER}/user/{mid}.fzp".replace("\\", "/")


def core_mid(fzp):
    s = open(os.path.join(FZ_CORE, fzp), encoding="utf-8", errors="replace").read()
    return re.search(r'moduleId="([^"]*)"', s).group(1)


def find_in_library(hint):
    """(fzp path, moduleId, breadboard svg) of a part, in the user library or in Fritzing's
    own bundled library."""
    import glob
    roots = [(FZ_USER, ("user", "contrib")), (FZ_CORE, ("",))]
    cands = [p for root, cats in roots for cat in cats
             for p in glob.glob(os.path.join(root, cat, "*.fzp")) if hint in p]
    if not cands:                       # fall back to a moduleId inside the file
        for root, cats in roots:
            for cat in cats:
                for p in glob.glob(os.path.join(root, cat, "*.fzp")):
                    if hint in open(p, encoding="utf-8", errors="replace").read():
                        cands.append(p)
    if not cands:
        raise SystemExit(f"part not found in the Fritzing library: {hint}")
    path = cands[0]
    s = open(path, encoding="utf-8", errors="replace").read()
    mid = re.search(r'moduleId="([^"]*)"', s).group(1)
    img = re.search(r'<breadboardView[^>]*>\s*<layers[^>]*?image="([^"]*)"', s).group(1)
    svg_roots = [os.path.join(FZ_USER, "svg"), os.path.join(os.path.dirname(FZ_CORE), "svg")]
    for sr in svg_roots:
        for cat in ("contrib", "user", "core", ""):
            c = os.path.join(sr, cat, img.replace("/", os.sep))
            if os.path.exists(c):
                return path, mid, c
    raise SystemExit(f"breadboard svg of {mid} not found")


def part_instance(mid, path, idx, tl, connectors, layer="breadboard", transform=None):
    geo = f'     <geometry z="{idx}.5" x="{tl[0]:.5f}" y="{tl[1]:.5f}">\n' \
          f'      <transform {transform}/>\n     </geometry>' if transform else \
          f'     <geometry z="{idx}.5" x="{tl[0]:.5f}" y="{tl[1]:.5f}"/>'
    o = [f'  <instance moduleIdRef="{mid}" modelIndex="{idx}" path="{path}">',
         f'   <title>P{idx}</title>', '   <views>', f'    <breadboardView layer="{layer}">',
         geo,
         '     <connectors>']
    for cid, links in connectors:
        o.append(f'      <connector connectorId="{cid}" layer="breadboard"><geometry x="0" y="0"/>')
        if links:
            o.append('       <connects>')
            for tmidx, tcid, layer in links:
                o.append(f'        <connect connectorId="{tcid}" modelIndex="{tmidx}" layer="{layer}"/>')
            o.append('       </connects>')
        o.append('      </connector>')
    o += ['     </connectors>', '    </breadboardView>', '   </views>', '  </instance>']
    return "\n".join(o)


def wire_instance(idx, start, end, colour, from_ref, to_ref):
    dx, dy = end[0] - start[0], end[1] - start[1]
    cp0, cp1 = (dx * 0.35, 0.0), (dx * 0.65, dy)
    o = [f'  <instance moduleIdRef="WireModuleID" modelIndex="{idx}" path=":/resources/parts/core/wire.fzp">',
         f'   <title>Wire{idx}</title>', '   <views>', '    <breadboardView layer="breadboardWire">',
         f'     <geometry z="{idx}.5" x="{start[0]:.5f}" y="{start[1]:.5f}" x1="0" y1="0" '
         f'x2="{dx:.5f}" y2="{dy:.5f}" wireFlags="64"/>',
         f'     <wireExtras mils="22" color="{colour}" opacity="1" banded="0">',
         f'      <bezier><cp0 x="{cp0[0]:.4f}" y="{cp0[1]:.4f}"/><cp1 x="{cp1[0]:.4f}" y="{cp1[1]:.4f}"/></bezier>',
         '     </wireExtras>', '     <connectors>']
    for wid, (tmidx, tcid, layer) in zip(("connector0", "connector1"), (from_ref, to_ref)):
        o.append(f'      <connector connectorId="{wid}" layer="breadboardWire"><geometry x="0" y="0"/>'
                 f'<connects><connect connectorId="{tcid}" modelIndex="{tmidx}" layer="{layer}"/></connects>'
                 '</connector>')
    o += ['     </connectors>', '    </breadboardView>', '   </views>', '  </instance>']
    return "\n".join(o)


# ----------------------------------------------------------------- build
def build():
    mid, names, members = load_part(PARTZIP)
    path = install(mid, members)
    print("part:", mid)
    print("   installed:", path)
    print("   connector2 =", names.get("connector2"), "| connector13 =", names.get("connector13"))

    bb_id, led_id = core_mid("breadboard2.fzp"), core_mid("LED-generic-5mm.fzp")
    res_fzp, res_id, res_svg = find_in_library(RES_MODULE_HINT)
    res_path = res_fzp.replace("\\", "/")
    print("core parts:", bb_id, "|", led_id)
    print("resistor  :", res_id, "->", res_path, "\n            ", res_svg)

    mi_bb, mi_res, mi_led, mi_mine, mi_w1, mi_w2 = 1, 2, 3, 4, 5, 6
    d2 = (BRD_TL[0] + BRD_HDR_X, BRD_TL[1] + BRD_HDR_Y0 + PIN_D2 * 10)
    gnd = (BRD_TL[0] + BRD_HDR_X, BRD_TL[1] + BRD_HDR_Y0 + PIN_GND * 10)
    print(f"   D2 pin {d2}   GND pin {gnd}")

    inst = [
        part_instance(bb_id, ":/resources/parts/core/breadboard2.fzp", mi_bb, BB_TL, [
            ("pin39J", [(mi_w1, "connector1", "breadboardWire")]),
            ("pin39F", [(mi_res, "connector1", "breadboard")]),
            ("pin35F", [(mi_res, "connector0", "breadboard")]),
            ("pin35H", [(mi_led, "connector1", "breadboard")]),
            ("pin34H", [(mi_led, "connector0", "breadboard")]),
            ("pin34F", [(mi_w2, "connector1", "breadboardWire")]),
        ], layer="breadboardbreadboard"),
        # connector0 = left leg on pin35F (column of the LED anode), connector1 = right leg
        # on pin39F (column of the D2 wire)
        part_instance(res_id, res_path, mi_res, RES_TL, [
            ("connector0", [(mi_bb, "pin35F", "breadboardbreadboard")]),
            ("connector1", [(mi_bb, "pin39F", "breadboardbreadboard")]),
        ], transform=RES_TRANSFORM),
        part_instance(led_id, ":/resources/parts/core/LED-generic-5mm.fzp", mi_led, LED_TL, [
            ("connector0", [(mi_bb, "pin34H", "breadboardbreadboard")]),
            ("connector1", [(mi_bb, "pin35H", "breadboardbreadboard")]),
        ]),
        part_instance(mid, path, mi_mine, BRD_TL, [
            ("connector2", [(mi_w1, "connector0", "breadboardWire")]),
            ("connector13", [(mi_w2, "connector0", "breadboardWire")]),
        ]),
        wire_instance(mi_w1, d2, WIRE_END["d2"], COLOR_SIGNAL,
                      (mi_mine, "connector2", "breadboardbreadboard"),
                      (mi_bb, "pin39J", "breadboardbreadboard")),
        wire_instance(mi_w2, gnd, WIRE_END["gnd"], COLOR_GND,
                      (mi_mine, "connector13", "breadboardbreadboard"),
                      (mi_bb, "pin34F", "breadboardbreadboard")),
    ]
    body = ['<?xml version="1.0" encoding="UTF-8"?>', '<module fritzingVersion="1.0.3b">',
            ' <views>',
            '  <view name="breadboardView" backgroundColor="#ffffff" gridSize="0.1in" showGrid="1" alignToGrid="1" viewFromBelow="0" colorWiresByLength="0"/>',
            '  <view name="schematicView" backgroundColor="#ffffff" gridSize="0.1in" showGrid="1" alignToGrid="1" viewFromBelow="0"/>',
            '  <view name="pcbView" backgroundColor="#333333" gridSize="0.05in" showGrid="1" alignToGrid="1" viewFromBelow="0"/>',
            ' </views>', ' <instances>'] + inst + [' </instances>', '</module>']

    os.makedirs(WORK, exist_ok=True)
    for f in os.listdir(WORK):
        os.remove(os.path.join(WORK, f))
    sketch = os.path.join(WORK, "wiring_led.fzz")
    with zipfile.ZipFile(sketch, "w", zipfile.ZIP_DEFLATED) as z:
        z.writestr("wiring_led.fz", "\n".join(body).encode("utf-8"))
        for n, data in members:
            z.writestr(n, data)
    open(os.path.join(HERE, "wiring_led.fzz"), "wb").write(open(sketch, "rb").read())
    print("sketch:", os.path.getsize(sketch), "bytes (copied into the repo)")
    return sketch


def fritzing_export(folder):
    for f in [p for p in os.listdir(folder) if p.endswith(".svg")]:
        os.remove(os.path.join(folder, f))
    p = subprocess.Popen([FZ_EXE, "-svg", folder], stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    try:
        p.communicate(timeout=300)
    except subprocess.TimeoutExpired:
        p.kill()
    return os.path.join(folder, "wiring_led_breadboard.svg")


def part_size_mm(fzp_path):
    """width/height of the breadboard view of a part, in mm."""
    s = open(fzp_path, encoding="utf-8", errors="replace").read()
    img = re.search(r'<breadboardView>\s*<layers image="([^"]*)"', s).group(1)
    svg_root = os.path.join(os.path.dirname(FZ_CORE), "svg")
    svg = next((p for p in (os.path.join(svg_root, "core", img.replace("/", os.sep)),
                            os.path.join(svg_root, img.replace("/", os.sep)))
                if os.path.exists(p)), None)
    if not svg:
        return 165.0, 55.0
    head = open(svg, encoding="utf-8", errors="replace").read(900)

    def to_mm(attr):
        m = re.search(attr + r'="([\d.]+)(in|mm|px|pt)?"', head)
        if not m:
            return None
        v, unit = float(m.group(1)), m.group(2) or "px"
        return v * {"in": 25.4, "mm": 1.0, "px": 25.4 / 72.0, "pt": 25.4 / 72.0}[unit]

    return to_mm("width") or 165.0, to_mm("height") or 55.0


def svg_group(svg_path, pos, off_x, off_y, gid):
    """A <g> that puts a part's own svg where Fritzing places it (the export is in mils)."""
    s = open(svg_path, encoding="utf-8", errors="replace").read()
    head = s[:s.index(">", s.index("<svg"))]
    vb_w = float(re.search(r'viewBox="[\d.\-]+ [\d.\-]+ ([\d.]+)', head).group(1))
    m = re.search(r'width="([\d.]+)(in|mm|px|pt)?"', head)
    w_mm = float(m.group(1)) * {"in": 25.4, "mm": 1.0, "px": 25.4 / 72.0,
                                "pt": 25.4 / 72.0}[m.group(2) or "px"]
    scale = (w_mm / vb_w) * 1000.0 / 25.4            # mils per svg user unit
    inner = re.sub(r"<desc\b.*?</desc>", "",
                   s[s.index(">", s.index("<svg")) + 1: s.rindex("</svg>")], flags=re.S)
    return (f'<g id="{gid}" transform="translate({off_x + pos[0] * 10:.3f},'
            f'{off_y + pos[1] * 10:.3f}) scale({scale:.9f})">{inner}</g>')


def composite(svg_path, out_svg, out_png):
    t = open(svg_path, encoding="utf-8", errors="replace").read()
    W, H = [float(v) for v in re.search(r'viewBox="0 0 ([\d.]+) ([\d.]+)"', t).groups()]
    bb_w, bb_h = part_size_mm(os.path.join(FZ_CORE, "breadboard2.fzp"))
    my_w, my_h = 65.0, 68.0
    min_x = min(BB_TL[0], BRD_TL[0])
    max_x = max(BB_TL[0] + bb_w * U, BRD_TL[0] + my_w * U)
    min_y = min(BB_TL[1], BRD_TL[1])
    max_y = max(BB_TL[1] + bb_h * U, BRD_TL[1] + my_h * U)
    margin_x = (W - (max_x - min_x) * 10) / 2.0
    margin_y = (H - (max_y - min_y) * 10) / 2.0
    off_x, off_y = -min_x * 10 + margin_x, -min_y * 10 + margin_y
    # trust the wire Fritzing drew: its start point *is* our D2 pin
    wm = re.search(r'<path d="M([\d.\-]+),([\d.\-]+)C[^"]*" fill="none" stroke="'
                   + COLOR_SIGNAL + '"', t)
    if wm:
        off_x = float(wm.group(1)) - (BRD_TL[0] + BRD_HDR_X) * 10
        off_y = float(wm.group(2)) - (BRD_TL[1] + BRD_HDR_Y0 + PIN_D2 * 10) * 10
        print(f"   offset taken from the wire Fritzing drew: {off_x:.1f}, {off_y:.1f}")
    print(f"   breadboard {bb_w:.1f}x{bb_h:.1f} mm | export {W:.1f}x{H:.1f} mils | "
          f"margins {margin_x:.1f}/{margin_y:.1f}")

    with zipfile.ZipFile(PARTZIP) as z:
        name = [n for n in z.namelist() if "_breadboard.svg" in n][0]
        part = z.read(name).decode("utf-8")
    tmp = os.path.join(WORK, "_board.svg")
    open(tmp, "w", encoding="utf-8").write(part)
    res_fzp, res_id, res_svg = find_in_library(RES_MODULE_HINT)
    groups = svg_group(tmp, BRD_TL, off_x, off_y, "ourexpansionboard")
    if "band_1_st" not in t:          # only add what Fritzing did not draw itself
        groups += "\n" + svg_group(res_svg, RES_TL, off_x, off_y, "ourresistor")
        print("   resistor added by hand (Fritzing did not draw it)")
    else:
        print("   resistor already drawn by Fritzing - not added again")

    # the parts must sit *under* the wires (Fritzing draws wires on top of parts), so
    # insert them right before the group that draws the first of the two wires
    low = t.lower()
    pos = [low.find(c.lower()) for c in (COLOR_SIGNAL, COLOR_GND)]
    pos = [p for p in pos if p > 0]
    if pos:
        cut = t.rfind("<g ", 0, min(pos))
        t = t[:cut] + groups + "\n" + t[cut:]
        where = "before the wire groups"
    else:
        t = t.replace("</svg>", groups + "\n</svg>")
        where = "at the end (wire groups not found)"
    print(f"   board + resistor inserted {where}")

    # make the wires land exactly on the pads we drew (Fritzing computes the connector
    # positions of a part from its svg, which drifts for a self made part), and route
    # them past the components instead of over them
    pads = {"d2": ((BRD_TL[0] + BRD_HDR_X) * 10 + off_x,
                   (BRD_TL[1] + BRD_HDR_Y0 + PIN_D2 * 10) * 10 + off_y),
            "gnd": ((BRD_TL[0] + BRD_HDR_X) * 10 + off_x,
                    (BRD_TL[1] + BRD_HDR_Y0 + PIN_GND * 10) * 10 + off_y)}
    for colour, key in ((COLOR_SIGNAL, "d2"), (COLOR_GND, "gnd")):
        m = re.search(r'<path d="(M[^"]*)" fill="none" stroke="' + colour + '"', t)
        if not m:
            continue
        old = m.group(1)
        nums = re.findall(r'(-?[\d.]+),(-?[\d.]+)', old)
        ex, ey = float(nums[-1][0]), float(nums[-1][1])      # Fritzing's own hole end
        px, py = pads[key]
        # leave the pad sideways, then swing to the hole, keeping clear of the parts
        if key == "d2":
            d = (f"M{px:.2f},{py:.2f}C{px - 120:.2f},{py - 70:.2f} "
                 f"{ex + 260:.2f},{ey - 130:.2f} {ex:.2f},{ey:.2f}")
        else:
            # swing below the parts, run along under them and only then turn up into the
            # hole, so the wire never covers the resistor
            d = (f"M{px:.2f},{py:.2f}C{px - 130:.2f},{py + 60:.2f} "
                 f"{px - 300:.2f},{ey + 190:.2f} {ex + 180:.2f},{ey + 190:.2f}"
                 f"L{ex:.2f},{ey + 190:.2f}L{ex:.2f},{ey:.2f}")
        t = t.replace(old, d)          # replaces the outline layer as well

    # ------------------------------------------------------------------ labels
    # anchor them to the two wire ends Fritzing drew: the ground wire ends in the LED
    # cathode column, the signal wire in the column of the resistor's right leg
    ends = {}
    for colour, key in ((COLOR_SIGNAL, "d2"), (COLOR_GND, "gnd")):
        m = re.search(r'<path d="M[^"]*?" fill="none" stroke="' + colour + '"', t)
        if m:
            n = re.findall(r'(-?[\d.]+),(-?[\d.]+)', m.group(0))
            ends[key] = (float(n[-1][0]), float(n[-1][1]))
    gx, gy = ends.get("gnd", (4000.0, 1200.0))
    dx_, dy_ = ends.get("d2", (4400.0, 900.0))
    font = 'font-family="Helvetica,Arial,sans-serif" font-weight="bold" ' \
           'stroke="#ffffff" stroke-width="10" paint-order="stroke"'
    # gx = column of the LED cathode (and of the ground wire), the anode sits one leg
    # (about 86 mils) to its right; dx_ = column of the resistor's right leg
    anode_x = gx + 86
    res_cx = (anode_x + dx_) / 2
    labels = (
        f'<text x="{gx - 45:.1f}" y="{gy - 330:.1f}" {font} font-size="130" fill="#c62828" '
        f'text-anchor="end">&#8722;</text>'
        f'<text x="{anode_x + 45:.1f}" y="{gy - 330:.1f}" {font} font-size="130" fill="#c62828" '
        f'>+</text>'
        f'<text x="{res_cx:.1f}" y="{gy - 135:.1f}" {font} font-size="115" '
        f'fill="#c62828" text-anchor="middle">220 &#937;</text>')
    t = t.replace("</svg>", labels + "\n</svg>")

    # drop Fritzing's watermark group outright (it overlaps the crop on the right)
    i = t.find('<g id="watermark"')
    if i >= 0:
        depth, j = 0, i
        while True:
            o, c = t.find("<g", j + 1), t.find("</g>", j + 1)
            if c < 0:
                break
            if 0 <= o < c:
                depth += 1
                j = o
            elif depth:
                depth -= 1
                j = c
            else:
                j = c + 4
                break
        t = t[:i] + t[j:]
        print("   Fritzing watermark removed")

    # ------------------------------------------------------------------ crop the canvas
    # (the Fritzing logo sits in the bottom right corner of the export and is cut away)
    x0 = min(BB_TL[0], BRD_TL[0]) * 10 + off_x - 60
    x1 = BRD_TL[0] * 10 + off_x + 65.0 * U * 10 + 60
    y0 = min(BB_TL[1], BRD_TL[1]) * 10 + off_y - 60
    y1 = max(BB_TL[1] + bb_h * U, BRD_TL[1] + my_h * U) * 10 + off_y + 60
    t = re.sub(r'viewBox="0 0 [\d.]+ [\d.]+"', f'viewBox="{x0:.1f} {y0:.1f} '
               f'{x1 - x0:.1f} {y1 - y0:.1f}"', t, count=1)
    t = re.sub(r'width="[\d.]+in"', f'width="{(x1 - x0) / 1000:.5f}in"', t, count=1)
    t = re.sub(r'height="[\d.]+in"', f'height="{(y1 - y0) / 1000:.5f}in"', t, count=1)
    print(f"   cropped to {x1 - x0:.0f} x {y1 - y0:.0f} mils (logo cut away)")
    W, H = x1 - x0, y1 - y0
    out = open(out_svg, "w", encoding="utf-8")
    out.write(t)
    out.close()
    subprocess.run([CHROME, "--headless=new", "--disable-gpu", "--hide-scrollbars",
                    "--force-device-scale-factor=3", f"--screenshot={out_png}",
                    f"--window-size={int(W / 1000 * 96)},{int(H / 1000 * 96)}",
                    "file:///" + out_svg.replace("\\", "/")], capture_output=True)
    return out_png


if __name__ == "__main__":
    sketch = build()
    bb_svg = fritzing_export(os.path.dirname(sketch))
    print("fritzing export:", os.path.basename(bb_svg), os.path.getsize(bb_svg), "bytes")
    os.makedirs(OUT_WIRING, exist_ok=True)
    out_svg = os.path.join(OUT_WIRING, "wiring_led.svg")
    out_png = os.path.join(OUT_WIRING, "wiring_led.png")
    composite(bb_svg, out_svg, out_png)
    print("wrote:", out_png, os.path.getsize(out_png) if os.path.exists(out_png) else "FAILED")
