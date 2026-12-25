#!/usr/bin/env python3
"""auto.py — turns the Panda (build/panda/panda.json + tex/, from panda_esporta.py) into a car file of the game.

    python3 remaster/tools/auto.py <disc.cue> [--scale N]      -> build/auto/PANDA_{C1,D1,D3,E3,F3}.BFL + build/auto/report-<file>.json

A car file is a pack of items (tools/bfl.py): 0 car data, 1 the 3D model, 3 the inside-view model, 4 mud areas,
5-6 the paint (raw picture memory at 640,0 and 768,0), 7-10 small extra pictures, 11 (the Panda's only) the yellow
skin: the colour tables that differ, to be loaded over item 5's. What is not the Panda's yet
(car data, inside view and its paint) is read from your disc: the Mini's, the car the Panda drives like.
Game space: x forward, y up, z to the side, 1 unit = 1/32 m; a triangle is 3 picture positions, a paint number
and 3 corner numbers; a corner is a place and a surface direction.
Rules of the game's car code (GAME/8005E560) the file must respect: paints 0-6 belong to the wheels (the game swaps
them as the tyres get dirty) and wheel triangles may only use those; with a piece 14, the colours of paints 7 and 8
are blanked until the lamps are lit (SETUP/8005B778, GAME/8005DDB8): here they are an empty picture of their own, so
no part of the car vanishes; with a piece 7, paints 9-20 are the glass's
clean/cracked/broken states in three groups of four, and the game copies the first of each group over the other
three: here each group is one picture written four times, so nothing changes; a piece holds at most 341
corners; the four wheels are ONE shape, outer face to the car's left, and the places of the right-hand wheels
turn it half round (as in every car of the game); that shape has its face on both sides, because the race shows a
wheel from either side; pieces are drawn by a fixed nudge each (wheels +1, 5 +1, 8 -1, 6 +2, 13 -3, 14 -1), nearer = smaller.
"""
import json, math, os, struct, sys
import numpy as np
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.dirname(ROOT))
import bfl
from psxkit.disc import Disc
DONOR = "/CMR2/CARS/CARS4/MIN%s.BFL"
# The five files of a car. C1: alone on screen and in the service area. D1 two players, D3 arcade, E3 rivals, F3 far
# away: one page of pictures instead of two (F3 half a page, elsewhere in picture memory), no inside, glass not
# see-through, and a lighter copy of the model (panda_esporta.py with its third word). F3 is one piece, wheels included.
# merge: how freely corners at the same place share one surface direction (0 = only when alike, 4 = always): fewer
# corners, so the file fits the room the disc gives it (D1 55,296 bytes, D3 47,104, E3 43,008, F3 22,528).
LEVELS = {
    "C1": dict(merge=0, src="panda", pages=2, rows=255, at=(640, 0), shrink=1, inside=True, one=False),
    "D1": dict(merge=0, src="panda-d", pages=1, rows=255, at=(640, 0), shrink=2, inside=False, one=False),
    "D3": dict(merge=4, src="panda-d3", pages=1, rows=255, at=(640, 0), shrink=2, inside=False, one=False),
    "E3": dict(merge=4, src="panda-e", pages=1, rows=255, at=(640, 0), shrink=2, inside=False, one=False),
    "F3": dict(merge=4, src="panda-f", pages=1, rows=126, at=(832, 256), shrink=4, inside=False, one=True),
}
BEHIND = 3                       # order number of piece 7 in its mesh: behind shell (+1) and glass (+2), not behind the road
UNIT = 32.0                      # game units per metre
WHEEL_Y = -0.36                  # height of the wheel centres in car space (the Mini's -0.394, plus the bigger wheel)
PAINT = {"side_rl", "side_rr", "side_f", "front", "rear", "roof"}        # shiny like the game's paintwork
BODY = PAINT | {"glass"}         # pictures that carry the body colour ("glass" is the rear window with its red frame)
MODEL_RED = (165, 38, 62)        # the body red of the model: it goes into the game as it is
# The second skin: Fiat's plain light yellow of the 1980s. A race's light is cold (grey Panda measured: service area x1.15,
# Finland x0.60 0.84 0.93, Italy x0.55 0.64 0.71), so the files used only in races are warmer than C1.
# The eight rallies are all short of red, so the full file carries a warmer yellow for them too (item 12); the arcade
# tracks (the lighter files) have a warmer light: theirs is paler.
YELLOW, YELLOW_RACE, YELLOW_ARCADE = (244, 202, 120), (255, 182, 74), (250, 198, 104)
YELLOW_DEPTH = 0.4               # the red's painted shadows go down to 40%: on a matt light colour that is dirt, so softer
ROOM = {"C1": 139264, "D1": 55296, "D3": 47104, "E3": 43008, "F3": 22528}    # bytes the disc has for each file
HALF = {"sedili", "comandi", "plancia", "porta_a", "porta_p", "portellone"}  # seen only through the glass: half size

