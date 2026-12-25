"""contagiri.py — the race's two rev counters (EFFECTS.TXB). bar(file): the digital one, below. dial(file): the needle
one (picture 59, 128 x 80), drawn again: same ring, same places, same
red from 7. The game's has ten marks every 1,000 revs, 2.4 rows each: they run into one another. Ours has five, on a dark ring,
so an edge always fades to a colour we know; the numbers are those of caratteri.py with the same shadow.

Both -> the file, same length.
"""
import math, struct
import caratteri
ITEM, W, H = 59, 128, 80
CX, CY, RX, RY = 60.5, 40.0, 60.0, 39.4              # the ring's middle and half sizes (a point is 1.6 times as tall as wide)
IN, LONG = .82, .775                                # where the marks begin: short, and the one of each 1,000
WHITE, RED, DARK = (30, 30, 30), (28, 4, 1), (4, 4, 5)
CLEAR, NIGHT = 15, 14
NUMBERS = {'0': (92, 56), '1': (73, 64), '2': (48, 64), '3': (29, 55), '4': (20, 39), '5': (29, 24), '6': (48, 15), '7': (73, 15), '8': (92, 23)}
KRPM = ["#........ .......", "#........ .......", "#.#.##.###.#####.", "##..#..#.#.#.#.#.", "#.#.#..###.#.#.#.", "......." "#.........."]
FINE = 8


def mark(x, y):
    """-> None outside, else (0 dark or 1 lit, red or not), at a point of the picture"""
    dx, dy = (x - CX) / RX, (y - CY) / RY
    r = math.hypot(dx, dy)
    if r > 1 or r < LONG:
        return None
    k = ((math.degrees(math.atan2(dy, dx)) - 36) % 360) / 36          # thousands of revs, from 0 at the lower right
    k -= 10 * (k > 9.8)                              # just before 0
    if not -.07 < k < 8.07:
        return None
    near = round(k * 5) / 5
    whole = abs(near - round(near)) < .01
    lit = abs(k - near) < (.058 if whole else .048)   # of a step of 0.2: more white than dark, as the game's ring
    if r < IN and not (whole and lit):
        return None
    return int(lit), near >= 6.99


def places(data, item, w, h):
    """-> (where a picture's 16 colours are, where its points are)"""
    o = 0
    for _ in range(item):
        o += 4 + struct.unpack_from("<I", data, o)[0]
    p = o + 12                                       # after the length and the picture's own head
    n = struct.unpack_from("<I", data, p)[0]
    if struct.unpack_from("<2H", data, p + n + 8) != (w // 4, h):
        raise SystemExit("EFFECTS.TXB: picture %d is not the one we know" % item)
    return p + 12, p + n + 12


def bar(data):
    """The digital rev counter: one drawing of 160 x 70 three times on one place, with
    the colours of the glow (60), of the lit steps (61) and of the empty ones (62). The empty steps get a dark
    glass of their lit colour, and the numbers below are drawn again: the 6 was a b."""
    out, w, h = bytearray(data), 160, 70
    lit = places(data, 61, w, h)[1]
    get = lambda q, x, y: data[q + (y * w + x) // 2] >> 4 * (x & 1) & 15
    low = [max([y for y in range(h) if get(lit, x, y) in (1, 2, 3, 4, 6)], default=-1) for x in range(w)]
    white, night = 15, 14
    for item in (60, 61, 62):
        c, q = places(data, item, w, h)
        def put(x, y, v):
            i = q + (y * w + x) // 2
            out[i] = out[i] & 0x0F | v << 4 if x & 1 else out[i] & 0xF0 | v
        struct.pack_into("<H", out, c + 2 * night, 0x0842)
        for x in range(w):                           # the old numbers: white, under the line that closes the steps
            floor = max(low[max(0, x - 1):x + 2])
            for y in range(floor + 2, h):
                if floor >= 0 and get(q, x, y) == white:
                    put(x, y, 0)
        for n, x in ((2, 9), (3, 28), (4, 52), (5, 77), (6, 106), (7, 138)):
            rows = caratteri.L[str(n)][1].split()
            wide = len(rows[0])
            top = min(max(low[x - 3:x + 4]) + 4, h - 8)
            for d, v in ((1, night), (0, white)):
                for j, row in enumerate(rows):
                    for i, k in enumerate(row):
                        if k == '#':
                            put(x - wide // 2 + i + d, top + j + d, v)
        if item == 62:                               # colours 1-4 are the blue steps, 6 the red ones
            struct.pack_into("<4H", out, c + 2, *[0x1CC2] * 4)
            struct.pack_into("<H", out, c + 12, 0x0C47)
    return bytes(out)


def dial(data):
    out = bytearray(data)
    c, q = places(data, ITEM, W, H)
    mix = lambda a, k: sum(round(d + (e - d) * k) << 5 * i for i, (e, d) in enumerate(zip(a, DARK)))
    colours = {k: mix(WHITE, k / 7) for k in range(1, 8)}
    colours.update({7 + k: mix(RED, k / 5) for k in range(1, 6)})
    colours[NIGHT], colours[CLEAR], colours[0], colours[13] = mix(WHITE, 0), 0, 0, mix(WHITE, 0)
    for k, v in colours.items():
        struct.pack_into("<H", out, c + 2 * k, v)
    grid = [[CLEAR] * W for _ in range(H)]
    for y in range(H):
        for x in range(W):
            s = [mark(x + (i + .5) / FINE, y + (j + .5) / FINE) for j in range(FINE) for i in range(FINE)]
            on = [v for v in s if v]
            if len(on) * 2 < len(s):
                continue
            lit = sum(v[0] for v in on) / len(on)
            red = sum(v[1] for v in on) * 2 > len(on)
            k = round(lit * (5 if red else 7))
            grid[y][x] = NIGHT if not k else k + 7 if red else k
    def stamp(rows, x0, y0, value):
        for dx, dy, v in ((1, 1, NIGHT), (0, 0, value)):
            for j, row in enumerate(rows):
                for i, a in enumerate(row):
                    if a == '#':
                        grid[y0 + j + dy][x0 + i + dx] = v
    for a, (x, y) in NUMBERS.items():
        rows = caratteri.L[a][1].split()
        stamp(rows, x - len(rows[0]) // 2, y - 3, 12 if a in "78" else 7)
    stamp([r.replace(' ', '') for r in KRPM], 54, 44, 7)
    for y in range(H):
        for x in range(0, W, 2):
            out[q + y * W // 2 + x // 2] = grid[y][x] | grid[y][x + 1] << 4
    return bytes(out)
