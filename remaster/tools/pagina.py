"""pagina.py — what the page of the cars shows, packed into the menu program (src/unpack.c, src/cars.c).

The game kept two drawings a car there, as they are: 618 KB. Packed they are 92 KB, and in the room left goes, for every
car and every colour, the full model and the full paint of its own file: the page never reads the disc.
Of a paint only the places its model really shows are kept (the rest is made empty: it packs to nothing); a second colour is
kept as what differs from the first one.
"""
import os, struct, zlib
import numpy as np
from PIL import Image, ImageDraw
import bfl
SLOTS = 22                                   # the 21 cars, then the yellow Panda
PANDA, YELLOW = 14, 21
FIRST = {1: 0, 2: 0, 3: 0, 5: 4, 6: 4, 7: 4, 13: 12, 21: 14}      # colour -> the colour it is kept as a difference from
MODEL_ROOM, PAINT_ROOM, DRAWING_ROOM = 0x7000, 65300, 22064        # src/cars.c


def pack(x):
    """RFC 1951, no header. src/unpack.c does not know pieces "left as they were": none comes out of our data"""
    best = None
    for how in (0, 1):
        for memory in range(4, 10):
            c = zlib.compressobj(9, 8, -15, memory, how)
            z = c.compress(x) + c.flush()
            if best is None or len(z) < len(best):
                best = z
    assert zlib.decompress(best, -15) == x
    return best


def shown(model, paint):
    """the paint with only what the model's triangles use, and the colour tables"""
    h = bfl.model(model)
    if struct.unpack_from("<4H", paint, 12) != (640, 0, 128, 255) or len(paint) != PAINT_ROOM or len(model) > MODEL_ROOM:
        raise SystemExit("pagina.py: a car file is not as we know them")
    pages = [Image.new("1", (256, 256)) for _ in range(2)]
    draw = [ImageDraw.Draw(p) for p in pages]
    keep = np.zeros((255, 128), bool)
    for o in range(h["blobA"], h["blobC"], 12):
        t = struct.unpack_from("<6BHI", model, o)
        corners = [(t[0], t[1]), (t[2], t[3]), (t[4], t[5])]
        page = (h["tex"][t[6]][0] & 15) - 10
        draw[page].polygon(corners, fill=1, outline=1)
        draw[page].line(corners + corners[:1], fill=1, width=3)
    for page in (0, 1):
        keep[:, 64 * page:64 * page + 64] = np.array(pages[page])[:255].reshape(255, 64, 4).any(2)
    for _, table in h["tex"]:
        x, y = (table & 63) * 16 - 640, table >> 6
        keep[y:y + 2, x:x + 16] = True
    v = np.frombuffer(paint, "<u2", offset=20).reshape(255, 128).copy()
    v[~keep] = 0
    return paint[:20] + v.tobytes()


def over(paint, tim):
    """a second picture (the yellow colour tables) laid over a paint"""
    x, y, w, h = struct.unpack_from("<4H", tim, 12)
    a = np.frombuffer(paint, "<u2", offset=20).reshape(255, 128).copy()
    a[y:y + h, x - 640:x - 640 + w] = np.frombuffer(tim, "<u2", offset=20).reshape(h, w)
    return paint[:20] + a.tobytes()


def cars(d):
    """-> [(model, paint)] as they are in the cars' own files on the disc"""
    slus, base, out = d.read("/SLUS_012.22"), 0x80010000 - 0x800, []
    for i in range(21):
        p = struct.unpack_from("<I", slus, 0x800491CC - base + 4 * i)[0] - base
        name = slus[p:p + 8].split(b"\0")[0].decode()
        f = bfl.blocks(d.read(("/CMR2/CARS/CARS%d/%sC1.BFL" % (i // 5 + 1, name)) if i < 20 else "/CMR2/CARS/%sC1.BFL" % name))
        out.append((f[1], shown(f[1], f[5])))
        if i == PANDA:
            yellow = f[1], over(out[-1][1], f[11])
    return out + [yellow]


def pieces(d, drawings):
    """drawings = [(front, rear)] of the 13 base models, then the Panda's. -> list of (key, packed bytes); keys: ("model", car),
    ("paint", car), ("front", n), ("rear", n); {car: car whose model it shares}
    and {car: car its model is kept as a difference from}"""
    all_, out, same, differs, kept = cars(d), [], {}, {}, {}
    for i, (model, paint) in enumerate(all_):
        if model in kept:
            same[i] = kept[model]
        else:
            kept[model] = i
            j = FIRST.get(i)
            if j is not None and len(all_[j][0]) == len(model):      # the same car: a few bytes of difference
                differs[i] = j
                model = (np.frombuffer(model, np.uint8) ^ np.frombuffer(all_[j][0], np.uint8)).tobytes()
            out.append((("model", i), pack(model)))
        if i in FIRST:
            paint = (np.frombuffer(paint, np.uint8) ^ np.frombuffer(all_[FIRST[i]][1], np.uint8)).tobytes()
        out.append((("paint", i), pack(paint)))
    for n, (front, rear) in enumerate(drawings):
        for key, t in (("front", n), front), (("rear", n), rear):
            if len(t) != DRAWING_ROOM:
                raise SystemExit("pagina.py: a drawing is not as we know them")
            out.append((key, pack(t)))
    return out, same, differs


def lay(d, drawings, start, end):
    """-> (bytes for [start, end), bytes that go on after the pages, how to fill the table once we know where that is)"""
    out, same, differs = pieces(d, drawings)
    out.sort(key=lambda p: -len(p[1]))
    room, more, at = bytearray(), bytearray(), {}
    for key, z in out:
        if start + len(room) + len(z) <= end:
            at[key] = (0, start + len(room))
            room += z
        else:
            at[key] = (1, len(more))
            more += z

    def table(more_at):
        a = lambda key: at[key][1] + (more_at if at[key][0] else 0)
        t = b""
        for i in range(SLOTS):
            t += struct.pack("<4I", a(("model", same.get(i, i))), a(("paint", i)), a(("paint", FIRST[i])) if i in FIRST else 0,
                             a(("model", differs[i])) if i in differs else 0)
        for n in range(len(drawings)):
            t += struct.pack("<2I", a(("front", n)), a(("rear", n)))
        return t
    return bytes(room), bytes(more), table
