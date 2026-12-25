#!/usr/bin/env python3
"""unisci.py — two memory cards of this game into one, record by record, with the rules of src/always.c: the better time wins (with its
driver, gearbox and day), the higher count of laps, every name, the rally stages with their split times, the drivers' files the first
card does not have (of a driver on both, the first card's file stays: the game brings his best laps back from the table).

    python3 remaster/tools/unisci.py <first.srm> <second.srm> <out.srm>          the two are only read; a card without our table is fine
"""
import struct, sys
BLOCK, STAGES, SPLITS, TABLE = 0x200, 0x728, 0x9E8, 0x1600


def where(card):
    """{file name: its block} of one-block files"""
    return {bytes(card)[i * 128 + 10:i * 128 + 31].split(b"\0")[0]: i for i in range(1, 16) if card[i * 128] == 0x51}


def roll(s, words):
    for w in words:
        s = (s << 5 | s >> 27) & 0xFFFFFFFF ^ w
    return s


def table_sum(b, o):
    """without the last 4 bytes: the day that whoever starts the game may write there (src/records.h) is not in the sum"""
    return roll(0x52414333, (h for h, in struct.iter_unpack("<H", bytes(b[o + 8:o + 0x9FC]) + bytes(4))))


def join(first, second):
    a, b = bytearray(first), bytes(second)
    fa, fb = where(a), where(b)
    name = next((n for n in fb if n.endswith(b"SETTING")), None)
    for n, i in fb.items():                      # files only the second card has
        if n in fa:
            continue
        free = next((k for k in range(1, 16) if a[k * 128] != 0x51), None)
        if free is None:
            raise SystemExit("no room on the card for %r" % n)
        a[free * 128:free * 128 + 128] = b[i * 128:i * 128 + 128]
        a[free * 8192:free * 8192 + 8192] = b[i * 8192:i * 8192 + 8192]
    if name is None or name not in fa:
        return bytes(a)
    x, y = fa[name] * 8192, fb[name] * 8192
    for i in range(88):
        time = lambda c, o: struct.unpack_from("<I", c, o + BLOCK + STAGES + 8 * i + 4)[0] >> 7 & 0xFFFF
        if time(b, y) < time(a, x):
            for o, n in ((BLOCK + STAGES + 8 * i, 8), (BLOCK + SPLITS + 20 * i, 20)):
                a[x + o:x + o + n] = b[y + o:y + o + n]
    for o in (0xCC, 0xD0):                       # what has been unlocked only grows
        struct.pack_into("<I", a, x + BLOCK + o, max(struct.unpack_from("<I", a, x + BLOCK + o)[0], struct.unpack_from("<I", b, y + BLOCK + o)[0]))
    ta, tb = x + TABLE, y + TABLE
    good = lambda c, t: c[t:t + 4] == b"3CAR" and struct.unpack_from("<I", c, t + 4)[0] == table_sum(c, t)
    if good(b, tb) and not good(a, ta):
        a[ta:ta + 0xA00] = b[tb:tb + 0xA00]
    elif good(b, tb):
        for i in range(168):
            r, d = 8 + 6 * i, 8 + 1008 + 2 * i
            t, u = struct.unpack_from("<H", a, ta + r + 4)[0], struct.unpack_from("<H", b, tb + r + 4)[0]
            if u and (not t or u < t):
                a[ta + r:ta + r + 6], a[ta + d:ta + d + 2] = b[tb + r:tb + r + 6], b[tb + d:tb + d + 2]
        for i in range(18):
            p = tb + 1352 + 62 * i
            if not b[p]:
                continue
            for k in range(18):
                q = ta + 1352 + 62 * k
                if not a[q]:
                    a[q:q + 62] = b[p:p + 62]
                elif a[q:q + 3] == b[p:p + 3]:
                    struct.pack_into("<29H", a, q + 4, *map(max, struct.unpack_from("<29H", a, q + 4), struct.unpack_from("<29H", b, p + 4)))
                else:
                    continue
                break
    if good(a, ta) or a[ta:ta + 4] == b"3CAR":
        struct.pack_into("<I", a, ta + 4, table_sum(a, ta))
    ok = lambda c, o: struct.unpack_from("<I", c, o + 0x100)[0] == roll(0x4E414D45, c[o + 0x104:o + 0x200])
    if ok(b, y):
        if not ok(a, x):
            a[x + 0x100:x + 0x200] = b[y + 0x100:y + 0x200]
        rows = lambda c, o: [bytes(c[o + 0x104 + 14 * i:o + 0x104 + 14 * i + 14]) for i in range(18)]
        mine = [r for r in rows(a, x) if r[0]]
        mine += [r for r in rows(b, y) if r[0] and r[:3] not in [m[:3] for m in mine]]
        a[x + 0x104:x + 0x200] = b"".join(mine[:18]).ljust(0xFC, b"\0")
        struct.pack_into("<I", a, x + 0x100, roll(0x4E414D45, a[x + 0x104:x + 0x200]))
    for i in {*where(a).values()}:               # the directory's own check byte
        v = 0
        for c in a[i * 128:i * 128 + 127]:
            v ^= c
        a[i * 128 + 127] = v
    return bytes(a)


if __name__ == "__main__":
    first, second = (open(p, "rb").read() for p in sys.argv[1:3])
    if len(first) != 131072 or len(second) != 131072:
        raise SystemExit("a memory card is 131072 bytes")
    open(sys.argv[3], "wb").write(join(first, second))
