#!/usr/bin/env python3
"""disco.py — our version as a DISC: your own disc with some files replaced by ours.

    python3 remaster/tools/disco.py <disc.cue>      -> build/disco/<name>.cue (+ its tracks)

What changes is the table CHANGES below (disc path -> our file), PATCH (bytes inside a disc file) and records(). A new
file must fit the sectors the old one had (the disc's layout never moves); its length is corrected in the disc's
directory. Every sector written gets its checksums made again; the same maths must first reproduce the ORIGINAL sector,
or nothing is written. Your disc is only read. The one that comes out holds the original game: never share it.
"""
import os, re, shutil, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import caratteri, compila, contagiri, pagina
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NAME = "Colin McRae Rally 2.0 - our version"
OUT = os.path.join(ROOT, "build/disco")
RAW, HEAD, DATA = 2352, 24, 2048
FILES = ("C1", "D1", "D3", "E3", "F3")       # a car's five files: alone, two players, arcade, rivals, far away
CHANGES = {"/CMR2/CARS/CARS3/IA2%s.BFL" % f: "build/auto/PANDA_%s.BFL" % f for f in FILES}
SLOT = 14                        # the Panda's place in the list of 21 cars: the third paint of the Lancia Integrale
PATCH = [                        # (disc path, offset in the file, original bytes, new bytes, why)
    ("/SLUS_012.22", 0x39960 + 4 * SLOT, bytes([6, 0, 0, 0]), bytes([8, 0, 0, 0]),
     "car 14 drives, sounds and is measured like base model 8 (the Mini) instead of 6 (the Lancia): table D_80049160"),
    ("/SLUS_012.22", 0xDEF8, bytes.fromhex("24186600"), bytes.fromhex("00406334"),
     "SLUS/8001D5A8, is this car open to the player: 'and v1,v1,a2' (a mask of the 21 cars, never needed) becomes "
     "'ori v1,v1,0x4000': car 14 is open from the first day, on old saves too"),
    ("/CMR2/FRONTEND.OVR", 0x8006553C - 0x8005AD9C, bytes.fromhex("10000324"), bytes.fromhex("21188000"),
     "FRONTEND/80065454, the arcade rivals of a car that drives like the Mini: all six cars were car 16, the Mini "
     "('li v1,16'); now all six are the player's own car ('move v1,a0'): six Minis as before, or six Pandas. Without "
     "it a Mini rival's pictures are loaded over the Panda's (cars 0 and 3 share a place) and the Panda is invisible"),
]
NAME_NEW = b"Fiat Panda"
NAMES = [b"Lancia Integrale Alternate 2", b"Lancia Integrale Alternance 2", b"Lancia Integrale Alternativo 2"]
TEXT_FILES = ["/CMR2/GENGLISH.TXT", "/CMR2/GFRENCH.TXT", "/CMR2/GSPANISH.TXT"]     # the race's words, one file a language
TEXT_BLOBS = "/CMR2/FRONTEND.OVR"                                                  # the menus' words, inside the program
OVR_LOAD, MENU_LINES = 0x8005AD9C, 407     # where the game loads a program file; lines of menu text a language (FRONTEND/800666E4)

MENU_END = 0x80188008            # the first address after the menu program's file
MENU_FREE = 0x80176CB8           # what its start routine (8008CF40) gives back: free from there on, once the pictures are in
MENU_BUILD = 0x8008CB50          # in FRONTEND/8008C998: the call to 800897E0
CARD, ALWAYS, NAMES_AT = 0x801FD000, 0x801FDA00, 0x801FF400     # src/always.c; the drivers' names; then the table of records (0x801FF500)
DRAWN, DRAWN_END, DRAWING = 0x800BAF3C, 0x801591DC, 22064     # the drawings and the badges of the cars, as they were: now the packed cars (tools/pagina.py); the size of a drawing
FRONTS, REARS, BADGES = 0x80159260, 0x8015922C, 0x80159294     # the game's tables of their addresses: replaced below by three empty pictures
FIGURES, FIGURES_END = 0x8008C88C, 0x8008CE50      # in GAME/8008C50C: the figures of the 13 base models, one by one, and the levelling of the rivals
ARCADE = 0x800E7330              # from here on the race program is the arcade's: a rally puts its data there (seen in memory)
SPARE = 193068                   # first of the 150 empty sectors at the end of the data track