WHOLE = {"rear", "plate", "light_tail", "light_head", "roof", "glass", "trim", "wheel"}       # what one looks at all race long, from behind: never
                                 # cut down where there is a whole page (it was two thirds empty)


def srgb(c):
    return [int(round(255 * (12.92 * x if x < 0.0031308 else 1.055 * x ** (1 / 2.4) - 0.055))) for x in c[:3]]


def ps(rgb, stp=0):
    r, g, b = [min(31, (v + 4) >> 3) for v in rgb]
    w = r | g << 5 | b << 10
    return (w or 0x0421) | (0x8000 if stp else 0)


def body_share(rgb):
    """A colour as so much of the model's body red plus so much grey -> (share, grey); share 0 = not body paint."""
    r, g, b = rgb
    if r - g < 14 or r < 1.35 * g or b > 0.95 * r:
        return 0.0, 0.0
    a = (r - g) / (MODEL_RED[0] - MODEL_RED[1])
    return a, g - a * MODEL_RED[1]


def yellow(rgb, paint):
    a, grey = body_share(rgb)
    if not a:
        return rgb
    pure = a * MODEL_RED[0] / (a * MODEL_RED[0] + max(0.0, grey))       # an edge mixed with black plastic keeps its place
    k = a ** (1 - (1 - YELLOW_DEPTH) * pure)
    return [int(v * k + max(0.0, grey)) for v in paint]


def part_of(t, lv=LEVELS["C1"]):
    o, m = t["o"], t["m"]
    if o.startswith("luce_") or o in ("volante", "leva_cambio"):
        return None              # lamps that light up (flat when off) and, for now, wheel and lever (too fine for 1/32 m)
    if not lv["inside"] and (o == "interni" or o.startswith("tergi_")):
        return None              # the lighter versions: no inside, no wipers
    if lv["one"]:
        return 14 if m in ("light_head", "light_tail") else 5
    if o.startswith("wheel_"):
        return {"wheel_FL": 1, "wheel_FR": 2, "wheel_RL": 3, "wheel_RR": 4}[o]
    if m == "vetri":
        return 6                 # glass: the game's own glass piece (fixed half brightness, nudged far)
    if o == "interni":
        return 7                 # seen through the glass: the game's piece for what lies on the windows (tried:
                                 # in piece 6 or in a piece pushed far it does not show)
    if m in ("light_head", "light_tail"):
        return 14
    if m in PAINT or m == "well":
        return 5                 # paintwork and wheel arches: same nudge as the wheels, so distance decides between them
    return 8                     # what sits ON the shell (bumpers, trim, rails, mirrors, plates): nudged nearer; one piece
                                 # cannot hold the whole shell (384 places, the limit is 341)


