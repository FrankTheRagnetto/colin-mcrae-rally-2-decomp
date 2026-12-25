#!/usr/bin/env python3
"""disegno.py — the Panda's two technical drawings of the car menu (front, rear), in the game's own format and hand.

    python3 remaster/tools/disegno.py [--check]    -> build/panda/{front,rear}.tim + .png (as the page shows them)

The game's: 220x200 points, 16 colours, table at 944,4, points at 704,0 (front) and 640,0 (rear); colour 15 is a hole,
0-14 go from the darkest line to almost the page (the page shows them at half strength). Two inks: dark for outline, lamps,
bumper; middle for glass, creases, grille; lines about 2 points wide, 1 when fine. 95.5 points a metre, the wheels
stand on row 186, the middle is x = 110: measured on the Mini (1.50 m) and the Peugeot (1.76 m).
The lines are strokes with round corners traced on the straight front and rear views of cars/panda/panda.glb at that same scale
(tools/disegno_viste.py). --check makes the views again, lays the drawing over them and says how far the outline is.
Left half only: the right one is its mirror, but for wipers, plates and the little tow eye.
"""
import math, os, struct, subprocess, sys
import numpy as np
from PIL import Image, ImageDraw
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "build/panda")
GLB = os.path.join(ROOT, "cars/panda/panda.glb")
W, H, K = 220, 200, 16                       # size; every point is drawn 16x16 times finer, then averaged
CLUT = [0xA907, 0x2927, 0x2D27, 0x2928, 0x2D28, 0x3149, 0x3169, 0x358A, 0x3DCC, 0x3DCD, 0x41CD, 0x41EE, 0x460E, 0x460F, 0x4E30, 0]
PAGE = (72, 88, 112)
TINT = (3.8, 4.25, 4.95)                     # the page's own tint over the picture, read on a screen of the game
SHOWN = np.array([[(c >> s & 31) * t for s, t in zip((0, 5, 10), TINT)] for c in CLUT[:15]] + [PAGE], float)
DARK, MID = (tuple(int(v) for v in SHOWN[i]) for i in (0, 8))
FONT = {"X": "1001 1001 0110 0110 0110 1001 1001", "0": "0110 1001 1001 1001 1001 1001 0110"}
SMALL = {"X": "101 101 010 101 101", "0": "010 101 101 101 010"}


def rounded(pts, r, closed):
    """The same line with its corners made round (r = one radius, or one a corner)."""
    n, out = len(pts), []
    rs = r if isinstance(r, (list, tuple)) else [r] * n
    for i, p in enumerate(pts):
        p = np.array(p, float)
        if rs[i] <= 0 or (not closed and i in (0, n - 1)):
            out.append(p)
            continue
        a, b = np.array(pts[i - 1], float) - p, np.array(pts[(i + 1) % n], float) - p
        la, lb = np.hypot(*a), np.hypot(*b)
        k = min(rs[i], la * .5, lb * .5)
        s, e = p + a / la * k, p + b / lb * k
        out += [(1 - t) ** 2 * s + 2 * t * (1 - t) * p + t * t * e for t in np.linspace(0, 1, 13)]
    return [tuple(q) for q in out]


class Sheet:
    def __init__(self):
        self.im = Image.new("RGB", (W * K, H * K), PAGE)
        self.d = ImageDraw.Draw(self.im)

    def _line(self, pts, ink, w):
        P, rad = [(x * K, y * K) for x, y in pts], w * K / 2
        for (x0, y0), (x1, y1) in zip(P, P[1:]):
            l = math.hypot(x1 - x0, y1 - y0) or 1
            nx, ny = -(y1 - y0) / l * rad, (x1 - x0) / l * rad
            self.d.polygon([(x0 + nx, y0 + ny), (x1 + nx, y1 + ny), (x1 - nx, y1 - ny), (x0 - nx, y0 - ny)], fill=ink)
        for x, y in P[1:-1]:
            self.d.ellipse((x - rad, y - rad, x + rad, y + rad), fill=ink)

    def path(self, pts, ink=DARK, w=2, r=2, closed=False, fill=False, both=True):
        """fill: what is behind disappears; both: its mirror too."""
        for m in ((0, 1) if both else (0,)):
            q = rounded([(220 - x, y) if m else (x, y) for x, y in pts], r, closed)
            if fill:
                self.d.polygon([(x * K, y * K) for x, y in q], fill=PAGE)
            if ink:
                self._line(q + [q[0], q[1]] if closed else q, ink, w)

    def ring(self, x, y, rx, ry=None, ink=DARK, w=2, fill=True, both=True):
        ry = ry or rx
        self.path([(x + rx * math.cos(a), y + ry * math.sin(a)) for a in np.linspace(0, 2 * math.pi, 48, endpoint=False)], ink, w, 0, True, fill, both)

    def box(self, x0, y0, x1, y1, ink=DARK, w=2, r=1.5, fill=True, both=False):
        self.path([(x0, y0), (x1, y0), (x1, y1), (x0, y1)], ink, w, r, True, fill, both)

    def points(self):
        a = np.asarray(self.im, float).reshape(H, K, W, K, 3).mean((1, 3))
        return np.abs(a[:, :, None] - SHOWN[None, None]).sum(-1).argmin(-1).astype(np.uint8)