F = [(i << 1) ^ (0x11D if i & 0x80 else 0) for i in range(256)]
B = [0] * 256
for _i in range(256):
    B[_i ^ F[_i]] = _i
EDC = []
for _i in range(256):
    _e = _i
    for _ in range(8):
        _e = (_e >> 1) ^ (0xD8018001 if _e & 1 else 0)
    EDC.append(_e)


def edc(data):
    e = 0
    for b in data:
        e = (e >> 8) ^ EDC[(e ^ b) & 0xFF]
    return e


def ecc_block(src, major_count, minor_count, major_mult, minor_inc):
    size = major_count * minor_count
    out = bytearray(major_count * 2)
    for major in range(major_count):
        index = (major >> 1) * major_mult + (major & 1)
        a = b = 0
        for _ in range(minor_count):
            t = src[index]
            index += minor_inc
            if index >= size:
                index -= size
            a ^= t
            b ^= t
            a = F[a]
        a = B[F[a] ^ b]
        out[major] = a
        out[major + major_count] = a ^ b
    return out


def seal(sector):
    s = bytearray(sector)
    struct.pack_into("<I", s, 0x818, edc(s[16:0x818]))
    z = bytearray(s[12:])
    z[0:4] = b"\0\0\0\0"
    z[0x810:0x810 + 172] = ecc_block(z, 86, 24, 2, 86)
    z[0x8BC:0x8BC + 104] = ecc_block(z, 52, 43, 86, 88)
    s[0x81C:0x930] = z[0x810:0x924]
    return bytes(s)