def atlas(mats, used, tex_dir, lv):
    """Every picture cut down to 16 colours, packed into the level's 256-wide pages; flat colours share one swatch."""
    PAGE_W, ROWS, (TX, TY) = 64 * lv["pages"], lv["rows"], lv["at"]
    items = []
    flats = sorted(m for m in used if not mats[m]["image"])
    names = sorted({mats[m]["image"] for m in used if mats[m]["image"]} - {"wheel"})
    for name in ["wheel"] + names:
        im = Image.open(os.path.join(tex_dir, name + ".png")).convert("RGBA")
        k = 1 if name in WHOLE and lv["shrink"] == 2 else lv["shrink"] * (2 if name in HALF else 1)
        if k > 1:
            im = im.resize((max(1, im.width // k), max(1, im.height // k)), Image.NEAREST)
        a = np.array(im)
        holes = a[..., 3] == 0
        q = im.convert("RGB").quantize(colors=15, method=Image.MEDIANCUT, dither=Image.NONE)
        pal = (q.getpalette() + [0] * 45)[:45]
        idx = np.array(q) + 1
        idx[holes] = 0
        soft = {}
        for i in range(1, 16):
            al = a[..., 3][idx == i]
            soft[i] = len(al) and al.mean() < 250
            if soft[i]:              # the game's glass is always half see-through: a fainter glass keeps its strength by
                k = min(1.0, al.mean() / 127.5)          # being darker (the Panda's is a quarter: half the colour)
                pal[3 * i - 3:3 * i] = [int(round(v * k)) for v in pal[3 * i - 3:3 * i]]
        clut = [0] + [ps(pal[3 * i:3 * i + 3], soft[i + 1] and lv["inside"]) for i in range(15)]
        skins = [[0] + [ps(yellow(pal[3 * i:3 * i + 3], paint), soft[i + 1] and lv["inside"]) for i in range(15)]
                 for paint in ((YELLOW, YELLOW_RACE) if lv["inside"] else (YELLOW_ARCADE,))] if name in BODY else []
        items.append({"name": name, "idx": idx.astype(np.uint8), "clut": clut, "colours": len(im.getcolors(1 << 20)), "yellow": skins})
    items.insert(1, {"name": "#lamp", "idx": np.zeros((8, 8), np.uint8), "clut": [0] * 16, "colours": 0})
    if flats:
        idx = np.zeros((8, 8 * len(flats)), np.uint8)
        clut = [0] * 16
        for i, m in enumerate(flats):
            idx[:, 8 * i:8 * i + 8] = i + 1
            clut[i + 1] = ps(srgb(mats[m]["color"]))
        items.append({"name": "#flat", "idx": idx, "clut": clut, "flats": flats, "colours": len(flats)})
    cols = PAGE_W // 16                                        # colour tables side by side, under the pictures
    step = 2                                                   # rows between two lines of colour tables
    if lv["pages"] == 1:         # little room on the disc: the body's tables sit together, from the start of a row, and the
        step = 1                 # second skin sends only those rows
        others = [it for it in items[2:] if it["name"] not in BODY]
        items = items[:2] + others[:cols - 2] + [it for it in items if it["name"] in BODY] + others[cols - 2:]
    CLUT_Y0 = ROWS - step * -(-len(items) // cols)
    free = [(p, 0, 0, 256, CLUT_Y0) for p in range(lv["pages"])]   # free rectangles: page, x, y, w, h
    for it in sorted(items, key=lambda i: -i["idx"].shape[0] * i["idx"].shape[1]):
        h, w = it["idx"].shape
        fit = [f for f in free if f[3] >= w and f[4] >= h]
        if not fit:
            raise SystemExit("the paint does not fit in the game's two pages: %s" % it["name"])
        f = min(fit, key=lambda f: min(f[3] - w, f[4] - h))
        free.remove(f)
        p, x, y, fw, fh = f
        it["page"], it["x"], it["y"] = p, x, y
        if fw - w < fh - h:                                    # cut the rest in two, the bigger piece kept whole
            free += [(p, x + w, y, fw - w, h), (p, x, y + h, fw, fh - h)]
        else:
            free += [(p, x + w, y, fw - w, fh), (p, x, y + h, w, fh - h)]
    vram = np.zeros((ROWS, PAGE_W), np.uint16)
    for n, it in enumerate(items):
        h, w = it["idx"].shape
        for yy in range(h):
            for xx in range(w):
                X = it["page"] * 256 + it["x"] + xx
                vram[it["y"] + yy, X >> 2] |= int(it["idx"][yy, xx]) << (4 * (X & 3))
        cx, cy = (n % cols) * 16, CLUT_Y0 + step * (n // cols)
        vram[cy, cx:cx + 16] = it["clut"]
        it["at"] = cx, cy
        it["tex"] = (TX // 64 + (16 if TY >= 256 else 0) + it["page"], ((TY + cy) << 6) | ((TX + cx) >> 4))
    assert items[0]["name"] == "wheel"
    def tim(x, y, w, h):
        return struct.pack("<2I", 0x10, 2) + struct.pack("<I4H", 12 + w * h * 2, TX + x, TY + y, w, h) + vram[y:y + h, x:x + w].astype("<u2").tobytes()
    first = tim(0, 0, PAGE_W, ROWS)
    skin = [it for it in items if it["name"] in BODY]
    x0, x1 = min(it["at"][0] for it in skin), max(it["at"][0] for it in skin) + 16
    y0, y1 = min(it["at"][1] for it in skin), max(it["at"][1] for it in skin) + 1
    seconds = []
    for k in range(len(skin[0]["yellow"])):
        for it in skin:
            vram[it["at"][1], it["at"][0]:it["at"][0] + 16] = it["yellow"][k]
        seconds.append(tim(x0, y0, x1 - x0, y1 - y0))
    return items, first, seconds


THIN = 0.045                     # metres: a strip of the shell narrower than this is a dot high, or none, on the screen


def calm(tris):
    """The thin strips of the shell (the top of the bumper's step, of the bar over the plate) take the light of the wide face
    they border on. Facing the sky they were much lighter than what is round them, and one dot high: they blinked."""
    shell = [(t, np.array([c["p"] for c in t["c"]])) for t in tris if t["o"] == "body" and t["m"] in PAINT]
    wide, thin = [], []
    for t, p in shell:
        n = np.cross(p[1] - p[0], p[2] - p[0])
        longest = max(np.linalg.norm(p[i] - p[i - 1]) for i in range(3))
        (thin if np.linalg.norm(n) / (longest or 1) < THIN else wide).append((t, p, np.linalg.norm(n)))
    middle = np.array([p.mean(0) for _, p, _ in wide])
    for t, p, _ in thin:
        near = sorted(range(len(wide)), key=lambda i: min(np.linalg.norm(wide[i][1] - c, axis=1).min() for c in p) + .05 * np.linalg.norm(middle[i] - p.mean(0)))[:3]
        best = max(near, key=lambda i: wide[i][2])
        n = np.sum([c["n"] for c in wide[best][0]["c"]], 0)
        for c in t["c"]:
            c["n"] = list(n / np.linalg.norm(n))


def triangles(m, tim):
    """a model as the game will read it -> {piece: [(three corners in metres, middle colour lit from above, holes)]}, for
    ordine.py; holes = None, or (the 3 picture positions, 256 x 256 dots of its picture: True where nothing is drawn: the frame of the rear window)"""
    h = bfl.model(m)
    x0, y0, w, rows = struct.unpack_from("<4H", tim, 12)
    dots = np.frombuffer(tim, "<u2", offset=20, count=w * rows).reshape(rows, w)
    out, empty = {}, {}

    def hole(t, page, table):
        if (page, table) not in empty:
            four = dots[:, (page & 15) * 64 - x0:][:256, :64]
            index = np.stack([four >> 4 * j & 15 for j in range(4)], -1).reshape(four.shape[0], -1)
            nothing = dots[(table >> 6) - y0, (table & 63) * 16 - x0:][:16] == 0
            whole = np.zeros((512, 256), bool)
            whole[y0 & 255:(y0 & 255) + len(index), :index.shape[1]] = nothing[index]
            empty[page, table] = whole
        uv = np.array(t[:6]).reshape(3, 2)
        a, b = uv.min(0), uv.max(0) + 1
        return (uv, empty[page, table]) if empty[page, table][a[1]:b[1], a[0]:b[0]].any() else None
    for i in range(h["nNode"]):
        o = h["nodeo"] + 0xBC * i
        p, mesh = m[o + 0x14], struct.unpack_from("<i", m, o + 0x10)[0]
        if mesh < 0:
            continue
        q = h["mesho"] + mesh
        n, (a, b) = struct.unpack_from("<H", m, q + 0x1A)[0], struct.unpack_from("<2i", m, q + 0x1C)
        out[p] = []
        for k in range(n):
            t = struct.unpack_from("<6BHI", m, h["blobA"] + a + 12 * k)
            corner = [struct.unpack_from("<3h3b", m, h["blobB"] + b + 12 * ((t[7] >> 10 * j & 1023) // 3)) for j in range(3)]
            v, up = np.array([c[:3] for c in corner]) / UNIT, sum(c[4] for c in corner) / 381
            if p in (2, 4):
                v = v * (-1, 1, -1)          # the right-hand wheels are the same one, half turned
            if p < 5:
                v = v + np.array(struct.unpack_from("<3i", m, o + 0x6C)) / 65536
            page, table = h["tex"][t[6]]
            colours = []
            for s in ((.6, .2, .2), (.2, .6, .2), (.2, .2, .6), (.34, .33, .33)):
                u, y = int(sum(c * t[2 * j] for j, c in enumerate(s))), int(sum(c * t[2 * j + 1] for j, c in enumerate(s)))
                d = int(dots[y + (256 if page & 16 else 0) - y0, (page & 15) * 64 - x0 + u // 4]) >> 4 * (u & 3) & 15
                c = int(dots[(table >> 6) - y0, (table & 63) * 16 - x0 + d])
                colours.append([(c >> 5 * j & 31) * 8 for j in range(3)])
            out[p].append((v, np.mean(colours, 0) * (.75 + .5 * up), hole(t, page, table)))
    return out


def build(cue, level="C1", scale=1, plan=None, write=True):
    """plan = what ordine.py found (None: the one kept in ordine.json) -> (file, {piece: which triangle of the source each one is})"""
    lv = LEVELS[level]
    src = json.load(open(os.path.join(ROOT, "build", lv["src"], "panda.json")))
    mats = src["materials"]
    with Disc(cue) as d:
        donor = bfl.blocks(d.find(DONOR % level))
    dm = donor[1]
    dh = bfl.model(dm)
    dnode, dmesh = {}, {}
    for i in range(dh["nNode"]):
        o = dh["nodeo"] + 0xBC * i
        dnode[dm[o + 0x14]] = bytearray(dm[o:o + 0xBC])
        mi = struct.unpack_from("<i", dm, o + 0x10)[0]
        if mi >= 0:
            dmesh[dm[o + 0x14]] = bytearray(dm[dh["mesho"] + mi:dh["mesho"] + mi + 0x4C])
    if plan is None:
        plan = json.load(open(os.path.join(HERE, "ordine.json"))).get(level, {})
    calm(src["tris"])
    rank, over = {t: i for i, t in enumerate(plan.get("order", []))}, set(plan.get("over", []))
    if over and any(part_of(src["tris"][i], lv) != 5 for i in over):
        raise SystemExit("ordine.json is of another model: python3 remaster/tools/ordine.py <disc.cue>")
    for i, t in enumerate(src["tris"]):
        t["i"] = i
    tris = [(8 if t["i"] in over else part_of(t, lv), t) for t in sorted(src["tris"], key=lambda t: rank.get(t["i"], -1))]
    tris = [(p, t) for p, t in tris if p]
    used = set()                 # one layout of pictures for all the files that share a place in picture memory: in an
    for other in LEVELS.values():            # arcade race the rival's E3 pictures are loaded over the player's D3 (GAME/8007F460)
        if (other["at"], other["pages"], other["rows"]) == (lv["at"], lv["pages"], lv["rows"]):
            for t in json.load(open(os.path.join(ROOT, "build", other["src"], "panda.json")))["tris"]:
                if part_of(t, other):
                    used.add(t["m"])
    items, tim, skins = atlas(mats, used, os.path.join(ROOT, "build", lv["src"], "tex"), lv)
    slots = [0] * 7 + [1, 1] + [2] * 4 + [3] * 4 + [4] * 4 + list(range(5, len(items)))   # item of each paint number
    by_img = {it["name"]: (slots.index(n), it) for n, it in enumerate(items)}
    flat = next((it for it in items if it["name"] == "#flat"), None)
    centre = {}
    for p, o in enumerate(("wheel_FL", "wheel_FR", "wheel_RL", "wheel_RR"), 1):
        P = np.array([c["p"] for q, t in tris if t["o"] == o for c in t["c"]])
        centre[p] = (P.min(0) + P.max(0)) / 2
    h0 = float(np.mean([centre[p][2] for p in centre])) - WHEEL_Y
    twin = []                    # the game shows a wheel from either face, by where the camera is (GAME/800A26F4): the
    for p, t in tris:            # wheel's outer face gets a twin on the inner side, as the game's own wheels have
        if p == 1:
            P = np.array([c["p"] for c in t["c"]])
            n = np.cross(P[1] - P[0], P[2] - P[0])
            if abs(n[1]) > 0.7 * (np.linalg.norm(n) or 1):
                cs = [dict(c, p=[c["p"][0], 2 * centre[1][1] - c["p"][1], c["p"][2]], n=[c["n"][0], -c["n"][1], c["n"][2]]) for c in t["c"]]
                twin.append((1, dict(t, c=cs[::-1])))
    tris += twin

    def game(p, part):
        g = np.array([p[0], p[2] - h0, p[1]])
        if part < 5:
            c = centre[part]
            g -= np.array([c[0], c[2] - h0, c[1]])
        return g

    report, coarse = {}, dict.fromkeys(range(15), lv["merge"])   # a piece over the game's 341 corners: nearby directions are merged, step by step
    while True:
        parts = {}
        for part, t in tris:
            if part in (2, 3, 4):
                continue             # one wheel shape for the four (the game's way): each wheel's place turns it the right way round
            P = parts.setdefault(part, {"v": {}, "t": [], "i": []})
            n, it = by_img[mats[t["m"]]["image"]] if mats[t["m"]]["image"] else by_img["#flat"]
            h, w = it["idx"].shape
            ids, uvs = [], []
            for c in t["c"]:
                g = np.round(game(c["p"], part) * UNIT * scale).astype(int)
                nn = np.array([c["n"][0], c["n"][2], c["n"][1]])
                nb = np.clip(np.round(nn / (np.linalg.norm(nn) or 1) * 127), -127, 127).astype(int)
                key = (tuple(g), tuple(nb // (8 << coarse.get(part, 0))) if coarse.get(part, 0) < 4 else 0)
                if key not in P["v"]:
                    P["v"][key] = (len(P["v"]), g, nb)
                ids.append(P["v"][key][0])
                if it is flat:
                    k = it["flats"].index(t["m"])
                    uvs.append((it["x"] + 8 * k + (1, 6, 1)[len(uvs)], it["y"] + (1, 1, 6)[len(uvs)]))
                else:
                    u = it["x"] + min(w - 1, max(0, int(c["uv"][0] * w)))
                    v = it["y"] + min(h - 1, max(0, int((1 - c["uv"][1]) * h)))
                    uvs.append((u, v))
            if len(set(ids)) == 3:
                P["i"].append(t.get("i"))
                P["t"].append((uvs[::-1], n, ids[::-1], t["m"] in PAINT))   # the game's z runs the other way: mirrored place, corners reversed
        heavy = [p for p, P in parts.items() if len(P["v"]) > 341 and coarse.get(p, 0) < 4]
        if not heavy:
            break
        for p in heavy:
            coarse[p] = coarse.get(p, 0) + 1
    order = [0, 1, 2, 3, 4, 5, 6, 7, 8, 14]
    order = [p for p in order if p == 0 or p in parts or (p <= 4 and not lv["one"])]
    blobA, blobB, meshes = b"", b"", {}
    for part in order[1:]:
        if part in (2, 3, 4):
            meshes[part] = meshes[1]
            continue
        P = parts[part]
        if len(P["v"]) > 341:
            raise SystemExit("part %d has %d corners, the game's limit is 341 a piece" % (part, len(P["v"])))
        m = bytearray(dmesh[part])
        vs = sorted(P["v"].values(), key=lambda v: v[0])
        rad = max(float(np.linalg.norm(v[1])) for v in vs) / UNIT / scale
        struct.pack_into("<i", m, 8, int(rad * 65536))
        if scale != 1:
            for k in (0xC, 0x10, 0x14):
                struct.pack_into("<i", m, k, int(0x8000 / scale))
        struct.pack_into("<H", m, 0x1A, len(P["t"]))
        if part == 7:
            struct.pack_into("<h", m, 0x4A, BEHIND)
        if part == 6 and "windows" in plan:
            struct.pack_into("<h", m, 0x4A, plan["windows"])
        struct.pack_into("<2i", m, 0x1C, len(blobA), len(blobB))
        for _, g, nb in vs:
            blobB += struct.pack("<3h3b3B", *[int(x) for x in g], *[int(x) for x in nb], 0x80, 0x80, 0x80)
        for uvs, n, ids, shiny in P["t"]:
            w = ids[0] * 3 | ids[1] * 3 << 10 | ids[2] * 3 << 20 | (0x80000000 if shiny else 0)
            blobA += struct.pack("<6BHI", *[x for uv in uvs for x in uv], n, w)
        meshes[part] = m
        report["part %d" % part] = {"triangles": len(P["t"]), "corners": len(vs), "directions merged": coarse.get(part, 0)}
    nodes = []
    idx = {p: i for i, p in enumerate(order)}
    kids5 = [p for p in order if p > 5]
    for p in order:
        n = bytearray(dnode[p])
        nxt = child = par = -1
        if p == 0:
            child = idx[5]
        elif p <= 5:
            par = idx[0]
            nxt = idx[p - 1] if p - 1 in idx and p > 1 else -1
            if p == 5 and kids5:
                child = idx[kids5[-1]]
        else:
            par = idx[5]
            k = kids5.index(p)
            nxt = idx[kids5[k - 1]] if k else -1
        lk = lambda i: -1 if i < 0 else i * 0xBC
        struct.pack_into("<4i", n, 4, lk(nxt), lk(child), lk(par), -1 if p == 0 else (order.index(p) - 1) * 0x4C)
        if 1 <= p <= 4:
            c = centre[p]
            for o in (0x3C, 0x6C):
                struct.pack_into("<3i", n, o, int(c[0] * 65536), int(WHEEL_Y * 65536), int(c[1] * 65536))
        nodes.append(bytes(n))
    texs = b"".join(struct.pack("<2H", *items[n]["tex"]) for n in slots)
    mesh_bytes = b"".join(bytes(meshes[p]) for p in order[1:])
    head = struct.pack("<8H2i", len(slots), len(nodes), len(order) - 1, 0, 0, 0, 0, 0, len(blobB), len(blobA))
    model = head + texs + b"".join(nodes) + mesh_bytes + blobB + blobA
    out = list(donor)                          # car data, inside view and its paint stay the Mini's (lighter files: none)
    out[1], out[2], out[4], out[5] = model, b"", b"", tim
    out += [b""] * (11 - len(out)) + skins     # item 11 in all five (the game's lighter files stop at 7 items, the four
                                               # small pictures left out): the yellow colour tables, to load over item 5's;
                                               # in C1 item 12 too: the ones for a race
    data = b"".join(struct.pack("<I", len(b)) + b for b in out)
    if scale == 1 and len(data) > ROOM[level]:
        raise SystemExit("PANDA_%s: %d bytes, the disc has room for %d" % (level, len(data), ROOM[level]))
    sources = {p: P["i"] for p, P in parts.items()}
    sources.update({p: sources[1] for p in (2, 3, 4) if 1 in sources})
    if not write:
        return data, sources
    os.makedirs(os.path.join(ROOT, "build/auto"), exist_ok=True)
    name = "PANDA_%s.BFL" % level if scale == 1 else "PANDA_%s_x%d.BFL" % (level, scale)
    open(os.path.join(ROOT, "build/auto", name), "wb").write(data)
    report["total triangles"] = sum(v["triangles"] for v in report.values())
    report["file bytes"] = len(data)
    report["yellow skin (x, y, w, h)"] = struct.unpack_from("<4H", skins[0], 12)
    report["pictures"] = {it["name"]: {"colours before": it["colours"], "size": list(it["idx"].shape[::-1])} for it in items}
    report["wheel centres (m)"] = {p: [round(float(x), 3) for x in centre[p]] for p in centre}
    json.dump(report, open(os.path.join(ROOT, "build/auto/report-%s.json" % level), "w"), indent=1)
    print("AUTO %s: %d bytes, %d triangles (%s)" % (name, len(data), report["total triangles"],
          ", ".join("%s %d/%d" % (k[5:], v["triangles"], v["corners"]) for k, v in report.items() if k.startswith("part "))))
    return data, sources


if __name__ == "__main__":
    if len(sys.argv) < 2:
        raise SystemExit(__doc__)
    for _lv in LEVELS:
        build(sys.argv[1], _lv, int(sys.argv[sys.argv.index("--scale") + 1]) if "--scale" in sys.argv else 1)