def text(idx, x, y, font, shade):
    """The plate's own letters, point by point."""
    for ch in "XX 000XX":
        if ch == " ":
            x += 2
            continue
        rows = font[ch].split()
        for j, row in enumerate(rows):
            for i, bit in enumerate(row):
                if bit == "1":
                    idx[y + j, x + i] = shade
        x += len(rows[0]) + 1
    return x


# the car's outline, left half, from the middle of the roof down to the bottom of the wheel arch (same in both views)
SHELL = [(110, 38.6), (72, 39.2), (59.5, 42.2), (54.5, 50), (46.6, 67), (41, 88.5), (38.6, 101), (37.4, 111), (37.2, 117.5), (34.9, 123), (34.9, 159)]
SHELL_R = [0, 8, 6, 8, 12, 12, 8, 8, 3, 3, 0]


def common(s):
    s.path([(109.5, 10), (109.5, 38)], MID, 1, 0, both=False)                                    # aerial
    s.path([(37.3, 157), (37.3, 186.4), (52.6, 186.4), (52.6, 157)], DARK, 2, 4, fill=True)  # wheels
    s.path([(61.5, 41.5), (61.5, 32.3), (66, 32.3), (67.2, 39)], DARK, 1.8, 2, fill=True)      # roof rails
    s.path([(41.5, 86.2), (38.6, 85.4), (26, 85.2), (25.2, 95.2), (39.4, 96.6)], DARK, 2, [0, 2, 4, 4, 0], fill=True)   # mirrors
    q = rounded(SHELL, SHELL_R, False)
    s.d.polygon([(x * K, y * K) for x, y in q + [(220 - x, y) for x, y in q[::-1]]], fill=PAGE)