class Writer:
    def __init__(self, f):
        self.f, self.written = f, 0

    def data(self, lba):
        self.f.seek(lba * RAW + HEAD)
        return self.f.read(DATA)

    def put(self, lba, new):
        self.f.seek(lba * RAW)
        old = self.f.read(RAW)
        if old[15] != 2 or not old[18] & 0x08 or old[18] & 0x20:
            raise SystemExit("sector %d is not a plain data sector" % lba)
        if seal(old) != old:
            raise SystemExit("checksum maths wrong on the ORIGINAL sector %d: nothing more written" % lba)
        if new != old[HEAD:HEAD + DATA]:
            self.f.seek(lba * RAW)
            self.f.write(seal(old[:HEAD] + new + old[HEAD + DATA:]))
            self.written += 1

    def find(self, path):
        """-> (sector of the file, its length, sector and offset of its directory record)"""
        pvd = self.data(16)
        lba, size = struct.unpack_from("<I", pvd, 158)[0], struct.unpack_from("<I", pvd, 166)[0]
        parts = [p for p in path.upper().split("/") if p]
        for depth, want in enumerate(parts):
            last = depth == len(parts) - 1
            hit = None
            for i in range((size + DATA - 1) // DATA):
                d, o = self.data(lba + i), 0
                while o < DATA and d[o]:
                    name = d[o + 33:o + 33 + d[o + 32]].decode("latin1").split(";")[0]
                    if name == want:
                        hit = (struct.unpack_from("<I", d, o + 2)[0], struct.unpack_from("<I", d, o + 10)[0], lba + i, o)
                    o += d[o]
            if not hit:
                raise SystemExit("no %s on the disc" % path)
            lba, size = hit[0], hit[1]
        return hit

    def replace(self, path, new, more=0):
        """more = free sectors right after the file (move() makes them)"""
        lba, size, dlba, do = self.find(path)
        room = (size + DATA - 1) // DATA + more
        if len(new) > room * DATA:
            raise SystemExit("%s: ours is %d bytes, the disc has room for %d" % (path, len(new), room * DATA))
        for i in range(room):
            self.put(lba + i, new[i * DATA:(i + 1) * DATA].ljust(DATA, b"\0"))
        if len(new) != size:
            d = bytearray(self.data(dlba))
            d[do + 10:do + 18] = struct.pack("<I", len(new)) + struct.pack(">I", len(new))
            self.put(dlba, bytes(d))

    def move(self, path, to):
        """The file goes to the empty sectors at the end of the track (from `to`); its old place stays free after the
        file that comes before it, which may then grow (replace with room=)."""
        lba, size, dlba, do = self.find(path)
        n = (size + DATA - 1) // DATA
        for i in range(n):
            self.f.seek((to + i) * RAW)
            old = self.f.read(RAW)
            if len(old) != RAW or old[15] != 2 or any(old[16:]):
                raise SystemExit("sector %d is not an empty one" % (to + i))
            self.f.seek((lba + i) * RAW)
            now = self.f.read(RAW)
            self.f.seek((to + i) * RAW)
            self.f.write(seal(old[:16] + now[16:HEAD] + now[HEAD:]))
            self.written += 1
        d = bytearray(self.data(dlba))
        d[do + 2:do + 10] = struct.pack("<I", to) + struct.pack(">I", to)
        self.put(dlba, bytes(d))
        return n

    def begin(self, path, lba):
        """the file starts at another sector (its content is written after, by replace)"""
        dlba, do = self.find(path)[2:]
        b = bytearray(self.data(dlba))
        b[do + 2:do + 10] = struct.pack("<I", lba) + struct.pack(">I", lba)
        self.put(dlba, bytes(b))

    def read(self, path):
        lba, size = self.find(path)[:2]
        return b"".join(self.data(lba + i) for i in range((size + DATA - 1) // DATA))[:size]


INDEX, INDEX_END, INDEXED = 0x8001A0C0, 0x8001AE6C, 0x80049148     # in SLUS: the game's list of the disc's files, and its "folder read" marks


def index(d):
    """The list of the disc's files, ready: at every power-on the game walked the disc's folders to write it, one trip
    of the head a folder (2.8 s). Same words as its own routines (SLUS/80033A64, 80033824, 80033620): a file is its size
    and its sector, each with one byte made from its whole name."""
    base = 0x80010000 - 0x800
    f = bytearray(d.read("/SLUS_012.22"))
    key = f[0x80049150 - base:0x80049158 - base]
    rows, seen = [], set()

    def folder(path, lba, size):
        for i in range((size + DATA - 1) // DATA):
            sec, o = d.data(lba + i), 0
            while o < DATA and sec[o]:
                name = sec[o + 33:o + 33 + sec[o + 32]]
                at, n = struct.unpack_from("<I", sec, o + 2)[0], struct.unpack_from("<I", sec, o + 10)[0]
                if len(name) > 1 and sec[o + 25] & 2:
                    folder(path + b"\\" + name, at, n)
                elif len(name) > 1 and path:
                    full = path + b"\\" + name + b"\0"
                    x, total = ~(len(full) - 1) & 0xFF, len(full) - 1
                    for k in range(len(full) - 1):
                        a = full[k] * key[k % 8]
                        x ^= a + full[k + 1] + key[(k + 1) % 8] & 0xFF
                        total += a
                    code = x, total & 0xFF
                    if code in seen:
                        raise SystemExit("two files of the disc have the same code: %s" % full.decode())
                    seen.add(code)
                    rows.append(struct.pack("<2I", n & 0xFFFFFF | code[0] << 24, at & 0xFFFFFF | code[1] << 24))
                o += sec[o]

    pvd = d.data(16)
    folder(b"", struct.unpack_from("<I", pvd, 158)[0], struct.unpack_from("<I", pvd, 166)[0])
    table = struct.pack("<H2BI", len(rows), 6, 6, 0x12345678) + b"".join(rows)
    if len(table) > INDEX_END - INDEX or any(f[INDEX - base:INDEX_END - base]) or f[INDEXED - base:INDEXED + 5 - base] != bytes(5):
        raise SystemExit("the list of the disc's files does not fit where the game keeps it")
    f[INDEX - base:INDEX - base + len(table)] = table
    f[INDEXED - base:INDEXED + 5 - base] = b"\1" * 5
    d.replace("/SLUS_012.22", bytes(f))
    return table


def lines_end(f, start, lines):
    """Where the game stops reading a run of text: the end of its last line. The game's own rule (SLUS/80033E84): a
    line ends at the first byte below 0x20, and every such byte in a row is skipped."""
    p = start
    for _ in range(lines):
        while f[p] >= 0x20:
            p += 1
        end = p
        while f[p] < 0x20:
            p += 1
    return end


def rename(d):
    """The car's name, in the three languages. A text file may get shorter. Inside the menu program each language is
    a run of MENU_LINES lines whose address sits in a table right after the last run (no zero byte in between): only
    the lines after the name move up, and zero bytes (skipped by the game) fill up to where the last line ended.
    BOOT.OVR and INTRO.OVR carry a copy of the same texts and never show a car's name: left as they are."""
    n = 0
    for path in TEXT_FILES:
        t = d.read(path)
        for old in NAMES:
            if b"\r\n" + old + b"\r\n" in t:
                t = t.replace(b"\r\n" + old + b"\r\n", b"\r\n" + NAME_NEW + b"\r\n")
                n += 1
        d.replace(path, t)
    f = bytearray(d.read(TEXT_BLOBS))
    size = len(f)
    for old in NAMES:
        a = f.find(b"\r\n" + old + b"\r\n")
        if a < 0 or f.find(b"\r\n" + old + b"\r\n", a + 1) >= 0:
            raise SystemExit("menu name %r: not found exactly once" % old)
        start = a
        while f[start - 1] >= 0x20 or f[start - 1] in (10, 13):
            start -= 1
        if struct.pack("<I", OVR_LOAD + start) not in f:
            raise SystemExit("menu name %r: its run of lines does not start where the program's table says" % old)
        end = lines_end(f, start, MENU_LINES)
        if not a < end:
            raise SystemExit("menu name %r: outside its %d lines" % (old, MENU_LINES))
        f[a:end] = bytes(f[a:end]).replace(old, NAME_NEW, 1).ljust(end - a, b"\0")
        if lines_end(f, start, MENU_LINES) > end:
            raise SystemExit("menu name %r: the lines no longer end inside their own room" % old)
        n += 1
    assert len(f) == size
    d.replace(TEXT_BLOBS, bytes(f))
    if n != 6:
        raise SystemExit("the car's name was found %d times, expected 6" % n)


def page_of_cars(d, pages_size):
    """What goes in the room of the drawings: three headers of pictures (the game loads one of each kind when the menus open and
    keeps where it stands: what it loads is not looked at), the unpacking program, the table, the packed cars.
    -> (the room's bytes, the bytes that go on after the pages, addresses for src/cars.c, the three headers' places)"""
    f = d.read(TEXT_BLOBS)
    at = lambda table, i: struct.unpack_from("<I", f, table - OVR_LOAD + 4 * i)[0] - OVR_LOAD
    two = [(f[at(FRONTS, i):at(FRONTS, i) + DRAWING], f[at(REARS, i):at(REARS, i) + DRAWING]) for i in range(13)]
    two.append(tuple(open(os.path.join(ROOT, "build/panda", n + ".tim"), "rb").read() for n in ("front", "rear")))
    heads = [f[at(t, 0):at(t, 0) + 64] for t in (FRONTS, REARS, BADGES)]
    code, cat = compila.link("unpack.c", DRAWN + 192, 0x4000, fast=True)
    table_at = DRAWN + 192 + len(code)
    size = 16 * pagina.SLOTS + 8 * len(two)
    room, more, table = pagina.lay(d, two, table_at + size, DRAWN_END)
    whole = b"".join(heads) + code + table(MENU_FREE + pages_size) + room
    known = {k: cat[k] for k in ("work_start", "work_stop", "work_rest", "work_on", "inflate")}
    known.update(packed_cars=table_at, packed_drawings=table_at + 16 * pagina.SLOTS)
    return whole.ljust(DRAWN_END - DRAWN, b"\0"), more, known, [DRAWN + 64 * i for i in range(3)]


def records(d):
    """The records car by car (src/): our code goes into the programs, and these few places call it."""
    OURS = ("records_sum", "names_sum", "today", "driver_file", "always_on")      # of resident.c, for the others
    unknown = {k: 0 for k in ("always_at", "always_size", "hook_text", "hook_width", "hook_print", "real_copy", "flush", "saver", "more_size")}
    code, at = compila.link("resident.c", 0x80010998, 0x7A4, {"pages_from": MENU_END, "pages_size": 0, **unknown})
    ours = {k: at[k] for k in OURS}
    always, aat = compila.link("always.c", ALWAYS, NAMES_AT - ALWAYS, ours)
    ours.update({k: aat[k] for k in ("rec_sync", "rec_new", "offer", "placed", "name_find", "name_set", "key_same", "flush", "named", "same_car", "rec_best", "skin_of", "skin_set", "reading", "books_old", "reading_file", "reading_to")})
    known = {k: 0 for k in ("work_start", "work_stop", "work_rest", "work_on", "inflate", "packed_cars", "packed_drawings")}
    pages, pat = compila.link("pages.c", MENU_FREE, 0x7000, {**ours, **known})
    pages_size = len(pages) + 3 & ~3
    cars, more_cars, known, empty = page_of_cars(d, pages_size)
    pages, pat = compila.link("pages.c", MENU_FREE, 0x7000, {**ours, **known})
    if len(pages) + 3 & ~3 != pages_size:
        raise SystemExit("the pages changed length between the two passes")
    pages, more_cars = pages.ljust(pages_size, b"\0"), more_cars.ljust(len(more_cars) + 3 & ~3, b"\0")
    code, at = compila.link("resident.c", 0x80010998, 0x7A4, {"pages_from": MENU_END, "pages_size": len(pages), "more_size": len(more_cars), "always_at": ALWAYS,
                            "always_size": len(always), "saver": aat["saver"], **{k: aat[k] for k in unknown if k in aat}})
    if any(at[k] != ours[k] for k in OURS):
        raise SystemExit("the resident code moved between the two passes")
    shared, sat = compila.link("shared.c", 0x800CB964, 0x1C0)
    ours.update({k: sat[k] for k in ("edge", "boxed")})
    corner, cat = compila.link("corner.c", 0x800F70C4, 0x9E8, ours)      # arcade only: a rally writes over it (ARCADE)
    lap, lat = compila.link("lap.c", 0x800F70C4 + len(corner), 0x9E8 - len(corner), ours)
    corner += lap
    panel, gat = compila.link("panel.c", 0x800B6404, 0x838, ours)
    who, wat = compila.link("who.c", 0x80017C54, 0x6C)
    ours["driver"] = wat["driver"]
    panda, dat = compila.link("panda.c", FIGURES + 0x20, FIGURES_END - FIGURES - 0x20, ours)
    service, vat = compila.link("panda_service.c", 0x80061190, 0x11C, ours)
    if any(ARCADE <= v < 0x80180000 for v in (*ours.values(), *gat.values())):
        raise SystemExit("a routine every race needs is in the arcade's memory")
    call = compila.jal
    slus, menu, race, boot = ("/SLUS_012.22", 0x80010000 - 0x800), ("/CMR2/FRONTEND.OVR", OVR_LOAD), ("/CMR2/GAME.OVR", OVR_LOAD), ("/CMR2/BOOT.OVR", OVR_LOAD)
    word = lambda v: struct.pack("<I", v)
    words = lambda *v: struct.pack("<%dI" % len(v), *v)
    setup = ("/CMR2/SETUP.OVR", OVR_LOAD)
    asks_first = 0x02802021                      # move $4,$20: the base model
    asks = words(asks_first, struct.unpack("<I", call(dat["figures"]))[0], 0, 0x0040A821, 0x00609821, 2 << 26 | (FIGURES_END & 0xFFFFFFF) >> 2, 0)
    go = lambda a: struct.pack("<II", 2 << 26 | (a & 0xFFFFFFF) >> 2, 0)
    todo = {
        slus: [(0x80010998, None, code.ljust(0x7A4, b"\0"), "a drawing routine nobody calls: our resident code"),
               (0x80017C54, bytes(0x6C), who.ljust(0x6C, b"\0"), "27 empty instructions nobody reaches: whose car is being loaded"),
               (0x8001B298, call(0x80027408) + word(0x34A5FF00), call(at["memory"]) + word(0x34A5F500), "working memory ends 11.5 KB earlier (CARD): room to read the card, our code, the names, the table; F500 is this disc's mark for the app"),
               (0x80024C8C, call(0x8001BB18), call(at["picture"]), "once a picture: saving in the background"),
               (0x8003EC98, call(0x80043138), call(at["card_free"]), "the game looks at the card: our writing ends first"),
               (0x8003F550, call(0x80043138), call(at["card_free"]), "the same, the other way it looks"),
               (0x8003EF5C, word(0x24062000), word(0x24060200), "a new file: only its header, not 8 KB of leftovers"),
               (0x8003F30C, call(0x800429FC), call(at["rec_read"]), "reading a file's data"),
               (0x800490C8, word(0x8008CF40), word(at["menu_start"]), "start of the menu program")],
        boot: [(0x8005C578, call(0x8001C5A8), call(at["rec_defaults"]), "starting records"),
               *((a, call(0x8005BD18), word(0), "no films at power-on: straight to the menus (the intro still plays when the main menu is left alone)")
                 for a in (0x8005B6A0, 0x8005B6E0)),
               *((a, None, word(0), "nor the black after each: the first page stays until the menus are read")
                 for a in (0x8005B6B0, 0x8005B6B8, 0x8005B6F0, 0x8005B6F8))],
        race: [(0x800D6B74, bytes.fromhex("484878"), bytes.fromhex("1c1c40"), "pause pages: a deeper indigo over the race, so the words stand out"),
               (0x800D6B60, bytes.fromhex("a8b0e0"), bytes.fromhex("a0acf0"), "pause pages: the other lines: a clear lilac, never taken for the chosen white one"),
               (0x800B6404, None, panel.ljust(0x838, b"\0"), "the box of times"),
               (0x800CB964, None, shared.ljust(0x1C0, b"\0"), "a leftover nobody calls: what our pieces share"),
               (0x800F70C4, None, corner.ljust(0x9E8, b"\0"), "the arcade box of lap, clock and place"),
               (0x800B4DD4, call(0x800F70C4), call(cat["corner"]), "who draws it"),
               (0x800B4CD0, call(0x800B6404), call(gat["panel"]), "who draws it"),
               (0x800E8920, call(0x80022A00), call(lat["rec_lap"]), "a lap is done"),
               (FIGURES - 4, word(0xAFA00024), word(0xAFA00024), "a car's figures: just before, the game empties three words (the first and the last kept below)"),
               (FIGURES, words(0x1040014D, 0xAFA00028), words(0xAFA00028, asks_first), "the third word, then"),
               (FIGURES + 8, None, asks[4:] + panda.ljust(FIGURES_END - FIGURES - 0x20, b"\0"), "the figures by model from our table (src/panda.c): the weight comes back in $21, four-wheel drive in $19"),
               (0x8008BF24, call(0x800CA400), call(dat["tyres"]), "the tyres' grip, at every step of the full physics"),
               (0x8007F9E8, call(0x8001EA1C), call(wat["loads"]), "loading a car: whose is it"),
               (0x8007F650, call(0x80047508) + word(0), call(dat["painted"]) + word(0x02602021), "its paint is in: the second one over it")],
        setup: [(0x80061190, None, service.ljust(0x11C, b"\0"), "a leftover nobody calls: the second paint in the service area"),
                (0x80062BBC, call(0x80047508) + word(0), call(vat["service_read"]) + word(0x02802021), "a car has been read"),
                (0x800628A4, call(0x8005C44C), call(vat["service_show"]), "another player's car is shown")],
        menu: [*((a, call(0x80036548), call(pat["cars_art"]), "the pictures of the page of the cars") for a in
                 (0x8006E8BC, 0x8006E8F0, 0x8006E924, 0x8006F3D0, 0x8006F404, 0x8006F438)),
               *((a, None, words(0x3C020000 | (h + 0x8000 >> 16), 0x8C420000 | h & 0xFFFF, 0x03E00008, 0), "a car's picture: only which one it is; src/cars.c puts it in picture memory")
                 for a, h in ((0x8008D1BC, 0x80098858), (0x8008D25C, 0x8009885C), (0x8008D2FC, 0x80098860))),
               *((a, call(0x8006E46C), call(pat["cars_figures"]), "engine, weight and driven wheels: the Panda has its own") for a in (0x8006E958, 0x8006F468)),
               (0x80082598, None, go(pat["cars_open"]), "its list in a rally: one line a car"),
               (0x8008A060, None, go(pat["cars_open"]), "and in the arcade"),
               (0x800664C8, word(0x2C6301F5), word(0x2C630001), "the title picture: it stood still for five seconds"),
               (0x80065D0C, call(0x8002C478), call(pat["cars_scene"]), "the menus' empty 3D scene: the car goes in it"),
               (DRAWN, None, cars, "all the cars, packed, where their drawings were"),
               *((t, None, word(a) * n, "nothing looks for the drawings there any more") for t, a, n in zip((FRONTS, REARS, BADGES), empty, (13, 13, 21))),
               (MENU_BUILD, call(0x800897E0), call(pat["pages"]), "the builder of the arcade lap records page"),
               (0x8008CC58, call(0x80088374), call(pat["choice_page"]), "the builder of the page that asks who drives"),
               (0x8008CA30, call(0x80086614), call(pat["drivers_page"]), "the builder of Drivers in the main menu"),
               (0x80082340, word(0x2A42002B), word(0x2A420000 | 10), "a name is at most 10 letters"),
               (0x80082390, word(0x2A42002B), word(0x2A420000 | 10), "the same"),
               (0x80082478, call(0x80089F00), call(pat["name_done"]), "after the name: the race, not the birthday"),
               (0x80066224, call(0x8006423C), call(pat["after_race"]), "back from a race: no questions"),
               (0x80060AFC, None, go(pat["load_file"]), "the window that loads a file"),
               (0x80064300, None, go(pat["save_driver"]), "saving a driver by hand"),
               (0x80082E44, None, go(pat["save_settings"]), "saving the settings by hand"),
               (0x800867A8, call(0x80046D4C), word(0), "a driver's page: no line Identity (the name again and a birthday)"),
               (0x80086804, call(0x80046B24), word(0), "nor Update Driver Profile: it is always saved"),
               (0x80086A40, call(0x80046D4C), word(0), "Options: no line Load / Save Data"),
               (0x8008CC70, call(0x800886DC), call(pat["name_page"]), "the builder of the page of the letters")],
    }
    d.replace("/CMR2/FONT_GAM.BFL", caratteri.font(d.read("/CMR2/FONT_GAM.BFL")))
    d.replace("/CMR2/EFFECTS.TXB", contagiri.bar(contagiri.dial(d.read("/CMR2/EFFECTS.TXB"))))
    boot_at = d.find("/CMR2/BOOT.OVR")[0]
    for (path, base), changes in todo.items():
        f = bytearray(d.read(path))
        for a, was, now, why in changes:
            o = a - base
            if was is not None and bytes(f[o:o + len(was)]) != was:
                raise SystemExit("%s %08X is not what we expect (%s)" % (path, a, why))
            f[o:o + len(now)] = now
        if path == race[0]:                      # the pause and result pages: every text they write, through our routine
            was, now, n = call(0x80019DF0), call(ours["placed"]), 0
            for a, b in ((0x80061B2C, 0x8006384C), (0x80064160, 0x800649B8), (0x80064B4C, 0x80065764),
                         (0x800AC458, 0x800AF058), (0x800AF85C, 0x800B2EC0), (0x800F3C5C, 0x800F43D4), (0x800F44EC, 0x800F68B4)):
                for o in range(a - base, b - base, 4):
                    if f[o:o + 4] == was:
                        f[o:o + 4], n = now, n + 1
            names, now = 0, call(sat["loading"])
            for o in range(0x80067FA4 - base, 0x8006918C - base, 4):
                if f[o:o + 4] == was:
                    f[o:o + 4], names = now, names + 1
            was, now, boxes = call(0x80036394), call(sat["boxed"]), 0
            for a, b in ((0x800B5E4C, 0x800B62C4), (0x800B6C3C, 0x800B75B0), (0x800B7900, 0x800B7DE0)):      # the rally's clock, its places, a time in a box
                for o in range(a - base, b - base, 4):
                    if f[o:o + 4] == was:
                        f[o:o + 4], boxes = now, boxes + 1
            if (n, names, boxes) != (101, 11, 4):
                raise SystemExit("GAME.OVR: %d texts in the pause and result pages, %d in the loading page, %d boxes: expected 101, 11, 4" % (n, names, boxes))
        if path == menu[0]:
            if base + len(f) != MENU_END:
                raise SystemExit("the menu program does not end where we think")
            was, now, n = call(0x80019DF0), call(pat["column"]), 0
            for a, b in ((0x80078FE0, 0x80079B1C), (0x8007A4DC, 0x8007B098), (0x8007BB2C, 0x8007C5BC), (0x8007CFC8, 0x8007DB68),
                         (0x8007E5C8, 0x8007F034), (0x80070A98, 0x80071948), (0x80073BB0, 0x800749EC)):      # five pages of records, two of stages
                for o in range(a - base, b - base, 4):
                    if f[o:o + 4] == was:
                        f[o:o + 4], n = now, n + 1
            if n != 76:
                raise SystemExit("FRONTEND.OVR: %d texts in the pages of records and stages, expected 76" % n)
            more = d.move("/CMR2/INTRO.OVR", SPARE)      # the file after it on the disc makes room, and the one before
            more += d.move("/CMR2/BOOT.OVR", SPARE + more)
            d.begin(path, boot_at)
            d.replace(path, caratteri.menu(bytes(f)) + pages + more_cars + always, more)
        else:
            d.replace(path, bytes(f))
    print("page of the cars: %d bytes of %d, %d more after the pages" % (len(cars.rstrip(b"\0")), DRAWN_END - DRAWN, len(more_cars)))
    print("records: always %d of %d, resident %d of %d bytes, box %d of %d, corner %d of %d, shared %d of %d, pages %d, panda %d of %d, service %d of %d" % (len(always), NAMES_AT - ALWAYS, len(code), 0x7A4, len(panel), 0x838, len(corner), 0x9E8, len(shared), 0x1C0, len(pages), len(panda), FIGURES_END - FIGURES - 0x20, len(service), 0x11C))


def tracks(cue):
    """-> (the text of the .cue, the names of its track files, in order)"""
    with open(cue, encoding="utf-8", errors="replace") as f:
        text = f.read()
    names = re.findall(r'^\s*FILE\s+"(.+)"\s+\w+', text, re.M)
    if not names:
        raise SystemExit("%s names no track file" % cue)
    return text, names


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    cue, names = tracks(sys.argv[1])
    source = os.path.dirname(os.path.abspath(sys.argv[1]))
    ours = [NAME + (" (Track %d).bin" % (i + 1) if len(names) > 1 else ".bin") for i in range(len(names))]
    os.makedirs(OUT, exist_ok=True)
    tmp = os.path.join(OUT, ours[0] + ".new")
    shutil.copyfile(os.path.join(source, names[0]), tmp)
    with open(tmp, "r+b") as f:
        d = Writer(f)
        for path, new in sorted(CHANGES.items()):
            with open(os.path.join(ROOT, new), "rb") as g:
                d.replace(path, g.read())
        for path, off, was, now, why in PATCH:
            cur = bytearray(d.read(path))
            if bytes(cur[off:off + len(was)]) != was or len(was) != len(now):
                raise SystemExit("%s +0x%X is not what the patch expects (%s)" % (path, off, why))
            cur[off:off + len(now)] = now
            d.replace(path, bytes(cur))
        rename(d)
        records(d)
        index(d)                                  # the last thing: it holds the places and lengths of all the others
        n = d.written
    os.replace(tmp, os.path.join(OUT, ours[0]))
    for old, new in zip(names[1:], ours[1:]):
        shutil.copyfile(os.path.join(source, old), os.path.join(OUT, new))
    for old, new in zip(names, ours):
        cue = cue.replace('"%s"' % old, '"%s"' % new)
    out_cue = os.path.join(OUT, NAME + ".cue")
    with open(out_cue, "w", encoding="utf-8") as f:
        f.write(cue)
    print("DISCO %s: %d files replaced, %d patches, name in 6 places, %d sectors written (checksums proven on each)" % (out_cue, len(CHANGES), len(PATCH), n))


if __name__ == "__main__":
    main()