def front():
    s = Sheet()
    common(s)
    s.path([(40, 159.3), (54, 159.6), (74, 162), (80, 162)], DARK, 2, 4)                     # the sills under the bumper
    s.path([(38, 112), (38.6, 126), (40, 159)], MID, 1.4, 8)                                   # wheel-arch plastic
    s.path([(110, 45.6), (67.5, 46.2), (59, 66), (50.4, 88), (110, 89.4)], MID, 1.4, [0, 5, 0, 4, 0], fill=True)       # windscreen: rubber
    s.path([(110, 48.8), (69.6, 49.3), (62.5, 66), (55, 84.6), (110, 85.8)], MID, 2.6, [0, 4, 0, 3, 0])                # and glass
    s.path([(62, 84.2), (107, 81.8)], MID, 1.5, 0, both=False)                                 # wipers
    s.path([(105, 82), (155, 78.6)], MID, 1.5, 0, both=False)
    s.path([(107, 81.8), (108.5, 87.5)], MID, 1, 0, both=False)
    s.path([(130, 80.4), (133, 87.5)], MID, 1, 0, both=False)
    s.path([(56.4, 47.8), (49, 80), (43.5, 92.5)], MID, 1, 12)                                 # door edge along the pillar
    s.path([(50, 88.5), (47.2, 96), (47.4, 104)], DARK, 1.7, 5)                                # bonnet
    s.path([(66, 90.4), (68.6, 107.6)], MID, 1.4, 0)
    s.path([(110, 108.6), (73.6, 108.6)], DARK, 2, 0)
    s.path([(47.4, 124), (43.5, 124), (39.4, 129)], MID, 1.4, 3)                               # bumper: seam to the arch, top edge
    s.path([(110, 126.2), (47.6, 126.2)], MID, 1.5, 0)
    s.path([(47.4, 104.6), (73.6, 109), (73.6, 123.5), (47.8, 123.9)], DARK, 2, [3, 2, 2, 4], True, True)            # headlamps
    s.path([(52, 106.2), (52, 113), (48, 116)], MID, 1, 2)
    s.ring(62.6, 114.8, 7.2, 7, MID, 1.5)
    s.ring(62.6, 114.8, 3.6, None, MID, 1)
    s.box(78, 111.4, 142, 123.2, DARK, 2, 2)                                                 # grille
    for y in (114.5, 117.4, 120.4):
        s.path([(79.5, y), (110, y)], MID, 1.5, 0)
    s.ring(110, 117, 6, None, DARK, 1.8, both=False)
    s.path([(106.5, 117), (113.5, 117)], MID, 1.6, 0, both=False)
    s.box(59, 128.4, 62.4, 131.2, MID, 1, .5, both=True)                                         # tow eye covers
    s.path([(75.6, 144.2), (56, 145.4), (53, 147.4), (55, 150.4), (64, 155.4), (75.6, 156)], DARK, 1.8, [0, 3, 2, 3, 3, 0])   # fog lamps
    s.ring(69.6, 150, 4.6, None, MID, 1.5)
    s.path([(110, 135.4), (75.8, 135.4), (75.8, 156), (80, 163.6), (110, 163.6)], DARK, 2, [0, 3, 3, 3, 0], fill=True)      # lower grille
    s.path([(110, 139.6), (77, 139.6)], MID, 1.4, 0)
    for y in (146.6, 154.4, 158.8):
        s.path([(82, y), (110, y)], MID, 1.5, 0)
    s.path([(82, 143.4), (82, 159)], MID, 1.4, 0)
    s.path([(110, 151), (110, 163)], MID, 2.4, 0, both=False)
    s.box(92, 141.6, 128, 151, DARK, 1.8, 1)
    s.path(SHELL + [(38, 159.3)], DARK, 2.1, SHELL_R + [0])
    idx = s.points()
    text(idx, 96, 144, SMALL, 4)
    return idx


def rear():
    s = Sheet()
    common(s)
    s.path([(52.6, 160), (70, 160), (71.5, 157), (76, 157)], DARK, 2, 1)                                        # floor
    s.path([(40, 159.3), (54, 158), (56.4, 153), (61, 151), (74, 151)], DARK, 2, [0, 3, 3, 3, 0])
    s.path([(38, 112), (38.6, 126), (40, 159)], MID, 1.4, 8)                                   # wheel-arch plastic
    s.path([(110, 42.4), (69, 42.4), (62, 45.2)], MID, 1.4, 4)                                 # edge of the roof
    s.path([(110, 45.4), (66, 45.4), (63.6, 47.4), (58.4, 86.4), (110, 87.8)], MID, 1.4, [0, 3, 2, 3, 0])              # window: black band
    s.path([(110, 51.2), (70.6, 51.2), (66, 81.8), (110, 81.8)], MID, 2.6, [0, 4, 4, 0], fill=True)                    # and glass
    s.box(99.5, 46.9, 120.5, 49.6, MID, 1, .5)                                                 # high brake light
    s.path([(72, 85), (110, 82.4)], MID, 1.5, 0, both=False)                                   # wiper
    s.ring(110, 83, 2, None, MID, 1.5, both=False)
    s.path([(56.6, 47.8), (47.4, 80), (45, 87.5), (41.8, 88.5)], MID, 1, [0, 12, 4, 0])        # side window
    s.path([(57.4, 88), (55.4, 112), (52.6, 119), (52.6, 121)], MID, 1.4, 5)                   # tailgate
    s.path([(110, 121.2), (45, 121.2), (39.2, 127.5)], DARK, 2, [0, 4, 0])
    s.path([(110, 124.4), (46, 124.4)], MID, 1.4, 0)
    s.path([(60, 45.6), (63.4, 47.4), (58.4, 86), (55.6, 101), (53.2, 114.8), (45, 114.8), (47.6, 92), (55, 60)], DARK, 2, [2, 2, 8, 8, 3, 3, 8, 8], True, True)   # lamps
    for y, a, b in ((87.6, 48.8, 58), (93.8, 48, 56.6), (98.4, 47.4, 55.8), (108.8, 46.2, 54)):
        s.path([(a, y), (b, y)], MID, 1.4, 0)
    s.path([(58.8, 53), (54.6, 86.6)], MID, 1, 0)
    s.ring(110, 94, 5.6, None, DARK, 1.8, both=False)                                          # badge
    s.path([(107, 94), (113, 94)], MID, 1.6, 0, both=False)
    s.path([(103.6, 98.3), (78.6, 98.3), (78.6, 102.5), (110, 102.5)], MID, 1.4, [0, 1, 1, 0]) # grip over the plate
    s.path([(81.4, 103), (81.4, 118), (110, 118)], MID, 1.4, 2)
    s.box(85, 104.9, 135, 115.8, DARK, 1.9, 1.2)
    s.path([(110, 133.4), (74.6, 133.4), (74.6, 155), (78.6, 160.4), (110, 160.4)], DARK, 2, [0, 3, 3, 3, 0], fill=True)    # bumper plastic
    s.path([(110, 140), (76, 140)], MID, 1.4, 0)
    for x in (93, 110, 127):
        s.path([(x - 2.8, 160), (x - 2.8, 145), (x + 2.8, 145), (x + 2.8, 160)], MID, 1.5, 1, both=False)
    s.ring(154, 137, 1.8, None, MID, 1.4, both=False)                                          # tow eye
    s.path(SHELL + [(38, 159.3)], DARK, 2.1, SHELL_R + [0])
    idx = s.points()
    text(idx, 93, 107, FONT, 6)
    return idx


def tim(idx, x):
    p = (idx[:, 0::2] | idx[:, 1::2] << 4).astype(np.uint8).tobytes()
    return (struct.pack("<2I", 0x10, 8) + struct.pack("<I4H16H", 44, 944, 4, 16, 1, *CLUT)
            + struct.pack("<I4H", 12 + len(p), x, 0, W // 4, H) + p)


def check(name, idx):
    view = np.array(Image.open(os.path.join(OUT, "view_%s.png" % name)).convert("RGBA"))
    solid = view[..., 3].reshape(H, 8, W, 8).mean((1, 3)) > 25
    from PIL import Image as I
    ink = I.fromarray(np.where(idx < 15, 0, 255).astype(np.uint8)).copy()
    ImageDraw.floodfill(ink, (0, 0), 100)
    ours = np.array(ink) != 100
    far = []
    for y in range(40, 186):
        a, b = np.nonzero(solid[y])[0], np.nonzero(ours[y])[0]
        if len(a) and len(b):
            far += [abs(int(a[0]) - int(b[0])), abs(int(a[-1]) - int(b[-1]))]
    print("%s: outline against the model, rows 40-185: mean %.2f points, worst %d" % (name, np.mean(far), max(far)))
    big = Image.fromarray(view).convert("RGB")
    line = Image.fromarray(np.uint8(SHOWN[idx])).resize((W * 8, H * 8), 0)
    Image.blend(big, line, .55).save(os.path.join(OUT, "check_%s.png" % name))


if __name__ == "__main__":
    if "--check" in sys.argv:
        subprocess.run([os.environ.get("BLENDER", "blender"), "-b", "--factory-startup", "--python", os.path.join(ROOT, "tools/disegno_viste.py"), "--", GLB, OUT], check=True, stdout=subprocess.DEVNULL)
    for name, draw, x in (("front", front, 704), ("rear", rear, 640)):
        idx = draw()
        t = tim(idx, x)
        assert len(t) == 22064
        open(os.path.join(OUT, name + ".tim"), "wb").write(t)
        Image.fromarray(np.uint8(SHOWN[idx])).save(os.path.join(OUT, name + ".png"))
        print("DISEGNO %s.tim: %d bytes, %d points of line" % (name, len(t), (idx < 15).sum()))
        if "--check" in sys.argv:
            check(name, idx)
